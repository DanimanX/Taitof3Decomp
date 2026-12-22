#include "kk_auto.h"

/* ROM 0x086460: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_086460(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00086460u: goto L086460;
    case 0x00086466u: goto L086466;
    case 0x00086468u: goto L086468;
    case 0x00086470u: goto L086470;
    case 0x00086472u: goto L086472;
    case 0x0008647Eu: goto L08647E;
    case 0x00086480u: goto L086480;
    case 0x00086494u: goto L086494;
    case 0x000864ACu: goto L0864AC;
    case 0x000864B4u: goto L0864B4;
    case 0x000864B6u: goto L0864B6;
    case 0x000864DAu: goto L0864DA;
    case 0x000864E2u: goto L0864E2;
    case 0x000864E4u: goto L0864E4;
    case 0x000864ECu: goto L0864EC;
    case 0x000864F4u: goto L0864F4;
    case 0x00086506u: goto L086506;
    case 0x00086508u: goto L086508;
    case 0x00086512u: goto L086512;
    case 0x00086522u: goto L086522;
    case 0x00086524u: goto L086524;
    case 0x0008652Cu: goto L08652C;
    case 0x0008652Eu: goto L08652E;
    case 0x00086534u: goto L086534;
    case 0x0008653Au: goto L08653A;
    case 0x0008653Eu: goto L08653E;
    case 0x00086546u: goto L086546;
    case 0x0008654Eu: goto L08654E;
    case 0x00086572u: goto L086572;
    case 0x0008657Cu: goto L08657C;
    case 0x00086584u: goto L086584;
    case 0x0008658Eu: goto L08658E;
    case 0x000865ACu: goto L0865AC;
    case 0x000865C2u: goto L0865C2;
    case 0x000865C8u: goto L0865C8;
    case 0x000865D2u: goto L0865D2;
    case 0x000865F6u: goto L0865F6;
    default: return -1;
    }
L086460:
    /* 0x086460 tst.b $5796(a5) */ take = rd8(m, r->a[5] + 0x5796u) == 0u;
    /* 0x086464 beq.b $86468 */ if (take) goto L086468;
L086466:
    /* 0x086466 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L086468:
    /* 0x086468 btst.b #$0, $13a9(a5) */ take = (rd8(m, r->a[5] + 0x13A9u) & (1u << (0x0u & 7u))) == 0u;
    /* 0x08646E beq.b $86472 */ if (take) goto L086472;
L086470:
    /* 0x086470 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L086472:
    /* 0x086472 tst.w $6177(a5) */ take = (int16_t)(rd16(m, r->a[5] + 0x6177u)) < (int16_t)(0u);
    /* 0x086476 bmi.w $865c2 */ if (take) goto L0865C2;
    /* 0x08647A subq.w #$1, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) - 0x1u); take = rd16(m, r->a[2]) == 0u;
    /* 0x08647C beq.b $86480 */ if (take) goto L086480;
L08647E:
    /* 0x08647E rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L086480:
    /* 0x086480 move.l #$864ac, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x000864ACu);
    /* 0x086488 movea.l $2(a2), a0 */ r->a[0] = rd32(m, r->a[2] + 0x2u);
    /* 0x08648C movem.w (a0)+, d2-d3 */ r->d[2] = (uint32_t)(int16_t)rd16(m, r->a[0]);
    r->d[3] = (uint32_t)(int16_t)rd16(m, r->a[0] + 0x2u);
    r->a[0] += 4u;
    /* 0x086490 tst.w (a0) */ take = rd16(m, r->a[0]) == 0u;
    /* 0x086492 beq.b $864a0 */ if (take) goto L0864A0;
L086494:
    /* 0x086494 move.w #$ff, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0xFFu);
    /* 0x086498 and.w $5e9a(a5), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & rd16(m, r->a[5] + 0x5E9Au));
    /* 0x08649C ext.w d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int8_t)(uint16_t)r->d[0]);
    /* 0x08649E add.w d0, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0]);
L0864A0:
    /* 0x0864A0 movem.w d2-d3, $a(a2) */ wr16(m, r->a[2] + 0xAu, r->d[2]);
    wr16(m, r->a[2] + 0xAu + 0x2u, r->d[3]);
    /* 0x0864A6 move.l a0, $2(a2) */ wr32(m, r->a[2] + 0x2u, r->a[0]);
    /* 0x0864AA rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0864AC:
    /* 0x0864AC btst.b #$0, $13a9(a5) */ take = (rd8(m, r->a[5] + 0x13A9u) & (1u << (0x0u & 7u))) == 0u;
    /* 0x0864B2 beq.b $864b6 */ if (take) goto L0864B6;
L0864B4:
    /* 0x0864B4 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0864B6:
    /* 0x0864B6 move.w (a2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x0864B8 addi.w #$122e, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x122Eu);
    /* 0x0864BC movem.w $a(a2), d2-d3 */ r->d[2] = (uint32_t)(int16_t)rd16(m, r->a[2] + 0xAu);
    r->d[3] = (uint32_t)(int16_t)rd16(m, r->a[2] + 0xAu + 0x2u);
    /* 0x0864C2 sub.w -$7ed4(a5), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7ED4u));
    /* 0x0864C6 sub.w -$7ebc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7EBCu));
    /* 0x0864CA move.l #$80fffe, d4 */ r->d[4] = 0x0080FFFEu;
    /* 0x0864D0 move.w #$3f0, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x3F0u);
    /* 0x0864D4 jsr $3e3c.l */ push_long(m, r, 0x000864DAu); r->pc = 0x3E3Cu; return 0;
L0864DA:
    /* 0x0864DA addq.w #$1, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) + 0x1u);
    /* 0x0864DC cmpi.w #$8, (a2) */ take = rd16(m, r->a[2]) == 0x8u;
    /* 0x0864E0 beq.b $864e4 */ if (take) goto L0864E4;
L0864E2:
    /* 0x0864E2 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0864E4:
    /* 0x0864E4 tst.b $5796(a5) */ take = rd8(m, r->a[5] + 0x5796u) != 0u;
    /* 0x0864E8 bne.w $8657c */ if (take) goto L08657C;
L0864EC:
    /* 0x0864EC tst.w $6177(a5) */ take = (int16_t)(rd16(m, r->a[5] + 0x6177u)) < (int16_t)(0u);
    /* 0x0864F0 bmi.w $865c2 */ if (take) goto L0865C2;
L0864F4:
    /* 0x0864F4 move.l #$e60001f, d0 */ r->d[0] = 0x0E60001Fu;
    /* 0x0864FA lea.l $866c8.l, a0 */ r->a[0] = 0x000866C8u;
    /* 0x086500 jsr $27fa.l */ push_long(m, r, 0x00086506u); r->pc = 0x27FAu; return 0;
L086506:
    /* 0x086506 beq.b $86512 */ if (r->sr & 4u) goto L086512;
L086508:
    /* 0x086508 move.l #$864e4, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x000864E4u);
    /* 0x086510 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L086512:
    /* 0x086512 move.l #$86524, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x00086524u);
    /* 0x08651A clr.w (a2) */ wr16(m, r->a[2], 0u);
    /* 0x08651C jsr $86620.l */ push_long(m, r, 0x00086522u); r->pc = 0x00086620u; return 0;
L086522:
    /* 0x086522 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L086524:
    /* 0x086524 btst.b #$0, $13a9(a5) */ take = (rd8(m, r->a[5] + 0x13A9u) & (1u << (0x0u & 7u))) == 0u;
    /* 0x08652A beq.b $8652e */ if (take) goto L08652E;
L08652C:
    /* 0x08652C rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L08652E:
    /* 0x08652E tst.b $6176(a5) */ take = rd8(m, r->a[5] + 0x6176u) == 0u;
    /* 0x086532 beq.b $8653e */ if (take) goto L08653E;
L086534:
    /* 0x086534 jsr $8663a.l */ push_long(m, r, 0x0008653Au); r->pc = 0x0008663Au; return 0;
L08653A:
    /* 0x08653A bra.w $8657c */ goto L08657C;
L08653E:
    /* 0x08653E tst.w $6177(a5) */ take = (int16_t)(rd16(m, r->a[5] + 0x6177u)) < (int16_t)(0u);
    /* 0x086542 bmi.w $865c2 */ if (take) goto L0865C2;
L086546:
    /* 0x086546 tst.w ([$2, a2]) */ take = rd16(m, rd32(m, r->a[2] + 2u)) != 0u;
    /* 0x08654C bne.b $86572 */ if (take) goto L086572;
L08654E:
    /* 0x08654E move.w (a2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x086550 lea.l $626200.l, a0 */ r->a[0] = 0x00626200u;
    /* 0x086556 adda.w -$7ef8(a5), a0 */ r->a[0] = r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8u);
    /* 0x08655A move.w #$6f, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x6Fu);
    /* 0x08655E move.l $ee(a16, d0.w * 4), d6 */ r->d[6] = rd32(m, 0x0008664Eu + (uint32_t)(int16_t)r->d[0] * 4u);
    /* 0x086564 move.l #$f0fff0ff, d5 */ r->d[5] = 0xF0FFF0FFu;
L08656A:
    /* 0x08656A and.l d5, (a0) */ wr32(m, r->a[0], rd32(m, r->a[0]) & r->d[5]);
    /* 0x08656C or.l d6, (a0)+ */ wr32(m, r->a[0], rd32(m, r->a[0]) | r->d[6]); r->a[0] += 4u;
    /* 0x08656E dbra d7, $8656a */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L08656A;
L086572:
    /* 0x086572 addq.w #$1, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) + 0x1u);
    /* 0x086574 andi.w #$f, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) & 0xFu); take = rd16(m, r->a[2]) == 0u;
    /* 0x086578 beq.b $8657c */ if (take) goto L08657C;
    /* 0x08657A rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L08657C:
    /* 0x08657C tst.w $6177(a5) */ take = (int16_t)(rd16(m, r->a[5] + 0x6177u)) < (int16_t)(0u);
    /* 0x086580 bmi.w $865c2 */ if (take) goto L0865C2;
L086584:
    /* 0x086584 move.w ([$2, a2], $2), (a2) */ wr16(m, r->a[2], rd16(m, rd32(m, r->a[2] + 2u) + 2u)); take = (int16_t)rd16(m, r->a[2]) >= 0;
    /* 0x08658C bpl.b $865ac */ if (take) goto L0865AC;
L08658E:
    /* 0x08658E lea.l $8669e.l, a0 */ r->a[0] = 0x0008669Eu;
    /* 0x086594 move.w (a0)+, (a2) */ wr16(m, r->a[2], rd16(m, r->a[0])); r->a[0] += 2u;
    /* 0x086596 move.l a0, $2(a2) */ wr32(m, r->a[2] + 0x2u, r->a[0]);
    /* 0x08659A moveq #$7f, d0 */ r->d[0] = 0x7Fu;
    /* 0x08659C and.w $5e9a(a5), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & rd16(m, r->a[5] + 0x5E9Au));
    /* 0x0865A0 add.w d0, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) + (uint16_t)r->d[0]);
    /* 0x0865A2 move.l #$86460, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x00086460u);
    /* 0x0865AA rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0865AC:
    /* 0x0865AC addq.l #$4, $2(a2) */ wr32(m, r->a[2] + 0x2u, rd32(m, r->a[2] + 0x2u) + 0x4u);
    /* 0x0865B0 moveq #$3f, d0 */ r->d[0] = 0x3Fu;
    /* 0x0865B2 and.w $5e9a(a5), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & rd16(m, r->a[5] + 0x5E9Au));
    /* 0x0865B6 add.w d0, (a2) */ wr16(m, r->a[2], rd16(m, r->a[2]) + (uint16_t)r->d[0]);
    /* 0x0865B8 move.l #$86460, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x00086460u);
    /* 0x0865C0 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0865C2:
    /* 0x0865C2 jsr $86620.l */ push_long(m, r, 0x000865C8u); r->pc = 0x00086620u; return 0;
L0865C8:
    /* 0x0865C8 move.l #$865d2, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x000865D2u);
    /* 0x0865D0 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0865D2:
    /* 0x0865D2 lea.l $627400.l, a0 */ r->a[0] = 0x00627400u;
    /* 0x0865D8 adda.w -$7ef8(a5), a0 */ r->a[0] = r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8u);
    /* 0x0865DC move.w #$6f, d7 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(0x6Fu);
    /* 0x0865E0 move.l #$5fff5fff, d6 */ r->d[6] = 0x5FFF5FFFu;
L0865E6:
    /* 0x0865E6 and.l d6, (a0)+ */ wr32(m, r->a[0], rd32(m, r->a[0]) & r->d[6]); r->a[0] += 4u;
    /* 0x0865E8 dbra d7, $865e6 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L0865E6;
    /* 0x0865EC move.l #$865f6, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x000865F6u);
    /* 0x0865F4 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0865F6:
    /* 0x0865F6 lea.l $611780.l, a0 */ r->a[0] = 0x00611780u;
    /* 0x0865FC move.l #$fdffffff, d0 */ r->d[0] = 0xFDFFFFFFu;
    /* 0x086602 moveq #$c, d7 */ r->d[7] = 0xCu;
    r->pc = 0x00086604u; return 0;
}
