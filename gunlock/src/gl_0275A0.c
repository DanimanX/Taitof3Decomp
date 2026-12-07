/* ROM 0x0275A0: update 8 lock-on laser beam/head slots at A4+0x10, emit hitboxes and sprites */
#include "gl_auto.h"

/* ROM 0x0B562A: sound trigger gate (returns early if sound disabled/gated) */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0) {        /* 0x0B562A..0x0B562E (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    if (rd8(m, a5 - 0x5D50u) != 0u &&
        rd8(m, a5 - 0x5CF7u) != 0u) {              /* 0x0B5630..0x0B563A (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }
    r->a[7] += 4u;                                 /* 0x0B563C rts */
    return 0;
}

/* ROM 0x027AF0: spawn particle/impact slot from lock-on laser hit */
static int sub_027AF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint32_t a1 = r->a[1];
    uint8_t flg;
    uint16_t d7w;
    uint16_t d2w = (uint16_t)r->d[2];
    uint32_t tbl;
    uint16_t sfx;
    uint32_t ret;

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, d7);
    wr32(m, r->a[7] + 4u, a1);

    flg = (uint8_t)(~rd8(m, a5 - 0x30C2u));
    wr8(m, a5 - 0x30C2u, flg);

    if (flg == 0u) {
        a1 = a5 - 0x30BCu;
        d7w = 0x000Fu;
        for (;;) {
            if ((int16_t)rd16(m, a1) < 0) {
                break;
            }
            a1 += 0x10u;
            d7w--;
            if (d7w == 0xFFFFu) {                  /* 0x027B0E (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7] + 0u);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 12u;
                return 0;
            }
        }
    } else {
        a1 = a5 - 0x2FBCu;
        d7w = 0x000Fu;
        for (;;) {
            a1 -= 0x10u;
            if ((int16_t)rd16(m, a1) < 0) {
                break;
            }
            d7w--;
            if (d7w == 0xFFFFu) {                  /* 0x027B28 (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7] + 0u);
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 12u;
                return 0;
            }
        }
    }

    wr16(m, a1, 0x000Au);
    a1 += 2u;
    if ((r->d[2] & 0x4000u) == 0u) {
        wr16(m, a1, 0u);
    } else {
        wr16(m, a1, 5u);
    }
    a1 += 2u;
    wr32(m, a1, r->d[0]);
    a1 += 4u;
    wr32(m, a1, r->d[1]);
    a1 += 4u;

    d7w = (uint16_t)(d2w & 7u);
    if ((int16_t)d2w >= 0) {
        tbl = 0x00027B84u;
        sfx = 0x002Fu;
        ret = 0x00027B5Eu;
    } else {
        tbl = 0x00027BA4u;
        sfx = 0x0018u;
        ret = 0x00027B7Cu;
    }
    wr32(m, a1, rd32(m, tbl + (uint32_t)d7w * 4u));
    push_word(m, r, sfx);
    push_long(m, r, ret);
    if (sub_0B562A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;

    r->d[7] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;
    return 0;
}

typedef struct {
    int8_t d4_shift;
    uint8_t n_pairs;
    uint16_t attrs[7];
    int8_t d5_step[7];
    int16_t dx;
    int16_t dy;
    int8_t d5_end_delta;
} spr_seq_t;

static void emit_spr_seq(const f3mem_t *m, f3regs_t *r, const spr_seq_t *s,
                         int32_t d2, int32_t d3, uint16_t d4w, uint16_t d5w)
{
    uint32_t a0 = r->a[0];
    int32_t d2_sh = (d2 - (int32_t)rd32(m, r->a[5] - 0x2968u)) >> 8;
    int32_t d3_sh = d3 >> 8;
    uint16_t x, y;
    unsigned k;

    d5w = (uint16_t)(d5w + (uint16_t)(d4w << s->d4_shift));
    for (k = 0u; k < s->n_pairs; k++) {
        a0 -= 8u;
        wr16(m, a0, s->attrs[k]);
        if (k + 1u < s->n_pairs) {
            a0 -= 8u;
            d5w = (uint16_t)(d5w + (int16_t)s->d5_step[k]);
            wr16(m, a0, d5w);
        }
    }

    x = (uint16_t)(((int16_t)d2_sh + s->dx) & 0x0FFFu);
    y = (uint16_t)(((int16_t)d3_sh + s->dy) & 0x0FFFu);
    a0 -= 2u;
    wr16(m, a0, x);
    a0 -= 2u;
    wr16(m, a0, y);
    a0 -= 2u;
    wr16(m, a0, 0u);
    d5w = (uint16_t)(d5w + (int16_t)s->d5_end_delta);
    a0 -= 2u;
    wr16(m, a0, d5w);

    r->a[0] = a0;
    r->d[2] = set_word((uint32_t)d2_sh, x);
    r->d[3] = set_word((uint32_t)d3_sh, y);
    r->d[5] = set_word(r->d[5], d5w);
}

int Gl_0275A0(const f3mem_t *m, f3regs_t *r)
{
    static const spr_seq_t seq_tbl[3][3] = {
        /* mode 3: idx 0 -> $1e==0, idx 1 -> $1e==2, idx 2 -> else */
        {
            { 0, 2, { 0x7610u, 0x0810u }, { 0 }, -16, -8, 0 },
            { 2, 7, { 0x7610u, 0x7E10u, 0x7C10u, 0xCC10u, 0x7E10u, 0x7E10u, 0x0810u },
              { 2, 1, 0, -1, -2, 1, 0 }, -32, -16, -1 },
            { 1, 4, { 0x7610u, 0xCC10u, 0x7E10u, 0x0810u }, { 1, 0, -1, 0 }, -16, -16, 0 }
        },
        /* mode 1 */
        {
            { 0, 1, { 0x0010u }, { 0 }, -16, -8, 0 },
            { 2, 4, { 0x7410u, 0xCC10u, 0x7C10u, 0x0810u }, { 3, -1, -1, 0 }, -32, -16, -1 },
            { 1, 2, { 0xC410u, 0x0810u }, { 1, 0 }, -16, -16, 0 }
        },
        /* mode 2 */
        {
            { 0, 1, { 0x0210u }, { 0 }, 0, -8, 0 },
            { 2, 4, { 0x7610u, 0xCE10u, 0x7E10u, 0x0A10u }, { 2, 1, -3, 0 }, 0, -16, 1 },
            { 1, 2, { 0xC610u, 0x0A10u }, { 1, 0 }, 0, -16, 0 }
        }
    };
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a5 - 0x3CF4u);           /* 0x0275A0 movea.l -$3cf4(a5),a3 */
    uint32_t a2 = a5 - 0x34F0u;                    /* 0x0275A4 lea.l -$34f0(a5),a2 */
    uint32_t a1 = rd32(m, a5 + 0x6204u) + 0x80u;   /* 0x0275A8..0x0275AC */
    uint32_t a4 = r->a[4] + 0x10u;                 /* 0x0275B0 lea.l $10(a4),a4 */
    uint16_t d7w = 7u;                             /* 0x0275B4 moveq #$7,d7 */

    r->a[3] = a3;
    r->a[2] = a2;
    r->a[1] = a1;
    r->a[4] = a4;
    r->d[7] = 7u;

    for (;;) {
        int16_t d5w = (int16_t)rd16(m, a4);        /* 0x0275B6 move.w (a4),d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)d5w);
        if (d5w >= 0) {                            /* 0x0275B8 bpl.b $275c8 */
            uint16_t idx = rd16(m, a4 + 4u);       /* 0x0275CC move.w $4(a4),d0 */
            int32_t d3 = (int32_t)(rd32(m, a4 + 0x0Cu) +
                         rd32(m, 0x00027588u + (uint32_t)(int16_t)idx * 4u)); /* 0x0275C8..0x0275D0 */
            int32_t d2;

            r->d[0] = set_word(r->d[0], idx);
            r->d[3] = (uint32_t)d3;
            wr32(m, a4 + 0x0Cu, (uint32_t)d3);     /* 0x0275D4 move.l d3,$c(a4) */
            d2 = (int32_t)rd32(m, a4 + 8u);        /* 0x0275D8 move.l $8(a4),d2 */
            r->d[2] = (uint32_t)d2;

            if (d3 >= 0x0000B000) {                /* 0x0275DC..0x0275E2 cmpi.l #$b000,d3 ; blt.b $275f6 */
                wr16(m, a4, 0xFFFFu);              /* 0x0275E4 move.w #$ffff,(a4) */
            } else {
                uint16_t d4w;
                uint8_t mode;

                d5w = (int16_t)(rd16(m, a4 + 0x1Cu) + rd16(m, 0x000C779Cu)); /* 0x0275F6..0x0275FA */
                r->d[5] = set_word(r->d[5], (uint16_t)d5w);
                d4w = (uint16_t)((rd16(m, a4) + 1u) & 0x000Fu); /* 0x027600..0x027604 */
                wr16(m, a4, d4w);                  /* 0x027608 move.w d4,(a4) */
                d4w = rd16(m, 0x00027548u + (uint32_t)(int16_t)d4w * 2u); /* 0x02760A */
                r->d[4] = set_word(r->d[4], d4w);

                mode = (uint8_t)(rd8(m, a4 + 2u) & 3u); /* 0x027610..0x027614 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | mode;
                if (mode == 0u) {                  /* 0x027618 beq.w $27a4e */
                    if ((rd8(m, a4 + 3u) & 1u) == 0u) { /* 0x027A4E btst #$0,$3(a4) */
                        uint32_t x2;
                        wr8(m, a4 + 3u, rd8(m, a4 + 3u) | 1u);
                        push_long(m, r, (uint32_t)d2);
                        r->d[0] = rd32(m, a4 + 8u) - 0x00000800u;
                        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00000A00u;
                        x2 = rd16(m, a4 + 4u);
                        if ((rd8(m, a4 + 2u) & 4u) == 0u) {
                            x2 |= 0x8000u;
                        }
                        r->d[2] = set_word(r->d[2], (uint16_t)x2);
                        push_long(m, r, 0x00027A86u);
                        if (sub_027AF0(m, r) < 0) {
                            return -1;
                        }
                        d2 = (int32_t)rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        r->d[2] = (uint32_t)d2;
                    }
                    if ((rd8(m, a4 + 3u) & 2u) == 0u) { /* 0x027A88 btst #$1,$3(a4) */
                        uint32_t x2;
                        wr8(m, a4 + 3u, rd8(m, a4 + 3u) | 2u);
                        push_long(m, r, (uint32_t)d2);
                        r->d[0] = rd32(m, a4 + 8u) + 0x00000800u;
                        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00000A00u;
                        x2 = (uint16_t)(rd16(m, a4 + 4u) + 0x4000u);
                        if ((rd8(m, a4 + 2u) & 8u) == 0u) {
                            x2 |= 0x8000u;
                        }
                        r->d[2] = set_word(r->d[2], (uint16_t)x2);
                        push_long(m, r, 0x00027AC4u);
                        if (sub_027AF0(m, r) < 0) {
                            return -1;
                        }
                        d2 = (int32_t)rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        r->d[2] = (uint32_t)d2;
                    }
                    wr16(m, a4, 0xFFFFu);          /* 0x027AC6 move.w #$ffff,(a4) */
                } else {
                    int tbl_idx = (mode == 3u) ? 0 : (int)mode;
                    if (mode == 1u && (rd8(m, a4 + 3u) & 2u) == 0u) { /* 0x0277A2 */
                        uint32_t x2;
                        wr8(m, a4 + 3u, rd8(m, a4 + 3u) | 2u);
                        push_long(m, r, (uint32_t)d2);
                        r->d[0] = rd32(m, a4 + 8u) + 0x00000800u;
                        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00000A00u;
                        x2 = (uint16_t)(rd16(m, a4 + 4u) + 0x4000u);
                        if ((rd8(m, a4 + 2u) & 8u) == 0u) {
                            x2 |= 0x8000u;
                        }
                        r->d[2] = set_word(r->d[2], (uint16_t)x2);
                        push_long(m, r, 0x000277DEu);
                        if (sub_027AF0(m, r) < 0) {
                            return -1;
                        }
                        d2 = (int32_t)rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        r->d[2] = (uint32_t)d2;
                    } else if (mode == 2u && (rd8(m, a4 + 3u) & 1u) == 0u) { /* 0x027900 */
                        uint32_t x2;
                        wr8(m, a4 + 3u, rd8(m, a4 + 3u) | 1u);
                        push_long(m, r, (uint32_t)d2);
                        r->d[0] = rd32(m, a4 + 8u) - 0x00000800u;
                        r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00000A00u;
                        x2 = rd16(m, a4 + 4u);
                        if ((rd8(m, a4 + 2u) & 4u) == 0u) {
                            x2 |= 0x8000u;
                        }
                        r->d[2] = set_word(r->d[2], (uint16_t)x2);
                        push_long(m, r, 0x00027938u);
                        if (sub_027AF0(m, r) < 0) {
                            return -1;
                        }
                        d2 = (int32_t)rd32(m, r->a[7]);
                        r->a[7] += 4u;
                        r->d[2] = (uint32_t)d2;
                    }

                    if (a3 < a2) {                 /* 0x02762C / 0x0277E0 / 0x02793A */
                        uint32_t h1 = rd32(m, a4 + 0x18u);
                        uint32_t v0 = (uint32_t)d3 - h1;
                        uint32_t w1;
                        wr32(m, a3, v0);
                        a3 += 4u;
                        v0 += h1 + h1;
                        wr32(m, a3, v0);
                        a3 += 4u;

                        w1 = rd32(m, a4 + 0x10u);
                        r->d[1] = w1;
                        if (mode == 3u) {
                            v0 = (uint32_t)d2 - w1;
                            wr32(m, a3, v0);
                            a3 += 4u;
                            v0 += w1 + w1;
                            wr32(m, a3, v0);
                            a3 += 4u;
                            wr16(m, a3, 1u);
                            a3 += 2u;
                            wr16(m, a3, rd16(m, a4 + 6u));
                            a3 += 2u;
                            w1 = rd32(m, a4 + 0x14u);
                            r->d[1] = w1;
                            v0 = (uint32_t)d2 - w1;
                            wr32(m, a3, v0);
                            a3 += 4u;
                            v0 += w1 + w1;
                            wr32(m, a3, v0);
                            a3 += 4u;
                        } else if (mode == 1u) {
                            v0 = (uint32_t)d2 - rd32(m, a4 + 0x10u);
                            wr32(m, a3, v0);
                            a3 += 4u;
                            v0 = (uint32_t)d2 - rd32(m, a4 + 0x14u);
                            wr32(m, a3, v0);
                            a3 += 4u;
                            wr16(m, a3, 0u);
                            a3 += 2u;
                            wr16(m, a3, rd16(m, a4 + 6u));
                            a3 += 2u;
                            a3 += 8u;
                        } else {
                            v0 = (uint32_t)d2 + rd32(m, a4 + 0x14u);
                            wr32(m, a3, v0);
                            a3 += 4u;
                            v0 = (uint32_t)d2 + rd32(m, a4 + 0x10u);
                            wr32(m, a3, v0);
                            a3 += 4u;
                            wr16(m, a3, 0u);
                            a3 += 2u;
                            wr16(m, a3, rd16(m, a4 + 6u));
                            a3 += 2u;
                            a3 += 8u;
                        }
                        r->d[0] = v0;
                        wr32(m, a3, a4 + 2u);
                        a3 += 4u;
                        r->a[3] = a3;
                    }

                    if (r->a[0] > a1) {            /* 0x02766C / 0x027814 / 0x02796E */
                        uint16_t k1e = rd16(m, a4 + 0x1Eu);
                        int si = (k1e == 0u) ? 0 : ((k1e == 2u) ? 1 : 2);
                        uint32_t old_d0 = r->d[0];
                        emit_spr_seq(m, r, &seq_tbl[tbl_idx][si], d2, d3, d4w, (uint16_t)d5w);
                        r->d[0] = set_word(old_d0, k1e);
                    }
                }
            }
        }
        a4 += 0x20u;                               /* lea.l $20(a4),a4 */
        r->a[4] = a4;
        d7w--;                                     /* dbra d7 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    wr32(m, a5 - 0x3CF4u, a3);                     /* move.l a3,-$3cf4(a5) */
    r->a[7] += 4u;                                 /* rts */
    return 0;
}
