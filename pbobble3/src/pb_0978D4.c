/* ROM 0x0978D4: update 3 palette animation timers at A5+0x3092 (14 bytes each) and queue palette transfers via Pb_002E0E. */
#include "pb_auto.h"

int Pb_0978D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a4;
    uint16_t d7;

    r->a[7] = sp - 16u;                             /* 0x0978D4 movem.l d0/d7/a0/a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[4]);

    a4 = a5 + 0x3092u;                              /* 0x0978D8 lea.l $3092(a5), a4 */
    d7 = 2u;                                        /* 0x0978DC move.w #$2, d7 */

    for (;;) {
        uint16_t cnt = (uint16_t)(rd16(m, a4 + 2u) - 1u); /* 0x0978E0 subq.w #$1, $2(a4) */
        wr16(m, a4 + 2u, cnt);
        if ((int16_t)cnt <= 0) {                    /* 0x0978E4 bgt.b $97918 */
            uint16_t idx;
            uint32_t tbl, ptr;

            wr16(m, a4 + 2u, rd16(m, a4));          /* 0x0978E6 move.w (a4), $2(a4) */
            idx = (uint16_t)(rd16(m, a4 + 6u) + 1u); /* 0x0978EA-0x0978EE move.w $6(a4), d0 ; addq.w #$1, d0 */
            if ((int16_t)idx >= (int16_t)rd16(m, a4 + 4u)) /* 0x0978F0-0x0978F4 cmp.w $4(a4), d0 ; blt.b $978f8 */
                idx = 0u;                           /* 0x0978F6 (no capture reaches it yet, not counted) */
            r->d[0] = set_word(r->d[0], idx);
            wr16(m, a4 + 6u, idx);                  /* 0x0978F8 move.w d0, $6(a4) */

            tbl = rd32(m, a4 + 0x0Au);              /* 0x0978FC movea.l $a(a4), a0 */
            ptr = rd32(m, tbl + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x097900 movea.l (a0, d0.w * 4), a0 */
            r->a[0] = ptr;

            push_word(m, r, 0x0010u);               /* 0x097904 move.w #$10, -(a7) */
            push_word(m, r, rd16(m, a4 + 8u));      /* 0x097908 move.w $8(a4), -(a7) */
            push_long(m, r, ptr);                   /* 0x09790C move.l a0, -(a7) */
            push_long(m, r, 0x00097914u);           /* 0x09790E jsr $2e0e.l */
            if (Pb_002E0E(m, r) != 0)
                return -1;
            r->a[7] += 8u;                          /* 0x097914 lea.l $8(a7), a7 */
        }
        a4 += 0x0Eu;                                /* 0x097918 lea.l $e(a4), a4 */
        d7 = (uint16_t)(d7 - 1u);                   /* 0x09791C dbra d7, $978e0 */
        if (d7 == 0xFFFFu)
            break;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x097920 movem.l (a7)+, d0/d7/a0/a4 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[4] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                              /* 0x097924 rts */
    return 0;
}
