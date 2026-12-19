/* ROM 0x010490: initialize/reset an object at A2 — clear fields, set flags, call sub-init routines */
#include "kk_auto.h"

int Kk_010490(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x010490: bset.b #$2, $3(a2) — set bit 2 of byte at a2+3 */
    {
        uint8_t b = rd8(m, a2 + 3);
        wr8(m, a2 + 3, b | 0x04);
    }

    /* 0x010496: bclr.b #$1, $3(a2) — clear bit 1 of byte at a2+3 */
    {
        uint8_t b = rd8(m, a2 + 3);
        wr8(m, a2 + 3, b & ~0x02);
    }

    /* 0x01049C: clr.l $34(a2) */
    wr32(m, a2 + 0x34, 0);
    /* 0x0104A0: clr.l $38(a2) */
    wr32(m, a2 + 0x38, 0);
    /* 0x0104A4: clr.l $3c(a2) */
    wr32(m, a2 + 0x3C, 0);
    /* 0x0104A8: clr.l $40(a2) */
    wr32(m, a2 + 0x40, 0);

    /* 0x0104AC: clr.w $96(a2) */
    wr16(m, a2 + 0x96, 0);
    /* 0x0104B0: clr.w $98(a2) */
    wr16(m, a2 + 0x98, 0);
    /* 0x0104B4: clr.w $9c(a2) */
    wr16(m, a2 + 0x9C, 0);
    /* 0x0104B8: clr.w $a0(a2) */
    wr16(m, a2 + 0xA0, 0);
    /* 0x0104BC: clr.w $a2(a2) */
    wr16(m, a2 + 0xA2, 0);
    /* 0x0104C0: clr.w $a4(a2) */
    wr16(m, a2 + 0xA4, 0);

    /* 0x0104C4: move.w #$47, $5a(a2) */
    wr16(m, a2 + 0x5A, 0x0047);

    /* 0x0104CA: jsr $66d0.w */
    push_long(m, r, 0x0104CE);
    Kk_0066D0(m, r);

    /* 0x0104CE: clr.w $62(a2) */
    wr16(m, a2 + 0x62, 0);

    /* 0x0104D2: move.w #$a, $10(a2) */
    wr16(m, a2 + 0x10, 0x000A);

    /* 0x0104D8: jsr $76f0.w */
    push_long(m, r, 0x0104DC);
    Kk_0076F0(m, r);

    /* Loop starting at 0x0104DC */
    for (;;) {
        /* 0x0104DC: tst.w $5e(a2) */
        uint16_t v = rd16(m, a2 + 0x5E);

        /* 0x0104E0: beq.b $104ee — branch if v == 0 */
        if (v == 0) {
            /* 0x0104EE: ori.b #$f, $67(a2) */
            {
                uint8_t b = rd8(m, a2 + 0x67);
                wr8(m, a2 + 0x67, b | 0x0F);
            }

            /* 0x0104F4: jsr $66de.w */
            push_long(m, r, 0x0104F8);
            Kk_0066DE(m, r);

            /* 0x0104F8: bra.b $104dc — loop back */
            continue;
        }

        /* 0x0104E2: bclr.b #$7, $0(a2) — clear bit 7 of byte at a2+0 */
        {
            uint8_t b = rd8(m, a2);
            wr8(m, a2, b & ~0x80);
        }

        /* 0x0104E8: clr.w $5e(a2) */
        wr16(m, a2 + 0x5E, 0);

        /* 0x0104EC: rts */
        r->a[7] = r->a[7] + 4;
        return 0;
    }
}
