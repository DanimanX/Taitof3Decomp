#include "kk_auto.h"

/* ROM 0x089522: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_089522(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x00089522u: goto L089522;
    case 0x00089546u: goto L089546;
    case 0x00089560u: goto L089560;
    case 0x00089566u: goto L089566;
    case 0x00089586u: goto L089586;
    case 0x00089598u: goto L089598;
    case 0x000895B8u: goto L0895B8;
    case 0x000895C0u: goto L0895C0;
    case 0x000895C6u: goto L0895C6;
    case 0x000895FAu: goto L0895FA;
    case 0x00089614u: goto L089614;
    default: return -1;
    }
L089522:
    /* 0x089522 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x089526 clr.l -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0u);
    /* 0x08952A move.l #$10000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00010000u);
    /* 0x089532 move.w #$28, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x28u);
    /* 0x089538 move.w #$ffff, -$14(a6) */ wr16(m, r->a[6] - 0x14u, 0xFFFFu);
L08953E:
    /* 0x08953E cmpi.b #$10, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x10u;
    /* 0x089544 bne.b $8954e */ if (take) goto L08954E;
L089546:
    /* 0x089546 sf.b $760c(a5) */ wr8(m, r->a[5] + 0x760Cu, 0u);
    /* 0x08954A clr.w -$14(a6) */ wr16(m, r->a[6] - 0x14u, 0u);
L08954E:
    /* 0x08954E move.w -$14(a6), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x14u)); take = (int16_t)(uint16_t)r->d[0] < 0;
    /* 0x089552 bmi.b $8957a */ if (take) goto L08957A;
    /* 0x089554 addq.w #$1, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x1u);
    /* 0x089556 move.w d0, -$14(a6) */ wr16(m, r->a[6] - 0x14u, (uint16_t)r->d[0]);
    /* 0x08955A cmpi.w #$1e, d0 */ take = (uint16_t)r->d[0] < 0x1Eu;
    /* 0x08955E bcs.b $8957a */ if (take) goto L08957A;
L089560:
    /* 0x089560 cmpi.w #$46, d0 */ take = (uint16_t)r->d[0] < 0x46u;
    /* 0x089564 bcs.b $895b4 */ if (take) goto L0895B4;
L089566:
    /* 0x089566 move.w #$ffff, -$14(a6) */ wr16(m, r->a[6] - 0x14u, 0xFFFFu);
    /* 0x08956C move.l #$10000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00010000u);
    /* 0x089574 move.w #$3c, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3Cu);
L08957A:
    /* 0x08957A tst.w -$18(a6) */ take = (int16_t)(rd16(m, r->a[6] - 0x18u)) < (int16_t)(0u);
    /* 0x08957E bmi.b $89586 */ if (take) goto L089586;
    /* 0x089580 subq.w #$1, -$18(a6) */ wr16(m, r->a[6] - 0x18u, rd16(m, r->a[6] - 0x18u) - 0x1u);
    /* 0x089584 bra.b $895a2 */ goto L0895A2;
L089586:
    /* 0x089586 move.l -$1c(a6), d0 */ r->d[0] = rd32(m, r->a[6] - 0x1Cu);
    /* 0x08958A subi.l #$200, d0 */ r->d[0] = r->d[0] - 0x200u;
    /* 0x089590 cmpi.l #$3000, d0 */ take = (int32_t)(r->d[0]) >= (int32_t)(0x3000u);
    /* 0x089596 bge.b $8959e */ if (take) goto L08959E;
L089598:
    /* 0x089598 move.l #$3000, d0 */ r->d[0] = 0x3000u;
L08959E:
    /* 0x08959E move.l d0, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, r->d[0]);
L0895A2:
    /* 0x0895A2 move.l -$20(a6), d0 */ r->d[0] = rd32(m, r->a[6] - 0x20u);
    /* 0x0895A6 add.l -$1c(a6), d0 */ r->d[0] = r->d[0] + rd32(m, r->a[6] - 0x1Cu);
    /* 0x0895AA andi.l #$7ffff, d0 */ r->d[0] = r->d[0] & 0x0007FFFFu;
    /* 0x0895B0 move.l d0, -$20(a6) */ wr32(m, r->a[6] - 0x20u, r->d[0]);
L0895B4:
    /* 0x0895B4 jsr $895c6(pc) */ push_long(m, r, 0x000895B8u); r->pc = 0x000895C6u; return 0;
L0895B8:
    /* 0x0895B8 move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x0895BC jsr $a86.w */ push_long(m, r, 0x000895C0u); r->pc = 0xA86u; return 0;
L0895C0:
    /* 0x0895C0 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0895C2 bra.w $8953e */ goto L08953E;
L0895C6:
    /* 0x0895C6 moveq #$5, d7 */ r->d[7] = 0x5u;
    /* 0x0895C8 lea.l $8961c(pc), a3 */ r->a[3] = 0x0008961Cu;
    /* 0x0895CC lea.l $89634(pc), a2 */ r->a[2] = 0x00089634u;
L0895D0:
    /* 0x0895D0 move.w -$20(a6), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0895D4 add.w (a2)+, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[2])); r->a[2] += 2u;
    /* 0x0895D6 andi.w #$7, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x7u);
    /* 0x0895DA move.w $89640(pc, d0.w), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x00089640u + (uint32_t)(int16_t)r->d[0] * 2u));
    /* 0x0895DE nop  */ (void)0;
    /* 0x0895E0 nop  */ (void)0;
    /* 0x0895E2 movem.w (a3)+, d2-d3 */ r->d[2] = (uint32_t)(int16_t)rd16(m, r->a[3]);
    r->d[3] = (uint32_t)(int16_t)rd16(m, r->a[3] + 0x2u);
    r->a[3] += 4u;
    /* 0x0895E6 addi.w #$210, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 0x210u);
    /* 0x0895EA move.w d3, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3]);
    /* 0x0895EC moveq #$1, d4 */ r->d[4] = 0x1u;
    /* 0x0895EE move.w #$316, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x316u);
    /* 0x0895F2 movem.l d1-d3, -(a7) */ push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    /* 0x0895F6 jsr $87558(pc) */ push_long(m, r, 0x000895FAu); r->pc = 0x00087558u; return 0;
L0895FA:
    /* 0x0895FA movem.l (a7)+, d1-d3 */ r->d[1] = rd32(m, r->a[7]);
    r->d[2] = rd32(m, r->a[7] + 0x4u);
    r->d[3] = rd32(m, r->a[7] + 0x8u);
    r->a[7] += 12u;
    /* 0x0895FE move.w d0, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], (uint16_t)r->d[0]);
    /* 0x089600 subq.w #$1, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - 0x1u);
    /* 0x089602 move.l #$80a00000, d4 */ r->d[4] = 0x80A00000u;
    /* 0x089608 move.w #$30a, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Au);
    /* 0x08960C move.w #$12ae, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0x12AEu);
    /* 0x089610 jsr $87558(pc) */ push_long(m, r, 0x00089614u); r->pc = 0x00087558u; return 0;
L089614:
    /* 0x089614 move.w (a7)+, d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[7])); r->a[7] += 2u;
    /* 0x089616 dbra d7, $895d0 */ r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); if ((uint16_t)r->d[7] != 0xFFFFu) goto L0895D0;
    /* 0x08961A rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
