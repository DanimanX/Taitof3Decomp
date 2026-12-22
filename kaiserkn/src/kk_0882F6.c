#include "kk_auto.h"

/* ROM 0x0882FA: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0882F6(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x000882FAu: goto L0882FA;
    case 0x00088302u: goto L088302;
    case 0x0008830Eu: goto L08830E;
    case 0x0008831Cu: goto L08831C;
    case 0x0008832Cu: goto L08832C;
    case 0x0008833Cu: goto L08833C;
    case 0x0008834Cu: goto L08834C;
    case 0x0008835Cu: goto L08835C;
    case 0x00088366u: goto L088366;
    case 0x0008836Au: goto L08836A;
    case 0x00088372u: goto L088372;
    case 0x000883A0u: goto L0883A0;
    case 0x000883A8u: goto L0883A8;
    case 0x000883B0u: goto L0883B0;
    case 0x000883BAu: goto L0883BA;
    case 0x000883CCu: goto L0883CC;
    case 0x000883D8u: goto L0883D8;
    case 0x000883E2u: goto L0883E2;
    case 0x000883E4u: goto L0883E4;
    case 0x000883EEu: goto L0883EE;
    case 0x00088404u: goto L088404;
    case 0x0008840Cu: goto L08840C;
    case 0x00088410u: goto L088410;
    case 0x0008841Cu: goto L08841C;
    case 0x0008843Cu: goto L08843C;
    case 0x00088440u: goto L088440;
    case 0x00088448u: goto L088448;
    case 0x0008844Cu: goto L08844C;
    case 0x0008845Eu: goto L08845E;
    case 0x00088462u: goto L088462;
    case 0x0008846Cu: goto L08846C;
    case 0x0008847Au: goto L08847A;
    case 0x00088486u: goto L088486;
    case 0x00088498u: goto L088498;
    case 0x000884A6u: goto L0884A6;
    case 0x000884BAu: goto L0884BA;
    case 0x000884D6u: goto L0884D6;
    case 0x000884E0u: goto L0884E0;
    case 0x000884E8u: goto L0884E8;
    case 0x000884ECu: goto L0884EC;
    case 0x000884FEu: goto L0884FE;
    case 0x0008850Cu: goto L08850C;
    case 0x00088516u: goto L088516;
    case 0x0008853Au: goto L08853A;
    case 0x00088542u: goto L088542;
    case 0x0008854Cu: goto L08854C;
    case 0x0008855Eu: goto L08855E;
    case 0x00088566u: goto L088566;
    case 0x00088570u: goto L088570;
    case 0x0008857Au: goto L08857A;
    case 0x00088582u: goto L088582;
    case 0x00088586u: goto L088586;
    case 0x0008858Eu: goto L08858E;
    case 0x000885A8u: goto L0885A8;
    case 0x000885C0u: goto L0885C0;
    default: return -1;
    }
L0882FA:
    /* 0x0882FA lea.l $8829e(pc), a0 */ r->a[0] = 0x0008829Eu;
    /* 0x0882FE jsr $87492(pc) */ push_long(m, r, 0x00088302u); r->pc = 0x00087492u; return 0;
L088302:
    /* 0x088302 move.w #$3, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x3u);
    /* 0x088306 move.w d0, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0]);
    /* 0x088308 jsr $43434.l */ push_long(m, r, 0x0008830Eu); r->pc = 0x00043434u; return 0;
L08830E:
    /* 0x08830E move.l #$8836a, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008836Au);
    /* 0x088314 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088318 jsr $c56.w */ push_long(m, r, 0x0008831Cu); r->pc = 0xC56u; return 0;
L08831C:
    /* 0x08831C addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x08831E move.l #$886f4, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x000886F4u);
    /* 0x088324 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088328 jsr $c56.w */ push_long(m, r, 0x0008832Cu); r->pc = 0xC56u; return 0;
L08832C:
    /* 0x08832C addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x08832E move.l #$88770, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x00088770u);
    /* 0x088334 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088338 jsr $c56.w */ push_long(m, r, 0x0008833Cu); r->pc = 0xC56u; return 0;
L08833C:
    /* 0x08833C addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x08833E move.l #$887ec, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x000887ECu);
    /* 0x088344 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088348 jsr $c56.w */ push_long(m, r, 0x0008834Cu); r->pc = 0xC56u; return 0;
L08834C:
    /* 0x08834C addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
    /* 0x08834E move.l #$8a632, -(a7) */ r->a[7] -= 4u; wr32(m, r->a[7], 0x0008A632u);
    /* 0x088354 move.w #$a, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0xAu);
    /* 0x088358 jsr $cdc.w */ push_long(m, r, 0x0008835Cu); r->pc = 0xCDCu; return 0;
L08835C:
    /* 0x08835C addq.l #$6, a7 */ r->a[7] = r->a[7] + 0x6u;
L08835E:
    /* 0x08835E move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088362 jsr $a86.w */ push_long(m, r, 0x00088366u); r->pc = 0xA86u; return 0;
L088366:
    /* 0x088366 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088368 bra.b $8835e */ goto L08835E;
L08836A:
    /* 0x08836A move.w #$14, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x14u);
    /* 0x08836E jsr $a86.w */ push_long(m, r, 0x00088372u); r->pc = 0xA86u; return 0;
L088372:
    /* 0x088372 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088374 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x088378 move.l #$1400000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x01400000u);
    /* 0x088380 move.l #$780000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00780000u);
    /* 0x088388 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x08838E move.w #$310, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x310u);
    /* 0x088394 lea.l $885d2(pc), a0 */ r->a[0] = 0x000885D2u;
    /* 0x088398 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08839C jsr $87514(pc) */ push_long(m, r, 0x000883A0u); r->pc = 0x00087514u; return 0;
L0883A0:
    /* 0x0883A0 subq.w #$8, -$20(a6) */ wr16(m, r->a[6] - 0x20u, rd16(m, r->a[6] - 0x20u) - 0x8u);
    /* 0x0883A4 jsr $88586(pc) */ push_long(m, r, 0x000883A8u); r->pc = 0x00088586u; return 0;
L0883A8:
    /* 0x0883A8 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0883AC jsr $a86.w */ push_long(m, r, 0x000883B0u); r->pc = 0xA86u; return 0;
L0883B0:
    /* 0x0883B0 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0883B2 cmpi.w #$48, -$20(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x20u)) > (int16_t)(0x48u);
    /* 0x0883B8 bgt.b $883a0 */ if (take) goto L0883A0;
L0883BA:
    /* 0x0883BA move.w #$40, -$20(a6) */ wr16(m, r->a[6] - 0x20u, 0x40u);
    /* 0x0883C0 lea.l $885d8(pc), a0 */ r->a[0] = 0x000885D8u;
    /* 0x0883C4 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0883C8 jsr $87514(pc) */ push_long(m, r, 0x000883CCu); r->pc = 0x00087514u; return 0;
L0883CC:
    /* 0x0883CC moveq #$0, d6 */ r->d[6] = 0x0u;
    /* 0x0883CE moveq #$9, d7 */ r->d[7] = 0x9u;
L0883D0:
    /* 0x0883D0 cmpi.w #$38, -$1c(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x1Cu)) >= (int16_t)(0x38u);
    /* 0x0883D6 bge.b $883e4 */ if (take) goto L0883E4;
L0883D8:
    /* 0x0883D8 move.b #$1, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x1u);
    /* 0x0883DE subq.w #$1, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 0x1u); take = (int16_t)(uint16_t)r->d[7] >= 0;
    /* 0x0883E0 bpl.b $88400 */ if (take) goto L088400;
L0883E2:
    /* 0x0883E2 bra.b $88410 */ goto L088410;
L0883E4:
    /* 0x0883E4 cmpi.l #$885dc, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x000885DCu;
    /* 0x0883EC bcs.b $88400 */ if (take) goto L088400;
L0883EE:
    /* 0x0883EE addi.l #$48000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x00048000u);
    /* 0x0883F6 subi.l #$5000, d6 */ r->d[6] = r->d[6] - 0x5000u;
    /* 0x0883FC add.l d6, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[6]);
L088400:
    /* 0x088400 jsr $88586(pc) */ push_long(m, r, 0x00088404u); r->pc = 0x00088586u; return 0;
L088404:
    /* 0x088404 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088408 jsr $a86.w */ push_long(m, r, 0x0008840Cu); r->pc = 0xA86u; return 0;
L08840C:
    /* 0x08840C addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08840E bra.b $883d0 */ goto L0883D0;
L088410:
    /* 0x088410 lea.l $885ee(pc), a0 */ r->a[0] = 0x000885EEu;
    /* 0x088414 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088418 jsr $87514(pc) */ push_long(m, r, 0x0008841Cu); r->pc = 0x00087514u; return 0;
L08841C:
    /* 0x08841C move.l #$20000, d6 */ r->d[6] = 0x00020000u;
L088422:
    /* 0x088422 subi.l #$12000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) - 0x00012000u);
    /* 0x08842A subi.l #$6000, d6 */ r->d[6] = r->d[6] - 0x6000u;
    /* 0x088430 add.l d6, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[6]);
    /* 0x088434 cmpi.w #$28, -$1c(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x1Cu)) <= (int16_t)(0x28u);
    /* 0x08843A ble.b $8844c */ if (take) goto L08844C;
L08843C:
    /* 0x08843C jsr $88586(pc) */ push_long(m, r, 0x00088440u); r->pc = 0x00088586u; return 0;
L088440:
    /* 0x088440 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088444 jsr $a86.w */ push_long(m, r, 0x00088448u); r->pc = 0xA86u; return 0;
L088448:
    /* 0x088448 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08844A bra.b $88422 */ goto L088422;
L08844C:
    /* 0x08844C move.w #$28, -$1c(a6) */ wr16(m, r->a[6] - 0x1Cu, 0x28u);
    /* 0x088452 lea.l $885fc(pc), a0 */ r->a[0] = 0x000885FCu;
    /* 0x088456 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08845A jsr $87514(pc) */ push_long(m, r, 0x0008845Eu); r->pc = 0x00087514u; return 0;
L08845E:
    /* 0x08845E jsr $88586(pc) */ push_long(m, r, 0x00088462u); r->pc = 0x00088586u; return 0;
L088462:
    /* 0x088462 cmpi.l #$88618, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00088618u;
    /* 0x08846A bcs.b $88472 */ if (take) goto L088472;
L08846C:
    /* 0x08846C move.b #$2, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x2u);
L088472:
    /* 0x088472 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x088476 jsr $a86.w */ push_long(m, r, 0x0008847Au); r->pc = 0xA86u; return 0;
L08847A:
    /* 0x08847A addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08847C cmpi.l #$88630, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00088630u;
    /* 0x088484 bcs.b $8845e */ if (take) goto L08845E;
L088486:
    /* 0x088486 move.w #$210, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x210u);
    /* 0x08848C lea.l $88636(pc), a0 */ r->a[0] = 0x00088636u;
    /* 0x088490 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088494 jsr $87514(pc) */ push_long(m, r, 0x00088498u); r->pc = 0x00087514u; return 0;
L088498:
    /* 0x088498 move.l #$5c000, d6 */ r->d[6] = 0x0005C000u;
L08849E:
    /* 0x08849E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0884A2 jsr $874ba(pc) */ push_long(m, r, 0x000884A6u); r->pc = 0x000874BAu; return 0;
L0884A6:
    /* 0x0884A6 move.l -$6(a6), d1 */ r->d[1] = rd32(m, r->a[6] - 0x6u);
    /* 0x0884AA cmpi.l #$8867a, d1 */ take = r->d[1] >= 0x0008867Au;
    /* 0x0884B0 bcc.b $884ec */ if (take) goto L0884EC;
    /* 0x0884B2 cmpi.l #$8864e, d1 */ take = r->d[1] < 0x0008864Eu;
    /* 0x0884B8 bcs.b $884dc */ if (take) goto L0884DC;
L0884BA:
    /* 0x0884BA addi.l #$30000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + 0x00030000u);
    /* 0x0884C2 subi.l #$6000, d6 */ r->d[6] = r->d[6] - 0x6000u;
    /* 0x0884C8 add.l d6, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[6]);
    /* 0x0884CC cmpi.l #$8866a, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x0008866Au;
    /* 0x0884D4 bcs.b $884dc */ if (take) goto L0884DC;
L0884D6:
    /* 0x0884D6 move.w #$110, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x110u);
L0884DC:
    /* 0x0884DC jsr $8858e(pc) */ push_long(m, r, 0x000884E0u); r->pc = 0x0008858Eu; return 0;
L0884E0:
    /* 0x0884E0 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0884E4 jsr $a86.w */ push_long(m, r, 0x000884E8u); r->pc = 0xA86u; return 0;
L0884E8:
    /* 0x0884E8 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0884EA bra.b $8849e */ goto L08849E;
L0884EC:
    /* 0x0884EC move.w #$210, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x210u);
    /* 0x0884F2 lea.l $88680(pc), a0 */ r->a[0] = 0x00088680u;
    /* 0x0884F6 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0884FA jsr $87514(pc) */ push_long(m, r, 0x000884FEu); r->pc = 0x00087514u; return 0;
L0884FE:
    /* 0x0884FE move.l #$60000, d6 */ r->d[6] = 0x00060000u;
L088504:
    /* 0x088504 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088508 jsr $874ba(pc) */ push_long(m, r, 0x0008850Cu); r->pc = 0x000874BAu; return 0;
L08850C:
    /* 0x08850C cmpi.l #$88688, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x00088688u;
    /* 0x088514 bcs.b $88536 */ if (take) goto L088536;
L088516:
    /* 0x088516 move.w #$310, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x310u);
    /* 0x08851C subi.l #$13400, -$20(a6) */ wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) - 0x00013400u);
    /* 0x088524 subi.l #$5000, d6 */ r->d[6] = r->d[6] - 0x5000u;
    /* 0x08852A add.l d6, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[6]);
    /* 0x08852E cmpi.w #$28, -$1c(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x1Cu)) <= (int16_t)(0x28u);
    /* 0x088534 ble.b $8854c */ if (take) goto L08854C;
L088536:
    /* 0x088536 jsr $8858e(pc) */ push_long(m, r, 0x0008853Au); r->pc = 0x0008858Eu; return 0;
L08853A:
    /* 0x08853A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08853E jsr $a86.w */ push_long(m, r, 0x00088542u); r->pc = 0xA86u; return 0;
L088542:
    /* 0x088542 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088544 move.b #$3, $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0x3u);
    /* 0x08854A bra.b $88504 */ goto L088504;
L08854C:
    /* 0x08854C move.w #$28, -$1c(a6) */ wr16(m, r->a[6] - 0x1Cu, 0x28u);
    /* 0x088552 lea.l $886a6(pc), a0 */ r->a[0] = 0x000886A6u;
    /* 0x088556 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08855A jsr $87514(pc) */ push_long(m, r, 0x0008855Eu); r->pc = 0x00087514u; return 0;
L08855E:
    /* 0x08855E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x088562 jsr $874ba(pc) */ push_long(m, r, 0x00088566u); r->pc = 0x000874BAu; return 0;
L088566:
    /* 0x088566 cmpi.l #$886b6, -$6(a6) */ take = rd32(m, r->a[6] - 0x6u) < 0x000886B6u;
    /* 0x08856E bcs.b $88576 */ if (take) goto L088576;
L088570:
    /* 0x088570 move.w #$210, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x210u);
L088576:
    /* 0x088576 jsr $8858e(pc) */ push_long(m, r, 0x0008857Au); r->pc = 0x0008858Eu; return 0;
L08857A:
    /* 0x08857A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08857E jsr $a86.w */ push_long(m, r, 0x00088582u); r->pc = 0xA86u; return 0;
L088582:
    /* 0x088582 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x088584 bra.b $8855e */ goto L08855E;
L088586:
    /* 0x088586 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08858A jsr $874ba(pc) */ push_long(m, r, 0x0008858Eu); r->pc = 0x000874BAu; return 0;
L08858E:
    /* 0x08858E move.w #$28, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x28u);
    /* 0x088592 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x088596 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x08859A moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x08859C move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x0885A0 move.w -$16(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x16u));
    /* 0x0885A4 jsr $87558(pc) */ push_long(m, r, 0x000885A8u); r->pc = 0x00087558u; return 0;
L0885A8:
    /* 0x0885A8 move.w #$27, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x27u);
    /* 0x0885AC move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0885B0 move.w d1, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1]);
    /* 0x0885B2 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0885B4 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x0885B8 move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x0885BC jsr $87558(pc) */ push_long(m, r, 0x000885C0u); r->pc = 0x00087558u; return 0;
L0885C0:
    /* 0x0885C0 move.w -$1c(a6), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x0885C4 subi.w #$28, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - 0x28u);
    /* 0x0885C8 move.w d0, $31d4(a5) */ wr16(m, r->a[5] + 0x31D4u, (uint16_t)r->d[0]);
    /* 0x0885CC move.w d0, $33d4(a5) */ wr16(m, r->a[5] + 0x33D4u, (uint16_t)r->d[0]);
    /* 0x0885D0 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
