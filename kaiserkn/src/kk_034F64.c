/* ROM 0x034F64: AI handlers 0x034F64-0x034FB5 (targets of the weight table 0x03493E), ending in 0x0337C8, 0x034CF0 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_034F64(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034F6Eu: goto L_034F6E;
    case 0x034F9Eu: goto L_034F9E;   /* other entry of this span */
    case 0x034F6Au: goto L_034F6A;
    case 0x034F7Eu: goto L_034F7E;
    case 0x034F9Au: goto L_034F9A;
    case 0x034FA4u: goto L_034FA4;
    case 0x034FAEu: goto L_034FAE;
    default: goto L_034F64;
    }

L_034F64:
    push_long(m, r, 0x034F6Au);                                        /* 0x034F64 jsr $34ed2.l */
    return leave(r, 0x034ED2u);
L_034F6A:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                /* 0x034F6A beq.w $34cf0 */
L_034F6E:
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x034F6E move.w #$5, d0 */
    r->a[0] = 0x034634u;                                               /* 0x034F72 lea.l $34634.l, a0 */
    push_long(m, r, 0x034F7Eu);                                        /* 0x034F78 jsr $34fb6.l */
    return leave(r, 0x034FB6u);
L_034F7E:
    if ((uint16_t)r->d[2] > 0x50u) return leave(r, 0x0337C8u);         /* 0x034F7E cmpi.w #$50, d2; 0x034F82 bhi.w $337c8 */
    push_long(m, r, 0x034F8Cu);                                        /* 0x034F86 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x034F8C beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x37u);                                /* 0x034F90 move.w #$37, d0 */
    push_long(m, r, 0x034F9Au);                                        /* 0x034F94 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034F9A:
    return leave(r, 0x0337C8u);                                        /* 0x034F9A bra.w $337c8 */
L_034F9E:
    push_long(m, r, 0x034FA4u);                                        /* 0x034F9E jsr $34ed2.l */
    return leave(r, 0x034ED2u);
L_034FA4:
    if ((r->sr & 4u) != 0u) return leave(r, 0x034CF0u);                /* 0x034FA4 beq.w $34cf0 */
    push_long(m, r, 0x034FAEu);                                        /* 0x034FA8 jsr $34c50.l */
    return leave(r, 0x034C50u);
L_034FAE:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x034FAE beq.w $337c8 */
    goto L_034F6E;                                                     /* 0x034FB2 bra.w $34f6e */
}
