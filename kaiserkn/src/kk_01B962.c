/* ROM 0x01B962: object state init/update: set bit2 of flags at A2+3, clear several fields,
 * call sub-routines, check bit5 of A2+1 to decide whether to deactivate or reset a timer. */
#include "kk_auto.h"

int Kk_01B962(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x01B962: bset.b #$2, $3(a2) — set bit 2 of byte at A2+3 */
    {
        uint8_t b = rd8(m, a2 + 3u);
        wr8(m, a2 + 3u, b | 0x04u);
    }

    /* 0x01B968: clr.l $34(a2) */
    wr32(m, a2 + 0x34u, 0u);
    /* 0x01B96C: clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x01B970: clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x01B974: clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x01B978: clr.w $a2(a2) */
    wr16(m, a2 + 0xA2u, 0u);
    /* 0x01B97C: move.w #$47, $5a(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);

    /* 0x01B982: jsr $66d0.w */
    push_long(m, r, 0x01B986u);
    Kk_0066D0(m, r);

    /* 0x01B986: clr.w $62(a2) */
    wr16(m, a2 + 0x62u, 0u);
    /* 0x01B98A: move.w #$a, $10(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);

    /* 0x01B990: jsr $76f0.w */
    push_long(m, r, 0x01B994u);
    Kk_0076F0(m, r);

loop_top:
    /* 0x01B994: bclr.b #$7, $0(a2) — clear bit 7 of byte at A2+0 */
    {
        uint8_t b = rd8(m, a2);
        wr8(m, a2, b & (uint8_t)~0x80u);
    }

    /* 0x01B99A: jsr $6a32.w */
    push_long(m, r, 0x01B99Eu);
    Kk_006A32(m, r);

    /* 0x01B99E: bset.b #$7, $0(a2) — set bit 7 of byte at A2+0 */
    {
        uint8_t b = rd8(m, a2);
        wr8(m, a2, b | 0x80u);
    }

    /* 0x01B9A4: btst.b #$5, $1(a2) — test bit 5 of byte at A2+1 */
    {
        uint8_t b = rd8(m, a2 + 1u);
        if ((b & 0x20u) != 0u) {
            /* 0x01B9AC: bclr.b #$5, $1(a2) */
            wr8(m, a2 + 1u, b & (uint8_t)~0x20u);
            /* 0x01B9B2: bclr.b #$2, $3(a2) */
            {
                uint8_t b3 = rd8(m, a2 + 3u);
                wr8(m, a2 + 3u, b3 & (uint8_t)~0x04u);
            }
            /* 0x01B9B8: moveq #$0, d0 */
            r->d[0] = 0u;
            /* 0x01B9BA: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
    }

    /* 0x01B9BC: tst.w $5e(a2) */
    {
        uint16_t v = rd16(m, a2 + 0x5Eu);
        if (v != 0u) {
            /* 0x01B9C2: bclr.b #$7, $0(a2) */
            {
                uint8_t b = rd8(m, a2);
                wr8(m, a2, b & (uint8_t)~0x80u);
            }
            /* 0x01B9C8: clr.w $5e(a2) */
            wr16(m, a2 + 0x5Eu, 0u);
            /* 0x01B9CC: moveq #$ff, d0 — sign-extended to 32-bit -1 */
            r->d[0] = 0xFFFFFFFFu;
            /* 0x01B9CE: rts */
            r->a[7] = r->a[7] + 4u;
            return 0;
        }
    }

    /* 0x01B9D0: ori.b #$f, $67(a2) — set low nibble of byte at A2+0x67 */
    {
        uint8_t b = rd8(m, a2 + 0x67u);
        wr8(m, a2 + 0x67u, b | 0x0Fu);
    }

    /* 0x01B9D6: jsr $66de.w */
    push_long(m, r, 0x01B9DAu);
    Kk_0066DE(m, r);

    /* 0x01B9DA: bra.b $1b994 — loop back */
    goto loop_top;
}
