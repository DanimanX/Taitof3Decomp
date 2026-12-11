/* ROM 0x067608: update 15-segment enemy body chain (grow/shrink segments via 00B7B6/00A6C2/00AFA4/03A982 and interpolate Z). */
#include "gl_auto.h"

static void gl_009E26(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E26 lea.l $9ef6(pc), a0 ; 0x009E2A andi.w #$ff, d0 ; 0x009E2E move.w (a0,d0.w*2),d0 ; ext.l ; *4 */
    uint32_t a0 = 0x00009EF6u;
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[0] = a0;
    r->d[0] = (uint32_t)(val << 2);
    r->a[7] += 4u;
}

static void gl_009E3A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x009E3A lea.l $9f76(pc), a0 ; 0x009E3E andi.w #$ff, d0 ; 0x009E42 move.w (a0,d0.w*2),d0 ; ext.l ; *4 */
    uint32_t a0 = 0x00009F76u;
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);
    int32_t val = (int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u);
    r->a[0] = a0;
    r->d[0] = (uint32_t)(val << 2);
    r->a[7] += 4u;
}

int Gl_067608(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1, a2, a3, d4;

    /* 0x067608 lea.l $90(a4), a1 ; 0x06760C move.l $4(a1), -(a7) ; 0x067610 move.l $8(a1), -(a7) */
    a1 = a4 + 0x90u;
    r->a[1] = a1;
    push_long(m, r, rd32(m, a1 + 4u));
    push_long(m, r, rd32(m, a1 + 8u));

    /* 0x067614 tst.w $64(a4) ; 0x067618 beq.w $67764 */
    if (rd16(m, a4 + 0x64u) != 0u) {
        /* 0x06761C tst.w $62(a4) ; 0x067620 beq.w $67760 */
        if (rd16(m, a4 + 0x62u) == 0u) {
            /* 0x067760 clr.w $64(a4) */
            wr16(m, a4 + 0x64u, 0u);
        } else {
            /* 0x067624 lea.l $170(a4), a3 ; 0x067628 movea.l a3, a2 */
            a3 = a4 + 0x170u;
            a2 = a3;
            do {
                /* 0x06762A suba.w #$10, a2 ; 0x06762E tst.w (a2) ; 0x067630 beq.b $6762a */
                a2 -= 0x10u;
            } while (rd16(m, a2) == 0u);
            /* 0x067632 move.w #$2, (a2) */
            wr16(m, a2, 2u);

            /* 0x067636..06764E jsr $b7b6.l */
            r->d[0] = (uint32_t)((int32_t)rd32(m, a3 + 4u) >> 1);
            r->d[1] = (uint32_t)((int32_t)rd32(m, a3 + 8u) >> 1);
            r->d[2] = (uint32_t)((int32_t)rd32(m, a2 + 4u) >> 1);
            r->d[3] = (uint32_t)((int32_t)rd32(m, a2 + 8u) >> 1);
            r->a[2] = a2;
            r->a[3] = a3;
            push_long(m, r, 0x067654u);
            if (Gl_00B7B6(m, r) < 0) return -1;

            /* 0x067654 lsl.w #$1, d1 ; 0x067656 cmpi.w #$300, d1 ; 0x06765A ble.w $6771c */
            uint16_t d1w = (uint16_t)((r->d[1] & 0xFFFFu) << 1);
            r->d[1] = set_word(r->d[1], d1w);
            if ((int16_t)d1w <= 0x0300) {
                /* 0x06771C..067730 */
                wr32(m, a2, 0u);
                wr32(m, a2 + 4u, 0u);
                wr32(m, a2 + 8u, 0u);
                wr32(m, a2 + 0xCu, 0u);
                wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) - 1u));
                if (rd16(m, a4 + 0x62u) == 0u) {
                    wr16(m, a4 + 0x64u, 0u);
                }
            } else {
                /* 0x06765E..067694 */
                d1w = (uint16_t)(d1w - 0x0300u);
                r->d[1] = set_word(r->d[1], d1w);
                uint16_t d7w = d1w;
                r->d[7] = set_word(r->d[7], d7w);
                r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x68u) >> 1);
                r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x6Cu) >> 1);
                r->d[2] = (uint32_t)((int32_t)rd32(m, a2 + 4u) >> 1);
                r->d[3] = (uint32_t)((int32_t)rd32(m, a2 + 8u) >> 1);
                push_long(m, r, 0x067682u);
                if (Gl_00AFA4(m, r) < 0) return -1;

                r->d[1] = set_word(r->d[1], 0x0400u);
                r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) << 8));
                r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u);
                push_long(m, r, 0x067694u);
                if (Gl_03A982(m, r) < 0) return -1;

                wr16(m, a3 + 2u, (uint16_t)r->d[0]);
                uint32_t d2 = (uint32_t)d7w;
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a3 + 2u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
                uint8_t d1b = (uint8_t)r->d[1];
                push_long(m, r, 0x0676A8u);
                gl_009E3A(m, r);
                r->d[0] = (uint32_t)(((int32_t)r->d[0] * (int32_t)d2) >> 8) + rd32(m, a4 + 0x68u);
                wr32(m, a2 + 4u, r->d[0]);

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x0676BEu);
                gl_009E26(m, r);
                r->d[0] = (uint32_t)(((int32_t)r->d[0] * (int32_t)d2) >> 8) + rd32(m, a4 + 0x6Cu);
                wr32(m, a2 + 8u, r->d[0]);
                r->d[2] = d2;

                /* 0x0676CC cmpa.l a1, a2 ; 0x0676CE beq.b $67734 */
                if (a2 != a1) {
                    r->d[0] = set_word(r->d[0], rd16(m, a2 + 2u));
                    r->d[1] = set_word(r->d[1], 0x1000u);
                    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a3 + 2u);
                    push_long(m, r, 0x0676E2u);
                    if (Gl_03A982(m, r) < 0) return -1;
                    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) >> 8));
                    d1b = (uint8_t)r->d[0];
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                    a3 = a2;
                    a2 -= 0x10u;
                    push_long(m, r, 0x0676F2u);
                    gl_009E3A(m, r);
                    r->d[0] <<= 2;
                    r->d[2] = r->d[0] << 1;
                    r->d[0] += r->d[2] + rd32(m, a3 + 4u);
                    wr32(m, a2 + 4u, r->d[0]);

                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                    push_long(m, r, 0x06770Au);
                    gl_009E26(m, r);
                    r->d[0] <<= 2;
                    r->d[2] = r->d[0] << 1;
                    r->d[0] += r->d[2] + rd32(m, a3 + 8u);
                    wr32(m, a2 + 8u, r->d[0]);
                }
            }
            /* 0x067734 tst.w $82(a4) ; 0x067738 bne.b $67764 */
            if (rd16(m, a4 + 0x82u) == 0u) {
                a3 = a4 + 0x90u;
                int32_t d0 = (int32_t)rd32(m, a3 + 0xCu) + 0x30000;
                a2 = a3 + 0xE0u;
                int32_t tail_z = (int32_t)rd32(m, a2 + 0xCu);
                if (d0 >= tail_z) d0 = tail_z;
                wr32(m, a3 + 0xCu, (uint32_t)d0);
                r->d[0] = (uint32_t)d0;
            }
        }
    }

    /* 0x067764..067786 */
    a3 = a4 + 0x170u;
    a1 = a4 + 0x90u;
    wr32(m, a3 + 4u, rd32(m, a4 + 0x68u));
    wr32(m, a3 + 8u, rd32(m, a4 + 0x6Cu));
    d4 = a1;
    a2 = a3;
    do {
        a2 -= 0x10u;
    } while (rd16(m, a2) == 0u);

    /* 0x067788..067836 */
    while (a3 != d4) {
        r->d[0] = (uint32_t)((int32_t)rd32(m, a3 + 4u) >> 1);
        r->d[1] = (uint32_t)((int32_t)rd32(m, a3 + 8u) >> 1);
        r->d[2] = (uint32_t)((int32_t)rd32(m, a2 + 4u) >> 1);
        r->d[3] = (uint32_t)((int32_t)rd32(m, a2 + 8u) >> 1);
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[3] = a3;
        r->d[4] = d4;
        push_long(m, r, 0x0677ACu);
        if (Gl_00A6C2(m, r) < 0) return -1;

        uint16_t d1w = (uint16_t)((r->d[1] & 0xFFFFu) << 1);
        uint16_t d0w = (uint16_t)((r->d[0] & 0xFFFFu) << 8);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a3 + 2u, d0w);

        if (d1w != 0x0C00u) {
            if ((int16_t)d1w <= 0x0C00 && rd16(m, a2) == 2u) {
                uint32_t d2 = (uint32_t)d1w;
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a3 + 2u);
                uint8_t d1b = (uint8_t)r->d[0];
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x0677D2u);
                gl_009E3A(m, r);
                r->d[0] = (uint32_t)(((int32_t)r->d[0] * (int32_t)d2) >> 8) + rd32(m, a3 + 4u);
                wr32(m, a2 + 4u, r->d[0]);

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x0677E8u);
                gl_009E26(m, r);
                r->d[0] = (uint32_t)(((int32_t)r->d[0] * (int32_t)d2) >> 8) + rd32(m, a3 + 8u);
                wr32(m, a2 + 8u, r->d[0]);
                r->d[2] = d2;
            } else {
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a3 + 2u);
                uint8_t d1b = (uint8_t)r->d[0];
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x067804u);
                gl_009E3A(m, r);
                r->d[0] <<= 2;
                r->d[2] = r->d[0] << 1;
                r->d[0] += r->d[2] + rd32(m, a3 + 4u);
                wr32(m, a2 + 4u, r->d[0]);

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x06781Cu);
                gl_009E26(m, r);
                r->d[0] <<= 2;
                r->d[2] = r->d[0] << 1;
                r->d[0] += r->d[2] + rd32(m, a3 + 8u);
                wr32(m, a2 + 8u, r->d[0]);
                wr16(m, a2, 1u);
            }
        }
        a3 = a2;
        a2 -= 0x10u;
    }

    /* 0x06783A..0678BA */
    if (rd16(m, a4 + 0x62u) != 0x000Cu && rd16(m, a4 + 0x60u) != 0u) {
        a2 = a4 + 0x90u;
        a3 = a4 + 0x170u;
        r->d[0] = (uint32_t)((int32_t)rd32(m, a2 + 4u) >> 8);
        r->d[1] = (uint32_t)((int32_t)rd32(m, a2 + 8u) >> 8);
        r->d[2] = (uint32_t)((int32_t)rd32(m, a3 + 4u) >> 8);
        r->d[3] = (uint32_t)((int32_t)rd32(m, a3 + 8u) >> 8);
        r->a[2] = a2;
        r->a[3] = a3;
        push_long(m, r, 0x067872u);
        if (Gl_00B7B6(m, r) < 0) return -1;

        uint16_t d0w = rd16(m, a4 + 0x62u);
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)r->d[1] >= (int16_t)rd16(m, 0x000675ECu + (uint32_t)(int16_t)d0w * 2u)) {
            do {
                a2 += 0x10u;
            } while (rd16(m, a2) != 0u);
            wr16(m, a2, 2u);
            wr32(m, a2 + 2u, rd32(m, a3 + 2u));
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a3 + 2u);
            uint8_t d1b = (uint8_t)r->d[0];
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            push_long(m, r, 0x06789Cu);
            gl_009E3A(m, r);
            r->d[0] += rd32(m, a3 + 4u);
            wr32(m, a2 + 4u, r->d[0]);

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
            push_long(m, r, 0x0678ACu);
            gl_009E26(m, r);
            r->d[0] += rd32(m, a3 + 8u);
            wr32(m, a2 + 8u, r->d[0]);
            wr32(m, a2 + 0xCu, rd32(m, a3 + 0xCu));
            wr16(m, a4 + 0x62u, (uint16_t)(rd16(m, a4 + 0x62u) + 1u));
        }
    }

    /* 0x0678BE..0678D2 */
    a1 = a4 + 0x90u;
    uint32_t old_y = rd32(m, r->a[7]); r->a[7] += 4u;
    uint32_t old_x = rd32(m, r->a[7]); r->a[7] += 4u;
    uint32_t dx = old_x - rd32(m, a1 + 4u);
    uint32_t dy = old_y - rd32(m, a1 + 8u);
    wr32(m, a4 + 0x70u, rd32(m, a4 + 0x70u) - dx);
    wr32(m, a4 + 0x74u, rd32(m, a4 + 0x74u) - dy);

    /* 0x0678D6..0679D0 */
    a1 = a4 + 0x160u;
    a3 = a4 + 0x90u;
    d4 = a1;
    a2 = a3;
    wr32(m, a3 + 4u, rd32(m, a4 + 0x70u));
    wr32(m, a3 + 8u, rd32(m, a4 + 0x74u));

    while (a2 != d4) {
        a2 += 0x10u;
        if (rd16(m, a2) == 0u) continue;

        r->d[0] = (uint32_t)((int32_t)rd32(m, a2 + 4u) >> 1);
        r->d[1] = (uint32_t)((int32_t)rd32(m, a2 + 8u) >> 1);
        r->d[2] = (uint32_t)((int32_t)rd32(m, a3 + 4u) >> 1);
        r->d[3] = (uint32_t)((int32_t)rd32(m, a3 + 8u) >> 1);
        r->a[1] = a1;
        r->a[2] = a2;
        r->a[3] = a3;
        r->d[4] = d4;
        push_long(m, r, 0x067922u);
        if (Gl_00A6C2(m, r) < 0) return -1;

        uint16_t d1w = (uint16_t)((r->d[1] & 0xFFFFu) << 1);
        uint16_t d0w = (uint16_t)((r->d[0] & 0xFFFFu) << 8);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 2u, d0w);

        r->a[0] = a4 + 0x90u;
        if (a3 == r->a[0] && rd16(m, a4 + 0x82u) != 0u) {
            wr16(m, a2 + 2u, 0u);
            if ((int32_t)rd32(m, a3 + 4u) < 0) {
                wr16(m, a2 + 2u, 0x8000u);
            }
        }

        if (d1w != 0x0C00u) {
            if ((int16_t)d1w <= 0x0C00 && rd16(m, a2) == 2u) {
                uint32_t d2 = (uint32_t)d1w;
                uint8_t d1b = (uint8_t)(rd8(m, a2 + 2u) + 0x80u);
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x06796Cu);
                gl_009E3A(m, r);
                r->d[0] = (uint32_t)(((int32_t)r->d[0] * (int32_t)d2) >> 8) + rd32(m, a3 + 4u);
                wr32(m, a2 + 4u, r->d[0]);

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x067982u);
                gl_009E26(m, r);
                r->d[0] = (uint32_t)(((int32_t)r->d[0] * (int32_t)d2) >> 8) + rd32(m, a3 + 8u);
                wr32(m, a2 + 8u, r->d[0]);
                r->d[2] = d2;
            } else {
                uint8_t d1b = (uint8_t)(rd8(m, a2 + 2u) + 0x80u);
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x0679A2u);
                gl_009E3A(m, r);
                r->d[0] <<= 2;
                r->d[2] = r->d[0] << 1;
                r->d[0] += r->d[2] + rd32(m, a3 + 4u);
                wr32(m, a2 + 4u, r->d[0]);

                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1b;
                push_long(m, r, 0x0679BAu);
                gl_009E26(m, r);
                r->d[0] <<= 2;
                r->d[2] = r->d[0] << 1;
                r->d[0] += r->d[2] + rd32(m, a3 + 8u);
                wr32(m, a2 + 8u, r->d[0]);
                wr16(m, a3, 1u);
            }
        }
        a3 = a2;
    }

    /* 0x0679D4..0679E4 */
    a3 = a4 + 0x90u;
    r->d[0] = rd32(m, a3 + 4u);
    r->d[1] = rd32(m, a3 + 8u);
    wr32(m, a4 + 0x70u, r->d[0]);
    wr32(m, a4 + 0x74u, r->d[1]);

    /* 0x0679E8..067A1C */
    uint32_t d0 = (uint32_t)rd16(m, a4 + 0x62u);
    r->d[0] = d0;
    if (d0 != 0u) {
        a3 = a4 + 0x90u;
        a2 = a3 + 0xE0u;
        int32_t d1 = (int32_t)rd32(m, a2 + 0xCu) - (int32_t)rd32(m, a3 + 0xCu);
        uint16_t cnt = (uint16_t)(d0 + 1u);
        d1 /= (int32_t)cnt;
        uint16_t d0w = (uint16_t)(cnt - 2u);
        uint32_t d2 = rd32(m, a3 + 0xCu);
        do {
            a3 += 0x10u;
            d2 += (uint32_t)d1;
            wr32(m, a3 + 0xCu, d2);
            d0w = (uint16_t)(d0w - 1u);
        } while (d0w != 0xFFFFu);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = (uint32_t)d1;
        r->d[2] = d2;
    }

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[4] = d4;
    /* 0x067A1C rts */
    r->a[7] += 4u;
    return 0;
}
