/* ROM 0x01544E: initialize/reset an object at A2 — set flags, clear fields, call sub-init routines, check state */
#include "kk_auto.h"

int Kk_01544E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x01544E: bset.b #$2, $3(a2) — set bit 2 of byte at a2+3 */
    {
        uint8_t b = rd8(m, a2 + 3);
        wr8(m, a2 + 3, b | 0x04);
    }

    /* 0x015454: bclr.b #$1, $3(a2) — clear bit 1 of byte at a2+3 */
    {
        uint8_t b = rd8(m, a2 + 3);
        wr8(m, a2 + 3, b & ~0x02);
    }

    /* 0x01545A: clr.l $34(a2) */
    wr32(m, a2 + 0x34, 0);
    /* 0x01545E: clr.l $38(a2) */
    wr32(m, a2 + 0x38, 0);
    /* 0x015462: clr.l $3c(a2) */
    wr32(m, a2 + 0x3C, 0);
    /* 0x015466: clr.l $40(a2) */
    wr32(m, a2 + 0x40, 0);

    /* 0x01546A: clr.w $96(a2) */
    wr16(m, a2 + 0x96, 0);
    /* 0x01546E: clr.w $98(a2) */
    wr16(m, a2 + 0x98, 0);
    /* 0x015472: clr.w $9c(a2) */
    wr16(m, a2 + 0x9C, 0);
    /* 0x015476: clr.w $a0(a2) */
    wr16(m, a2 + 0xA0, 0);
    /* 0x01547A: clr.w $a2(a2) */
    wr16(m, a2 + 0xA2, 0);
    /* 0x01547E: clr.w $a4(a2) */
    wr16(m, a2 + 0xA4, 0);

    /* 0x015482: move.w #$47, $5a(a2) */
    wr16(m, a2 + 0x5A, 0x0047);

    /* 0x015488: jsr $66d0.w */
    push_long(m, r, 0x01548Cu);
    Kk_0066D0(m, r);

    /* 0x01548C: clr.w $62(a2) */
    wr16(m, a2 + 0x62, 0);

    /* 0x015490: move.w #$a, $10(a2) */
    wr16(m, a2 + 0x10, 0x000A);

    /* 0x015496: jsr $76f0.w */
    push_long(m, r, 0x01549Au);
    Kk_0076F0(m, r);

    /* 0x01549A: bclr.b #$7, $0(a2) — clear bit 7 of byte at a2+0 */
    {
        uint8_t b = rd8(m, a2);
        wr8(m, a2, b & ~0x80);
    }

    /* 0x0154A0: jsr $6a32.w */
    push_long(m, r, 0x0154A4u);
    Kk_006A32(m, r);

    /* 0x0154A4: bset.b #$7, $0(a2) — set bit 7 of byte at a2+0 */
    {
        uint8_t b = rd8(m, a2);
        wr8(m, a2, b | 0x80);
    }

    /* 0x0154AA: btst.b #$5, $1(a2) — test bit 5 of byte at a2+1 */
    {
        uint8_t b = rd8(m, a2 + 1);
        if ((b & 0x20) != 0) {
            /* bit 5 is set: branch NOT taken, fall through to 0x0154B2 */
            /* 0x0154B2: bclr.b #$5, $1(a2) */
            wr8(m, a2 + 1, b & ~0x20);
            /* 0x0154B8: bclr.b #$2, $3(a2) */
            {
                uint8_t b3 = rd8(m, a2 + 3);
                wr8(m, a2 + 3, b3 & ~0x04);
            }
            /* 0x0154BE: moveq #$0, d0 */
            r->d[0] = 0;
            /* 0x0154C0: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
        /* bit 5 is clear: beq taken to 0x0154C2 */
    }

    /* 0x0154C2: tst.w $5e(a2) */
    {
        uint16_t v = rd16(m, a2 + 0x5E);
        if (v != 0) {
            /* 0x0154C8: bclr.b #$7, $0(a2) */
            {
                uint8_t b = rd8(m, a2);
                wr8(m, a2, b & ~0x80);
            }
            /* 0x0154CE: clr.w $5e(a2) */
            wr16(m, a2 + 0x5E, 0);
            /* 0x0154D2: moveq #$ff, d0 */
            r->d[0] = (uint32_t)(int32_t)(int8_t)0xFF;
            /* 0x0154D4: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
        /* 0x0154C6: beq taken to 0x0154D6 */
    }

    /* 0x0154D6: ori.b #$f, $67(a2) — OR 0x0F into byte at a2+0x67 */
    {
        uint8_t b = rd8(m, a2 + 0x67);
        wr8(m, a2 + 0x67, b | 0x0F);
    }

    /* 0x0154DC: jsr $66de.w */
    push_long(m, r, 0x0154E0u);
    Kk_0066DE(m, r);

    /* 0x0154E0: bra.b $1549a — jump back to 0x01549A */
    {
        /* Re-execute from 0x01549A: bclr.b #$7, $0(a2) */
        uint8_t b = rd8(m, a2);
        wr8(m, a2, b & ~0x80);

        /* 0x0154A0: jsr $6a32.w */
        push_long(m, r, 0x0154A4u);
        Kk_006A32(m, r);

        /* 0x0154A4: bset.b #$7, $0(a2) */
        {
            uint8_t b2 = rd8(m, a2);
            wr8(m, a2, b2 | 0x80);
        }

        /* 0x0154AA: btst.b #$5, $1(a2) */
        {
            uint8_t b3 = rd8(m, a2 + 1);
            if ((b3 & 0x20) != 0) {
                /* 0x0154B2: bclr.b #$5, $1(a2) */
                wr8(m, a2 + 1, b3 & ~0x20);
                /* 0x0154B8: bclr.b #$2, $3(a2) */
                {
                    uint8_t b4 = rd8(m, a2 + 3);
                    wr8(m, a2 + 3, b4 & ~0x04);
                }
                /* 0x0154BE: moveq #$0, d0 */
                r->d[0] = 0;
                /* 0x0154C0: rts */
                r->a[7] = r->a[7] + 4u;
                return 0;
            }
        }

        /* 0x0154C2: tst.w $5e(a2) */
        {
            uint16_t v = rd16(m, a2 + 0x5E);
            if (v != 0) {
                /* 0x0154C8: bclr.b #$7, $0(a2) */
                {
                    uint8_t b5 = rd8(m, a2);
                    wr8(m, a2, b5 & ~0x80);
                }
                /* 0x0154CE: clr.w $5e(a2) */
                wr16(m, a2 + 0x5E, 0);
                /* 0x0154D2: moveq #$ff, d0 */
                r->d[0] = (uint32_t)(int32_t)(int8_t)0xFF;
                /* 0x0154D4: rts */
                r->a[7] = r->a[7] + 4u;
                return 0;
            }
        }

        /* 0x0154D6: ori.b #$f, $67(a2) */
        {
            uint8_t b6 = rd8(m, a2 + 0x67);
            wr8(m, a2 + 0x67, b6 | 0x0F);
        }

        /* 0x0154DC: jsr $66de.w */
        push_long(m, r, 0x0154E0u);
        Kk_0066DE(m, r);

        /* 0x0154E0: bra.b $1549a — infinite loop guard; in practice this
         * path is unreachable because the second pass through btst/tst
         * will exit. But to be faithful, loop back. */
        /* Actually, the second time through, if bit5 is still clear and
         * $5e is still 0, we'd loop forever. The ROM relies on the jsr
         * calls to change state. We replicate the loop. */
        goto retry;
    }

retry:
    /* This label is reached via the bra at 0x0154E0 back to 0x01549A.
     * We need to handle this iteratively to avoid infinite recursion. */
    /* Re-do from 0x01549A */
    {
        uint8_t b = rd8(m, a2);
        wr8(m, a2, b & ~0x80);

        push_long(m, r, 0x0154A4u);
        Kk_006A32(m, r);

        {
            uint8_t b2 = rd8(m, a2);
            wr8(m, a2, b2 | 0x80);
        }

        {
            uint8_t b3 = rd8(m, a2 + 1);
            if ((b3 & 0x20) != 0) {
                wr8(m, a2 + 1, b3 & ~0x20);
                {
                    uint8_t b4 = rd8(m, a2 + 3);
                    wr8(m, a2 + 3, b4 & ~0x04);
                }
                r->d[0] = 0;
                r->a[7] = r->a[7] + 4u;
                return 0;
            }
        }

        {
            uint16_t v = rd16(m, a2 + 0x5E);
            if (v != 0) {
                {
                    uint8_t b5 = rd8(m, a2);
                    wr8(m, a2, b5 & ~0x80);
                }
                wr16(m, a2 + 0x5E, 0);
                r->d[0] = (uint32_t)(int32_t)(int8_t)0xFF;
                r->a[7] = r->a[7] + 4u;
                return 0;
            }
        }

        {
            uint8_t b6 = rd8(m, a2 + 0x67);
            wr8(m, a2 + 0x67, b6 | 0x0F);
        }

        push_long(m, r, 0x0154E0u);
        Kk_0066DE(m, r);

        /* If we get here again, loop */
        goto retry;
    }
}
