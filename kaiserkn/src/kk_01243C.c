/* ROM 0x01243C: initialize/reset an object at A2, call sub-routines, and check state flags */
#include "kk_auto.h"

int Kk_01243C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x01243C: bset.b #$2, $3(a2) */
    {
        uint32_t addr = a2 + 3u;
        uint8_t val = rd8(m, addr);
        val |= (1u << 2);
        wr8(m, addr, val);
    }

    /* 0x012442: bclr.b #$1, $3(a2) */
    {
        uint32_t addr = a2 + 3u;
        uint8_t val = rd8(m, addr);
        val &= ~(1u << 1);
        wr8(m, addr, val);
    }

    /* 0x012448: clr.l $34(a2) */
    wr32(m, a2 + 0x34u, 0u);
    /* 0x01244C: clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x012450: clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x012454: clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x012458: clr.w $96(a2) */
    wr16(m, a2 + 0x96u, 0u);
    /* 0x01245C: clr.w $98(a2) */
    wr16(m, a2 + 0x98u, 0u);
    /* 0x012460: clr.w $9c(a2) */
    wr16(m, a2 + 0x9Cu, 0u);
    /* 0x012464: clr.w $a0(a2) */
    wr16(m, a2 + 0xA0u, 0u);
    /* 0x012468: clr.w $a2(a2) */
    wr16(m, a2 + 0xA2u, 0u);
    /* 0x01246C: clr.w $a4(a2) */
    wr16(m, a2 + 0xA4u, 0u);
    /* 0x012470: move.w #$47, $5a(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);

    /* 0x012476: jsr $66d0.w */
    push_long(m, r, 0x01247Au);
    Kk_0066D0(m, r);

    /* 0x01247A: clr.w $62(a2) */
    wr16(m, a2 + 0x62u, 0u);
    /* 0x01247E: move.w #$a, $10(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);

    /* 0x012484: jsr $76f0.w */
    push_long(m, r, 0x012488u);
    Kk_0076F0(m, r);

    /* 0x012488: bclr.b #$7, $0(a2) */
    {
        uint32_t addr = a2 + 0u;
        uint8_t val = rd8(m, addr);
        val &= ~(1u << 7);
        wr8(m, addr, val);
    }

    /* 0x01248E: jsr $6a32.w */
    push_long(m, r, 0x012492u);
    Kk_006A32(m, r);

    /* 0x012492: bset.b #$7, $0(a2) */
    {
        uint32_t addr = a2 + 0u;
        uint8_t val = rd8(m, addr);
        val |= (1u << 7);
        wr8(m, addr, val);
    }

    /* 0x012498: btst.b #$5, $1(a2) */
    {
        uint32_t addr = a2 + 1u;
        uint8_t val = rd8(m, addr);
        if ((val & (1u << 5)) != 0u) {
            /* bit 5 is set: branch NOT taken, fall through to 0x0124A0 */
            /* 0x0124A0: bclr.b #$5, $1(a2) */
            val &= ~(1u << 5);
            wr8(m, addr, val);
            /* 0x0124A6: bclr.b #$2, $3(a2) */
            {
                uint32_t addr3 = a2 + 3u;
                uint8_t v3 = rd8(m, addr3);
                v3 &= ~(1u << 2);
                wr8(m, addr3, v3);
            }
            /* 0x0124AC: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x0124AE: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
    }

    /* 0x0124B0: tst.w $5e(a2) */
    {
        uint16_t v5e = rd16(m, a2 + 0x5Eu);
        if (v5e != 0u) {
            /* 0x0124B6: bclr.b #$7, $0(a2) */
            {
                uint32_t addr0 = a2 + 0u;
                uint8_t v0 = rd8(m, addr0);
                v0 &= ~(1u << 7);
                wr8(m, addr0, v0);
            }
            /* 0x0124BC: clr.w $5e(a2) */
            wr16(m, a2 + 0x5Eu, 0u);
            /* 0x0124C0: moveq #$ff, d0 */
            r->d[0] = 0xFFFFFFFFu;
            /* 0x0124C2: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
    }

    /* 0x0124C4: ori.b #$f, $67(a2) */
    {
        uint32_t addr = a2 + 0x67u;
        uint8_t val = rd8(m, addr);
        val |= 0x0Fu;
        wr8(m, addr, val);
    }

    /* 0x0124CA: jsr $66de.w */
    push_long(m, r, 0x0124CEu);
    Kk_0066DE(m, r);

    /* 0x0124CE: bra.b $12488 — loop back */
    goto loop_back;

loop_back:
    /* 0x012488: bclr.b #$7, $0(a2) */
    {
        uint32_t addr = a2 + 0u;
        uint8_t val = rd8(m, addr);
        val &= ~(1u << 7);
        wr8(m, addr, val);
    }

    /* 0x01248E: jsr $6a32.w */
    push_long(m, r, 0x012492u);
    Kk_006A32(m, r);

    /* 0x012492: bset.b #$7, $0(a2) */
    {
        uint32_t addr = a2 + 0u;
        uint8_t val = rd8(m, addr);
        val |= (1u << 7);
        wr8(m, addr, val);
    }

    /* 0x012498: btst.b #$5, $1(a2) */
    {
        uint32_t addr = a2 + 1u;
        uint8_t val = rd8(m, addr);
        if ((val & (1u << 5)) != 0u) {
            /* 0x0124A0: bclr.b #$5, $1(a2) */
            val &= ~(1u << 5);
            wr8(m, addr, val);
            /* 0x0124A6: bclr.b #$2, $3(a2) */
            {
                uint32_t addr3 = a2 + 3u;
                uint8_t v3 = rd8(m, addr3);
                v3 &= ~(1u << 2);
                wr8(m, addr3, v3);
            }
            /* 0x0124AC: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x0124AE: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
    }

    /* 0x0124B0: tst.w $5e(a2) */
    {
        uint16_t v5e = rd16(m, a2 + 0x5Eu);
        if (v5e != 0u) {
            /* 0x0124B6: bclr.b #$7, $0(a2) */
            {
                uint32_t addr0 = a2 + 0u;
                uint8_t v0 = rd8(m, addr0);
                v0 &= ~(1u << 7);
                wr8(m, addr0, v0);
            }
            /* 0x0124BC: clr.w $5e(a2) */
            wr16(m, a2 + 0x5Eu, 0u);
            /* 0x0124C0: moveq #$ff, d0 */
            r->d[0] = 0xFFFFFFFFu;
            /* 0x0124C2: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
    }

    /* 0x0124C4: ori.b #$f, $67(a2) */
    {
        uint32_t addr = a2 + 0x67u;
        uint8_t val = rd8(m, addr);
        val |= 0x0Fu;
        wr8(m, addr, val);
    }

    /* 0x0124CA: jsr $66de.w */
    push_long(m, r, 0x0124CEu);
    Kk_0066DE(m, r);

    /* 0x0124CE: bra.b $12488 — loop back */
    goto loop_back;
}
