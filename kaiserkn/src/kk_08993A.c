#include "kk_auto.h"

/* ROM 0x08993A: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08993A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008993Au: goto L08993A;
    case 0x00089966u: goto L089966;
    case 0x00089968u: goto L089968;
    case 0x00089990u: goto L089990;
    case 0x00089996u: goto L089996;
    case 0x0008999Au: goto L08999A;
    case 0x000899A2u: goto L0899A2;
    case 0x000899A6u: goto L0899A6;
    case 0x000899AEu: goto L0899AE;
    default: return -1;
    }
L08993A:
    /* 0x08993A link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x08993E move.l #$1c40000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x01C40000u);
    /* 0x089946 move.l #$500000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x00500000u);
    /* 0x08994E move.w #$2, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x2u);
    /* 0x089954 move.w #$236, -$16(a6) */ wr16(m, r->a[6] - 0x16u, 0x236u);
    /* 0x08995A lea.l $899d4(pc), a0 */ r->a[0] = 0x000899D4u;
L08995E:
    /* 0x08995E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x089962 jsr $87514(pc) */ push_long(m, r, 0x00089966u); r->pc = 0x00087514u; return 0;
L089966:
    /* 0x089966 bra.b $89996 */ goto L089996;
L089968:
    /* 0x089968 tst.b $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) == 0u;
    /* 0x08996C beq.b $89996 */ if (take) goto L089996;
    /* 0x08996E move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x089972 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x089976 move.w #$30, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x30u);
    /* 0x08997A subq.w #$8, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - 0x8u);
    /* 0x08997C addi.w #$2e, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + 0x2Eu);
    /* 0x089980 move.w #$4, d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(0x4u);
    /* 0x089984 move.w #$30c, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x30Cu);
    /* 0x089988 lea.l $8a6c4(pc), a1 */ r->a[1] = 0x0008A6C4u;
    /* 0x08998C jsr $8a690(pc) */ push_long(m, r, 0x00089990u); r->pc = 0x0008A690u; return 0;
L089990:
    /* 0x089990 lea.l $899c8(pc), a0 */ r->a[0] = 0x000899C8u;
    /* 0x089994 bra.b $8995e */ goto L08995E;
L089996:
    /* 0x089996 jsr $899a6(pc) */ push_long(m, r, 0x0008999Au); r->pc = 0x000899A6u; return 0;
L08999A:
    /* 0x08999A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08999E jsr $a86.w */ push_long(m, r, 0x000899A2u); r->pc = 0xA86u; return 0;
L0899A2:
    /* 0x0899A2 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x0899A4 bra.b $89968 */ goto L089968;
L0899A6:
    /* 0x0899A6 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x0899AA jsr $874ba(pc) */ push_long(m, r, 0x000899AEu); r->pc = 0x000874BAu; return 0;
L0899AE:
    /* 0x0899AE move.w #$30, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x30u);
    /* 0x0899B2 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x0899B6 move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x0899BA moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x0899BC move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x0899C0 move.w -$16(a6), d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x16u));
    /* 0x0899C4 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
