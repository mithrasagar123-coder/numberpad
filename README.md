# Numberpad

## Overview 
<img width="461" height="620" alt="Numpad Front" src="https://github.com/user-attachments/assets/5dd168d3-e6e4-4c55-83cb-fdb93916f9e3" />

<img width="485" height="618" alt="Numpad Back" src="https://github.com/user-attachments/assets/c6465891-3c0f-4e1c-8dc7-298edfbe7e91" />

Behold! It is a numerical keypad that one may utilize to transcribe numerals. This splendiferous device will ensure that you can type as many numbers as your heart desires.

I designed this for my Week 5 project of halflife, a 10-week program where you can design and build hardware projects free of cost!

## Parts
* XIAO-nRF52840-SMD as the microcontroller
* Four test points 
* 14 standard buttons and 3 big buttons to tap tap tap
* Diodes to prevent ghosting
* 3D printing keycaps and stabilizers

## Schematic
<img width="955" height="542" alt="Schematic Overview" src="https://github.com/user-attachments/assets/e1915e45-d639-4e8f-8934-20c1ef555d6c" />

## Board
<img width="520" height="631" alt="Board Overview" src="https://github.com/user-attachments/assets/3fb4ecf8-21de-4519-94da-130c418a6534" />

## CAD
Keycaps and stabilizers [made from OnShape](https://cad.onshape.com/documents/a47571424b4c814351b0be14/w/b8eb7aa614469a25d340b0cc/e/234056c35592d820598489d4?renderMode=0&uiState=6b23861687423f138abeb704). The stabilizers lie flat on the bottom of the big keys, so they won't shake around. 

<img width="518" height="536" alt="Keycaps" src="https://github.com/user-attachments/assets/9d331a1d-f350-4f82-ab55-b494486f6b9f" />

<img width="499" height="312" alt="Stabilizers Front" src="https://github.com/user-attachments/assets/27cc3835-c67a-4ab7-90b2-0ee16104d3d0" />
<img width="811" height="489" alt="Stabilizers Back" src="https://github.com/user-attachments/assets/4f5e301b-a6ee-4b65-9fc6-5c77f8e2634c" />


<img width="792" height="508" alt="CAD Overview" src="https://github.com/user-attachments/assets/1dc1d791-50a6-4667-aec9-0af313be2e05" />

*(PCB board included to show placement, not to be printed)*

## BOM
| Item | Qty | Supplier | Cost/item | Total Cost |
|:---|:---|:---|:---|:---|
| Seeed Studio XIAO nRF52840 | 1 | [Seeed Studio](https://www.seeedstudio.com/Seeed-XIAO-BLE-nRF52840-p-5201.html?srsltid=AYCX9vLsY7zQQ4J1BxVNNOp9EBk7qKUEgk98Upe8GNEmZq4AKlAtIVR- ) | 9.99 | $9.99 | 
| Kailh Hot-swap PCB Socket Hot Plug CPG151101S1 | 1 | [Amazon](https://www.amazon.com/Hot-swap-CPG151101S11-Mechanical-Keyboard-Accessories/dp/B0BVH6M5FP/ref=sr_1_1?crid=4N3ZWOG2OU50&dib=eyJ2IjoiMSJ9.4jfJMBrnUtVfrD9ndIz5DQf2KGpRVNKQKg7VzWaPzfqCmN8wRtn-CuxioYTAZM7J_le9DaDTuo48AzyZbv4usEDCOcVbLoSrmsmEt4__zTFA23pHsHVVnrKMDwcxR2DLIKItCEc3tXjEbG8CxxZy_4e-E5rjG1gwl0BihGRajb4Ug187mv40lm_qdllpb_NRf2nAnVfd99Lw-DiT0rPukzj3ZpuU7-tdgkeGkaxR-_k.TcHBxBgXgSY5zibb6Ua8Kia9CoR0fw0cLB7Z-eAVU9U&dib_tag=se&keywords=Kailh%2BChoc%2BHotswap%2BSocket%2B(Part%2B%23%2BCPG135001S30).&qid=1794433455&sprefix=kailh%2Bchoc%2Bhotswap%2Bsocket%2Bpart%2Bcpg135001s30%2B.%2Caps%2C177&sr=8-1&th=1) | $7.90 | $7.90 | 
| 1N4148 diodes | 1 | [AliExpress](https://www.aliexpress.us/item/3256807783872448.html?spm=a2g0o.productlist.main.1.3d7d2d8bIVKIsa&algo_pvid=5f08884f-26b8-457f-90c0-fd77968b8296&algo_exp_id=5f08884f-26b8-457f-90c0-fd77968b8296-0&pdp_ext_f=%7B%22order%22%3A%221628%22%2C%22eval%22%3A%221%22%2C%22orig_sl_item_id%22%3A%221005007970187200%22%2C%22orig_item_id%22%3A%221005006245109375%22%2C%22fromPage%22%3A%22search%22%7D&pdp_npi=6%40dis%21USD%213.11%211.09%21%21%2120.76%217.29%21%402101f43b17973910681954781e0e13%2112000043081959970%21sea%21US%210%21ABX%211%210%21n_tag%3A-29910%3Bpre%3A5000000223380006%3Bd%3A87101d9a%3Bm03_new_user%3A-29895%3BpisId%3A5000000218152489&curPageLogUid=AZt8Jb8OtGrk&utparam-url=scene%3Asearch%7Cquery_from%3A%7Cx_object_id%3A1005007970187200%7C_p_origin_prod%3A1005006245109375) | $3.11 | $3.11 | 
| Kailh Switch Choc V2 | 1 |  [AliExpress](https://www.aliexpress.us/item/3256812653947991.html?spm=a2g0o.productlist.main.5.46583c5f4cJJz8&algo_pvid=ebc10692-7dcd-47ba-b681-e56178b7efc4&algo_exp_id=ebc10692-7dcd-47ba-b681-e56178b7efc4-4&pdp_ext_f=%7B%22order%22%3A%2254%22%2C%22eval%22%3A%221%22%2C%22fromPage%22%3A%22search%22%7D&pdp_npi=6%40dis%21USD%214.36%211.09%21%21%214.36%211.09%21%402103119c17929747023374751e0eba%2112000059499320560%21sea%21US%218341090660%21ABX%211%210%21n_tag%3A-29910%3Bd%3A87101d9a%3Bm03_new_user%3A-29895%3BpisId%3A5000000218165390&curPageLogUid=EVQYU9kkAF7W&utparam-url=scene%3Asearch%7Cquery_from%3A%7Cx_object_id%3A1005012840262743%7C_p_origin_prod%3A) | $4.36 | $4.36 |
| Keyboard keycaps + stabilizers | 1 | Printing Legion | $1.30 | $1.30 |  |
| PCB | 1 | [JLCPCB](https://cart.jlcpcb.com/quote?stencilLayer=2&stencilWidth=100&stencilLength=100&stencilCounts=5&plateType=1&spm=Jlcpcb.Homepage.1010&spm=Jlcpcb.Instantquote&_t=1794432060372&up_spm=Jlcpcb.Loginpage.1003) | $8.90 | $8.90 | 
| Estimated total shipping |  |  |  | $16.70 |  |
| **Total** |  |  |  | **$52.26** |  |

Thanks for reading! 
