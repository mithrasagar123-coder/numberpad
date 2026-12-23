/*
 * USB Numpad firmware
 * MCU:      Seeed Studio XIAO nRF52840
 *
 * Layout (5 rows x 4 columns, 17 switches):
 *
 *   [NumLk] [ /  ] [ *  ] [ -  ]
 *   [ 7   ] [ 8  ] [ 9  ] [    ]
 *   [ 4   ] [ 5  ] [ 6  ] [ +  ]   + is 2u tall (rows 1-2)
 *   [ 1   ] [ 2  ] [ 3  ] [    ]
 *   [   0     ]  [ .  ] [Enter]    Enter is 2u tall (rows 3-4), 0 is 2u wide
 *
 
 */

#include <Adafruit_TinyUSB.h>

// ---------------------------------------------------------------- config ---
#define NUM_ROWS 5
#define NUM_COLS 4

// 1: drive rows LOW one at a time, read columns (diode stripe toward row)
// 0: drive columns LOW one at a time, read rows (diode stripe toward column)
#define SCAN_DRIVE_ROWS 1

#define SCAN_INTERVAL_US 1000   // one full matrix scan per millisecond
#define DEBOUNCE_SCANS   5      // a key must read the same for 5 scans (5 ms)

// Pin assignments from the schematic (see header).
static const uint8_t ROW_PINS[NUM_ROWS] = { D6, D5, D4, D7, D8 };   // ROW0..ROW4
static const uint8_t COL_PINS[NUM_COLS] = { D2, D3, D9, D10 };      // COL0..COL3

// Keymap [row][col]; HID_KEY_NONE = no switch at that position.
static const uint8_t KEYMAP[NUM_ROWS][NUM_COLS] = {
  { HID_KEY_NUM_LOCK,    HID_KEY_KEYPAD_DIVIDE, HID_KEY_KEYPAD_MULTIPLY, HID_KEY_KEYPAD_SUBTRACT }, // SW1  SW2  SW3  SW4
  { HID_KEY_KEYPAD_7,    HID_KEY_KEYPAD_8,      HID_KEY_KEYPAD_9,        HID_KEY_KEYPAD_ADD      }, // SW5  SW6  SW7  SW8
  { HID_KEY_KEYPAD_4,    HID_KEY_KEYPAD_5,      HID_KEY_KEYPAD_6,        HID_KEY_NONE            }, // SW9  SW10 SW11 --
  { HID_KEY_KEYPAD_1,    HID_KEY_KEYPAD_2,      HID_KEY_KEYPAD_3,        HID_KEY_KEYPAD_ENTER    }, // SW12 SW13 SW14 SW15
  { HID_KEY_KEYPAD_0,    HID_KEY_NONE,          HID_KEY_KEYPAD_DECIMAL,  HID_KEY_NONE            }, // SW16 --   SW17 --
};

// -------------------------------------------------------------- USB HID ---
static const uint8_t HID_REPORT_DESC[] = { TUD_HID_REPORT_DESC_KEYBOARD() };
Adafruit_USBD_HID usb_hid;

// Host -> device: keyboard LED state. Bit 0 = Num Lock.
// Mirrors Num Lock on the XIAO's blue LED (active low).
static void hidOutputCallback(uint8_t report_id, hid_report_type_t report_type,
                              uint8_t const *buffer, uint16_t bufsize) {
  (void)report_id;
  if (report_type != HID_REPORT_TYPE_OUTPUT || bufsize < 1) return;
#ifdef LED_BLUE
  digitalWrite(LED_BLUE, (buffer[0] & KEYBOARD_LED_NUMLOCK) ? LOW : HIGH);
#endif
}

// ---------------------------------------------------------- matrix state ---
static bool    stableState[NUM_ROWS][NUM_COLS];   // debounced state
static uint8_t debounceCnt[NUM_ROWS][NUM_COLS];
static uint8_t lastReport[6];
static bool    reportDirty = true;
static uint32_t lastScanUs = 0;

static void matrixInit() {
#if SCAN_DRIVE_ROWS
  for (uint8_t r = 0; r < NUM_ROWS; r++) pinMode(ROW_PINS[r], INPUT);          // high-Z
  for (uint8_t c = 0; c < NUM_COLS; c++) pinMode(COL_PINS[c], INPUT_PULLUP);
#else
  for (uint8_t c = 0; c < NUM_COLS; c++) pinMode(COL_PINS[c], INPUT);          // high-Z
  for (uint8_t r = 0; r < NUM_ROWS; r++) pinMode(ROW_PINS[r], INPUT_PULLUP);
#endif
}

// Reads the raw (undebounced) matrix. A pressed key reads true.
// Undriven lines are left high-Z, so only one line is ever pulled low.
static void matrixScanRaw(bool raw[NUM_ROWS][NUM_COLS]) {
#if SCAN_DRIVE_ROWS
  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    pinMode(ROW_PINS[r], OUTPUT);
    digitalWrite(ROW_PINS[r], LOW);
    delayMicroseconds(5);                       // let the line settle
    for (uint8_t c = 0; c < NUM_COLS; c++) raw[r][c] = (digitalRead(COL_PINS[c]) == LOW);
    pinMode(ROW_PINS[r], INPUT);
  }
#else
  for (uint8_t c = 0; c < NUM_COLS; c++) {
    pinMode(COL_PINS[c], OUTPUT);
    digitalWrite(COL_PINS[c], LOW);
    delayMicroseconds(5);
    for (uint8_t r = 0; r < NUM_ROWS; r++) raw[r][c] = (digitalRead(ROW_PINS[r]) == LOW);
    pinMode(COL_PINS[c], INPUT);
  }
#endif
}

// Symmetric debounce: a key changes state only after DEBOUNCE_SCANS
// consecutive scans disagree with its current stable state.
static void matrixDebounce(bool raw[NUM_ROWS][NUM_COLS]) {
  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    for (uint8_t c = 0; c < NUM_COLS; c++) {
      if (raw[r][c] == stableState[r][c]) {
        debounceCnt[r][c] = 0;
      } else if (++debounceCnt[r][c] >= DEBOUNCE_SCANS) {
        stableState[r][c] = raw[r][c];
        debounceCnt[r][c] = 0;
        reportDirty = true;
      }
    }
  }
}

// Builds a 6-key boot-protocol report from the debounced matrix.
static void buildReport(uint8_t keys[6]) {
  memset(keys, 0, 6);
  uint8_t n = 0;
  for (uint8_t r = 0; r < NUM_ROWS && n < 6; r++) {
    for (uint8_t c = 0; c < NUM_COLS && n < 6; c++) {
      if (!stableState[r][c]) continue;
      uint8_t code = KEYMAP[r][c];
      if (code == HID_KEY_NONE) continue;
      bool dup = false;                         // 2u keys can map twice
      for (uint8_t i = 0; i < n; i++) if (keys[i] == code) dup = true;
      if (!dup) keys[n++] = code;
    }
  }
}

// ------------------------------------------------------------------ main ---
void setup() {
#ifdef LED_BLUE
  pinMode(LED_BLUE, OUTPUT);
  digitalWrite(LED_BLUE, HIGH);                 // off
#endif

  usb_hid.setBootProtocol(HID_ITF_PROTOCOL_KEYBOARD);
  usb_hid.setPollInterval(2);
  usb_hid.setReportDescriptor(HID_REPORT_DESC, sizeof(HID_REPORT_DESC));
  usb_hid.setReportCallback(NULL, hidOutputCallback);
  usb_hid.setStringDescriptor("Choc Numpad");
  usb_hid.begin();

  // Re-enumerate if the device was already mounted before begin()
  if (TinyUSBDevice.mounted()) {
    TinyUSBDevice.detach();
    delay(10);
    TinyUSBDevice.attach();
  }

  matrixInit();
  memset(lastReport, 0, sizeof(lastReport));
}

void loop() {
  uint32_t now = micros();
  if ((uint32_t)(now - lastScanUs) < SCAN_INTERVAL_US) return;
  lastScanUs = now;

  bool raw[NUM_ROWS][NUM_COLS];
  matrixScanRaw(raw);
  matrixDebounce(raw);

  if (!reportDirty) return;

  // Wake a sleeping host when a key is pressed
  if (TinyUSBDevice.suspended()) {
    TinyUSBDevice.remoteWakeup();
    return;                                     // retry once the bus is awake
  }
  if (!usb_hid.ready()) return;                 // keep dirty, retry next scan

  uint8_t keys[6];
  buildReport(keys);
  if (memcmp(keys, lastReport, 6) == 0) {       // nothing visible changed
    reportDirty = false;
    return;
  }

  bool ok;
  if (keys[0] == 0) ok = usb_hid.keyboardRelease(0);
  else              ok = usb_hid.keyboardReport(0, 0, keys);

  if (ok) {
    memcpy(lastReport, keys, 6);
    reportDirty = false;
  }
}
