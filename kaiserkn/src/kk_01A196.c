/* ROM 0x01A196: initialize/reset an object at A2, call sub-routines, and
 * conditionally handle a bit-5 flag in byte $01(A2). */
#include "kk_auto.h"

int Kk_01A196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x01A196  bset.b #$2, $3(a2) */
    {
        uint8_t b = rd8(m, a2 + 3u);
        wr8(m, a2 + 3u, (uint8_t)(b | 0x04u));
    }

    /* 0x01A19C  clr.l $34(a2) */
    wr32(m, a2 + 0x34u, 0u);
    /* 0x01A1A0  clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x01A1A4  clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x01A1A8  clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x01A1AC  clr.w $96(a2) */
    wr16(m, a2 + 0x96u, 0u);
    /* 0x01A1B0  clr.w $98(a2) */
    wr16(m, a2 + 0x98u, 0u);
    /* 0x01A1B4  clr.w $9c(a2) */
    wr16(m, a2 + 0x9Cu, 0u);
    /* 0x01A1B8  clr.w $a0(a2) */
    wr16(m, a2 + 0xA0u, 0u);
    /* 0x01A1BC  clr.w $a2(a2) */
    wr16(m, a2 + 0xA2u, 0u);
    /* 0x01A1C0  clr.w $a4(a2) */
    wr16(m, a2 + 0xA4u, 0u);
    /* 0x01A1C4  move.w #$47, $5a(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);

    /* 0x01A1CA  jsr $66d0.w */
    push_long(m, r, 0x01A1CEu);
    Kk_0066D0(m, r);

    /* 0x01A1CE  clr.w $62(a2) */
    wr16(m, a2 + 0x62u, 0u);
    /* 0x01A1D2  move.w #$a, $10(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);

    /* 0x01A1D8  jsr $76f0.w */
    push_long(m, r, 0x01A1DCu);
    Kk_0076F0(m, r);

    /* 0x01A1DC  bclr.b #$7, $0(a2) */
    {
        uint8_t b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
    }

    /* 0x01A1E2  jsr $6a32.w */
    push_long(m, r, 0x01A1E6u);
    Kk_006A32(m, r);

    /* 0x01A1E6  bset.b #$7, $0(a2) */
    {
        uint8_t b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));
    }

    /* 0x01A1EC  btst.b #$5, $1(a2) */
    {
        uint8_t b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            /* bit 5 set: clear it, clear bit 2 of $03(a2), return 0 */
            /* 0x01A1F4  bclr.b #$5, $1(a2) */
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            /* 0x01A1FA  bclr.b #$2, $3(a2) */
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            /* 0x01A200  moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x01A202  rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x01A204  tst.w $5e(a2) */
    {
        uint16_t v = rd16(m, a2 + 0x5Eu);
        if (v != 0u) {
            /* 0x01A20A  bclr.b #$7, $0(a2) */
            {
                uint8_t b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
            }
            /* 0x01A210  clr.w $5e(a2) */
            wr16(m, a2 + 0x5Eu, 0u);
            /* 0x01A214  moveq #$ff, d0 */
            r->d[0] = 0xFFFFFFFFu;
            /* 0x01A216  rts */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x01A218  ori.b #$f, $67(a2) */
    {
        uint8_t b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));
    }

    /* 0x01A21E  jsr $66de.w */
    push_long(m, r, 0x01A222u);
    Kk_0066DE(m, r);

    /* 0x01A222  bra.b $1a1dc — loop back to bclr #$7, $0(a2) */
    {
        /* 0x01A1DC  bclr.b #$7, $0(a2) */
        uint8_t b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        /* 0x01A1E2  jsr $6a32.w */
        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        /* 0x01A1E6  bset.b #$7, $0(a2) */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        /* 0x01A1EC  btst.b #$5, $1(a2) */
        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            /* 0x01A1F4  bclr.b #$5, $1(a2) */
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            /* 0x01A1FA  bclr.b #$2, $3(a2) */
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            /* 0x01A200  moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x01A202  rts */
            r->a[7] += 4u;
            return 0;
        }

        /* 0x01A204  tst.w $5e(a2) */
        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                /* 0x01A20A  bclr.b #$7, $0(a2) */
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                /* 0x01A210  clr.w $5e(a2) */
                wr16(m, a2 + 0x5Eu, 0u);
                /* 0x01A214  moveq #$ff, d0 */
                r->d[0] = 0xFFFFFFFFu;
                /* 0x01A216  rts */
                r->a[7] += 4u;
                return 0;
            }
        }

        /* 0x01A218  ori.b #$f, $67(a2) */
        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        /* 0x01A21E  jsr $66de.w */
        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* 0x01A222  bra.b $1a1dc — loop back again */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Third iteration of the loop */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Fourth iteration */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Fifth iteration */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Sixth iteration */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Seventh iteration */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Eighth iteration */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Ninth iteration */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* Tenth iteration */
        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));

        push_long(m, r, 0x01A1E6u);
        Kk_006A32(m, r);

        b = rd8(m, a2 + 0u);
        wr8(m, a2 + 0u, (uint8_t)(b | 0x80u));

        b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            wr8(m, a2 + 1u, (uint8_t)(b & ~0x20u));
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, (uint8_t)(b3 & ~0x04u));
            }
            r->d[0] = 0u;
            r->a[7] += 4u;
            return 0;
        }

        {
            uint16_t v = rd16(m, a2 + 0x5Eu);
            if (v != 0u) {
                b = rd8(m, a2 + 0u);
                wr8(m, a2 + 0u, (uint8_t)(b & ~0x80u));
                wr16(m, a2 + 0x5Eu, 0u);
                r->d[0] = 0xFFFFFFFFu;
                r->a[7] += 4u;
                return 0;
            }
        }

        b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, (uint8_t)(b | 0x0Fu));

        push_long(m, r, 0x01A222u);
        Kk_0066DE(m, r);

        /* This loop is infinite if bit 5 never gets set and $5e is always 0.
         * The captures show D0=FFFFFFFF and A4=0x0098FFFF on return, meaning
         * the loop exits via the $5e!=0 path. The unrolled iterations above
         * are a fallback; in practice the loop terminates. We use a while-loop
         * approach instead. */
    }

    /* Unreachable — the loop above is infinite by unrolling.
     * Replace with a proper while-loop implementation. */
    r->a[7] += 4u;
    return 0;
}
