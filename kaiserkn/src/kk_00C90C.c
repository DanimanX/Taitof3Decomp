/* ROM 0x00C90C: copy enemy/frame data from ROM table at 0x8B058 into A2 struct, then conditionally adjust a field */
#include "kk_auto.h"

int Kk_00C90C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t a0;
    uint32_t a1;
    uint16_t v16;

    /* 0x00C90C: moveq #$0, d0 */
    d0 = 0;
    /* 0x00C90E: move.b $e8(a2), d0 */
    d0 = rd8(m, a2 + 0x00E8u);
    /* 0x00C912: muls.w #$2a, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)(d0 * 0x2Au);
    /* 0x00C916: lea.l $8b058.l, a0 */
    a0 = 0x0008B058u;
    /* 0x00C91C: adda.w d0, a0 */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)d0;

    /* 0x00C91E: move.b (a0), $1d(a2) */
    wr8(m, a2 + 0x001Du, rd8(m, a0));
    /* 0x00C922: move.b (a0), $bd(a2) */
    wr8(m, a2 + 0x00BDu, rd8(m, a0));
    /* 0x00C926: move.b $1(a0), $21(a2) */
    wr8(m, a2 + 0x0021u, rd8(m, a0 + 1u));
    /* 0x00C92C: move.b $2(a0), $23(a2) */
    wr8(m, a2 + 0x0023u, rd8(m, a0 + 2u));
    /* 0x00C932: move.b $3(a0), $57(a2) */
    wr8(m, a2 + 0x0057u, rd8(m, a0 + 3u));
    /* 0x00C938: move.l $6(a0), $44(a2) */
    wr32(m, a2 + 0x0044u, rd32(m, a0 + 6u));
    /* 0x00C93E: move.l $a(a0), $48(a2) */
    wr32(m, a2 + 0x0048u, rd32(m, a0 + 10u));
    /* 0x00C944: move.l $e(a0), $4c(a2) */
    wr32(m, a2 + 0x004Cu, rd32(m, a0 + 14u));
    /* 0x00C94A: move.l $12(a0), $50(a2) */
    wr32(m, a2 + 0x0050u, rd32(m, a0 + 18u));
    /* 0x00C950: move.w $16(a0), $94(a2) */
    wr16(m, a2 + 0x0094u, rd16(m, a0 + 22u));
    /* 0x00C956: move.w $18(a0), $8e(a2) */
    wr16(m, a2 + 0x008Eu, rd16(m, a0 + 24u));
    /* 0x00C95C: move.w $1a(a0), $92(a2) */
    wr16(m, a2 + 0x0092u, rd16(m, a0 + 26u));
    /* 0x00C962: move.l $1c(a0), $24(a2) */
    wr32(m, a2 + 0x0024u, rd32(m, a0 + 28u));
    /* 0x00C968: move.l $20(a0), $28(a2) */
    wr32(m, a2 + 0x0028u, rd32(m, a0 + 32u));
    /* 0x00C96E: move.w $24(a0), $16(a2) */
    wr16(m, a2 + 0x0016u, rd16(m, a0 + 36u));
    /* 0x00C974: move.l $26(a0), $78(a2) */
    wr32(m, a2 + 0x0078u, rd32(m, a0 + 38u));
    /* 0x00C97A: movea.l $26(a0), a1 */
    a1 = rd32(m, a0 + 38u);
    /* 0x00C97E: move.l a1, $78(a2) */
    wr32(m, a2 + 0x0078u, a1);

    /* 0x00C982: cmpi.w #$2, $13bc(a5) */
    v16 = rd16(m, a5 + 0x13BCu);
    if ((int16_t)v16 >= 2) {
        /* 0x00C98A: tst.b $e9(a2) */
        if (rd8(m, a2 + 0x00E9u) != 0) {
            /* 0x00C990: move.w $8e(a2), d0 */
            d0 = rd16(m, a2 + 0x008Eu);
            /* 0x00C994: asr.w #$4, d0 */
            d0 = (uint32_t)(int32_t)((int16_t)d0 >> 4);
            /* 0x00C996: cmpi.w #$3, $13bc(a5) */
            if (rd16(m, a5 + 0x13BCu) == 3) {
                /* 0x00C9A0: sub.w d0, $8e(a2) */
                v16 = rd16(m, a2 + 0x008Eu);
                wr16(m, a2 + 0x008Eu, (uint16_t)(v16 - (uint16_t)d0));
            } else {
                /* 0x00C99E: asr.w #$1, d0 */
                d0 = (uint32_t)(int32_t)((int16_t)d0 >> 1);
                /* 0x00C9A0: sub.w d0, $8e(a2) */
                v16 = rd16(m, a2 + 0x008Eu);
                wr16(m, a2 + 0x008Eu, (uint16_t)(v16 - (uint16_t)d0));
            }
        }
    }

    /* 0x00C9A4: rts */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
