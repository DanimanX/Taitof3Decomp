/* ROM 0x08EE12: mid-routine entry of Pb_08EDF6 pushing sprite args, calling Pb_002A70, popping 14 stack bytes, and setting *(A6) to 0x08EDF6 if (D0,D1) are in bounds [-16..320, -16..232] or 0 otherwise. */
#include "pb_auto.h"

int Pb_08EE12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t lb, ub;

    push_word(m, r, 0x01A5u);                       /* 0x08EE12 move.w #$1a5, -(a7) */
    push_word(m, r, d1w);                           /* 0x08EE16 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x08EE18 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08EE1A move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a4 + 0x1Cu));           /* 0x08EE1E move.l $1c(a4), -(a7) */
    push_long(m, r, 0x0008EE28u);                   /* 0x08EE22 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                 /* 0x08EE28 lea.l $e(a7), a7 */

    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)r->d[1];

    lb = rd16(m, 0x0008EE42u);                      /* 0x08EE2C..0x08EE32 cmp2.w $8ee40(pc), d0 ; bcs.b $8ee3e */
    ub = rd16(m, 0x0008EE44u);
    if ((uint16_t)(d0w - lb) > (uint16_t)(ub - lb)) {
        wr32(m, a6, 0u);                            /* 0x08EE3E clr.l (a6) */
        /* Capture stops at 0x08EE40 rts (F3_EXIT=08EDF4,08EE40 F3_INJECT_ABORT=1); SP stays at entry_SP + 2. */
        return 0;
    }

    lb = rd16(m, 0x0008EE46u);                      /* 0x08EE34..0x08EE3A cmp2.w $8ee44(pc), d1 ; bcs.b $8ee3e */
    ub = rd16(m, 0x0008EE48u);
    if ((uint16_t)(d1w - lb) > (uint16_t)(ub - lb)) {
        wr32(m, a6, 0u);                            /* 0x08EE3E clr.l (a6) */
        /* Capture stops at 0x08EE40 rts. */
        return 0;
    }

    wr32(m, a6, 0x0008EDF6u);                       /* 0x08EE3C bra.b $8edee -> move.l #$8edf6, (a6) */
    /* Capture stops at 0x08EDF4 rts (F3_EXIT=08EDF4,08EE40 F3_INJECT_ABORT=1); SP stays at entry_SP + 2. */
    return 0;
}
