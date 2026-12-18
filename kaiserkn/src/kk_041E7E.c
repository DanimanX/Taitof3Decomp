/* ROM 0x041E7E: queue D7+1 rotated/scaled sprite entries from table A4 relative to object A6 into the sprite list. */
#include "kk_auto.h"

static uint32_t asr32(uint32_t v, unsigned shift)
{
    return ((int32_t)v < 0) ? ~((~v) >> shift) : (v >> shift);
}

int Kk_041E7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int32_t prod;
    uint16_t d6w;

    d6w = (uint16_t)(r->d[7] & 0xFFFFu);                           /* 0x041E7E move.w d7,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->a[3] = r->a[4];                                             /* 0x041E80 lea.l (a4),a3 */

    r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x20u));              /* 0x041E82 move.w -$20(a6),d0 */
    push_long(m, r, 0x00041E8Cu);                                  /* 0x041E86 jsr $2a1e0.l */
    if (Kk_02A1E0(m, r) < 0) {
        return -1;
    }
    prod = (int32_t)(int16_t)(r->d[0] & 0xFFFFu) * (int32_t)(int16_t)rd16(m, a6 - 0x1Cu); /* 0x041E8C muls.w -$1c(a6),d0 */
    r->d[0] = ((uint32_t)prod << 16) | ((uint32_t)prod >> 16);     /* 0x041E90 swap d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[0] & 0xFFFFu));    /* 0x041E92 move.w d0,d2 */

    r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x20u));              /* 0x041E94 move.w -$20(a6),d0 */
    push_long(m, r, 0x00041E9Eu);                                  /* 0x041E98 jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) {
        return -1;
    }
    prod = (int32_t)(int16_t)(r->d[0] & 0xFFFFu) * (int32_t)(int16_t)rd16(m, a6 - 0x1Cu); /* 0x041E9E muls.w -$1c(a6),d0 */
    r->d[0] = asr32((uint32_t)prod, 3u);                           /* 0x041EA2 asr.l #$3,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x041EA4 swap d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[0] & 0xFFFFu));    /* 0x041EA6 move.w d0,d3 */

    for (;;) {
        uint32_t d2_val, d3_val;

        r->a[7] -= 8u;                                             /* 0x041EA8 movem.l d2-d3,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[3]);

        d2_val = (uint32_t)((int32_t)(int16_t)(r->d[2] & 0xFFFFu) * (int32_t)(int16_t)rd16(m, r->a[3])); /* 0x041EAC muls.w (a3),d2 */
        d2_val = asr32(d2_val, 6u);                                /* 0x041EAE asr.l #$6,d2 */
        r->d[2] = set_word(d2_val, (uint16_t)((d2_val & 0xFFFFu) + rd16(m, a6 - 0x10u))); /* 0x041EB0 add.w -$10(a6),d2 */

        d3_val = (uint32_t)((int32_t)(int16_t)(r->d[3] & 0xFFFFu) * (int32_t)(int16_t)rd16(m, r->a[3])); /* 0x041EB4 muls.w (a3)+,d3 */
        r->a[3] += 2u;
        d3_val = asr32(d3_val, 6u);                                /* 0x041EB6 asr.l #$6,d3 */
        r->d[3] = set_word(d3_val, (uint16_t)((d3_val & 0xFFFFu) + rd16(m, a6 - 0x18u))); /* 0x041EB8 add.w -$18(a6),d3 */

        r->d[4] = rd32(m, a6 - 0x14u);                             /* 0x041EBC move.l -$14(a6),d4 */
        r->d[5] = set_word(r->d[5], rd16(m, a6 - 0x0Eu));          /* 0x041EC0 move.w -$e(a6),d5 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));             /* 0x041EC4 move.w (a3)+,d0 */
        r->a[3] += 2u;

        push_long(m, r, 0x00041ECCu);                              /* 0x041EC6 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }

        r->d[2] = rd32(m, r->a[7] + 0u);                           /* 0x041ECC movem.l (a7)+,d2-d3 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d6w = (uint16_t)(d6w - 1u);                                /* 0x041ED0 dbra d6,$41ea8 */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x041ED4 rts */
    return 0;
}
