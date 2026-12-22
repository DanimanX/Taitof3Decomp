/* ROM 0x0342EE: AI handlers 0x0342EE-0x03433B (reached by call 0x0342F2), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

int Kk_0342EE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0342F8u: goto L_0342F8;
    case 0x034302u: goto L_034302;
    case 0x03431Cu: goto L_03431C;
    case 0x034338u: goto L_034338;
    default: goto L_0342EE;
    }

L_0342EE:
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x0342EE move.w #$4, d0 */
    push_long(m, r, 0x0342F8u);                                        /* 0x0342F2 jsr $2aa22.l */
    return s_02AA22(m, r);
L_0342F8:
    if ((r->sr & 4u) != 0u) return leave(r, 0x0337C8u);                /* 0x0342F8 beq.w $337c8 */
L_0342FC:
    push_long(m, r, 0x034302u);                                        /* 0x0342FC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034302:
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x44) {                       /* 0x034302 cmpi.w #$44, $8(a2); 0x034308 bge.b $34312 */
        if ((int32_t)r->d[7] >= 0) return leave(r, 0x0337C8u);         /* 0x03430A tst.l d7; 0x03430C bpl.w $337c8 */
        goto L_0342FC;                                                 /* 0x034310 bra.b $342fc */
    }
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x034312 move.w #$2c, d0 */
    push_long(m, r, 0x03431Cu);                                        /* 0x034316 jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_03431C:
    if ((uint16_t)r->d[2] > 0x50u) return leave(r, 0x0337C8u);         /* 0x03431C cmpi.w #$50, d2; 0x034320 bhi.w $337c8 */
    push_long(m, r, 0x03432Au);                                        /* 0x034324 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x03432A beq.w $337c8 */
    r->d[0] = set_word(r->d[0], 0x34u);                                /* 0x03432E move.w #$34, d0 */
    push_long(m, r, 0x034338u);                                        /* 0x034332 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_034338:
    return leave(r, 0x0337C8u);                                        /* 0x034338 bra.w $337c8 */
}
