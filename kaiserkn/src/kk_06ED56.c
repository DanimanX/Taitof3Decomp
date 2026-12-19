/* ROM 0x06ED56: adjust a text cursor position in a display buffer, handling
 * line-wrap by inserting/removing spaces and 'A' markers at column boundaries. */
#include "kk_auto.h"

int Kk_06ED56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0, d1;
    int8_t byte_val;

    /* 0x06ED56: movea.l a1, a2 */
    r->a[2] = a1;

    /* 0x06ED58: move.b $2(a0), d0 */
    d0 = rd8(m, a0 + 2u);

    /* 0x06ED5C: andi.b #$ff, d0  (no-op, keeps low byte) */
    d0 = d0 & 0xFFu;

    /* 0x06ED60: subq.w #$3, d0 */
    d0 = (d0 - 3u) & 0xFFFFFFFFu;

    /* 0x06ED62: neg.w d0 */
    d0 = (uint32_t)(-(int16_t)(uint16_t)d0) & 0xFFFFFFFFu;

    /* 0x06ED64: adda.w d0, a1 */
    a1 = a1 + (uint32_t)(int16_t)(uint16_t)d0;

    /* 0x06ED66: move.b #$0, d0 */
    d0 = 0u;

    /* 0x06ED6A: cmpi.b #$2f, (a1) */
    byte_val = (int8_t)rd8(m, a1);
    if (byte_val == (int8_t)0x2F) {
        /* 0x06ED6E: beq.b $6EDE4 -> rts */
        goto rts;
    }

    /* 0x06ED70: move.b #$ff, d0 */
    d0 = 0xFFu;

    /* 0x06ED74: cmpi.b #$23, (a1) */
    byte_val = (int8_t)rd8(m, a1);
    if (byte_val == (int8_t)0x23) {
        goto case_23;
    }
    /* 0x06ED7A: bra.b $6EDAA */
    goto case_other;

case_23:
    /* 0x06ED7C: move.b #$3, d1 */
    d1 = 3u;

    /* 0x06ED80: addq.b #$1, $2(a0) */
    wr8(m, a0 + 2u, (uint8_t)((rd8(m, a0 + 2u) + 1u) & 0xFFu));

    /* 0x06ED84: cmpi.b #$3, $2(a0) */
    if ((int8_t)rd8(m, a0 + 2u) > (int8_t)3) {
        /* 0x06ED8A: bgt.b $6EDE0 */
        goto store_d1;
    }

    /* 0x06ED8C: move.b #$20, (a1) */
    wr8(m, a1, 0x20u);

    /* 0x06ED90: move.b $2(a0), $3(a0) */
    wr8(m, a0 + 3u, rd8(m, a0 + 2u));

    /* 0x06ED96: subq.w #$1, a1 */
    a1 = a1 - 1u;

    /* 0x06ED98: cmpi.b #$20, (a1) */
    if (rd8(m, a1) != 0x20u) {
        /* 0x06ED9C: bne.b $6EDE4 -> rts */
        goto rts;
    }

    /* 0x06ED9E: move.b #$41, (a1) */
    wr8(m, a1, 0x41u);

    /* 0x06EDA2: move.b #$0, $4(a1) */
    wr8(m, a1 + 4u, 0u);

    /* 0x06EDA8: bra.b $6EDE4 -> rts */
    goto rts;

case_other:
    /* 0x06EDAA: move.b #$0, d1 */
    d1 = 0u;

    /* 0x06EDAE: subq.b #$1, $2(a0) */
    wr8(m, a0 + 2u, (uint8_t)((rd8(m, a0 + 2u) - 1u) & 0xFFu));

    /* 0x06EDB2: bmi.b $6EDE0 */
    if ((int8_t)rd8(m, a0 + 2u) < 0) {
        goto store_d1;
    }

    /* 0x06EDB4: move.b $2(a0), $3(a0) */
    wr8(m, a0 + 3u, rd8(m, a0 + 2u));

    /* 0x06EDBA: addq.w #$1, a1 */
    a1 = a1 + 1u;

    /* 0x06EDBC: tst.b $2(a0) */
    if (rd8(m, a0 + 2u) != 0u) {
        /* 0x06EDC0: bne.b $6EDCE */
        goto check_space;
    }

    /* 0x06EDC2: move.b #$2f, (a1) */
    wr8(m, a1, 0x2Fu);

    /* 0x06EDC6: move.b #$1, $4(a1) */
    wr8(m, a1 + 4u, 1u);

    /* 0x06EDCC: bra.b $6EDE4 -> rts */
    goto rts;

check_space:
    /* 0x06EDCE: cmpi.b #$20, (a1) */
    if (rd8(m, a1) != 0x20u) {
        /* 0x06EDD2: bne.b $6EDE4 -> rts */
        goto rts;
    }

    /* 0x06EDD4: move.b #$41, (a1) */
    wr8(m, a1, 0x41u);

    /* 0x06EDD8: move.b #$0, $4(a1) */
    wr8(m, a1 + 4u, 0u);

    /* 0x06EDDE: bra.b $6EDE4 -> rts */
    goto rts;

store_d1:
    /* 0x06EDE0: move.b d1, $2(a0) */
    wr8(m, a0 + 2u, (uint8_t)d1);

rts:
    /* 0x06EDE4: rts */
    r->a[1] = a1;
    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
