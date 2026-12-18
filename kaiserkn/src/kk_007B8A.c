/* ROM 0x007B8A: scan table at A2+0xB8 for entries matching A2+0x62 and enqueue sound effects via 0x096D0A. */
#include "kk_auto.h"

/* 0x096C5C (no capture reaches it yet, not counted) */
static void sKk_096C5C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t a1, uint16_t *d1_w)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x76A2u;
    uint16_t cnt;

    push_long(m, r, ret_pc);
    cnt = (uint16_t)rd8(m, a2);
    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), (uint8_t)cnt);
    cnt = (uint16_t)(cnt - 1u);
    for (;;) {
        *d1_w = (uint16_t)((*d1_w + 1u) & 0x03FFu);
        if (cnt == 0u) {
            break;
        }
        cnt -= 1u;
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(*d1_w), rd8(m, a2));
        a2 += 1u;
    }
    r->a[7] += 4u;
}

/* 0x096D0A (no capture reaches it yet, not counted) */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    int16_t arg_id;
    uint32_t a1, a0, a2;
    uint16_t d1_w, disp;
    uint8_t kind;

    if ((rd8(m, a5 + 0x1398u) & 0x80u) == 0u) {
        if ((rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if (rd8(m, a5 + 0x13C6u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x7620u) != 0u) {
        goto done;
    }
    arg_id = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (arg_id < 0 || arg_id > (int16_t)rd16(m, 0x0010DCB8u)) {
        goto done;
    }

    a1 = 0x00C00000u;
    d1_w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);
    a0 = rd32(m, a5 + 0x761Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)arg_id * 4));
    kind = rd8(m, a0);
    a0 += 1u;
    disp = rd16(m, 0x00096D6Cu + (uint32_t)kind * 2u);

    push_long(m, r, 0x00096D60u);
    switch ((uint32_t)(0x00096D6Cu + (int32_t)(int16_t)disp)) {
    case 0x00096D76u: {
        uint8_t b0 = rd8(m, a0);
        if ((b0 & 0x80u) == 0u) {
            wr8(m, a5 + 0x7622u + (uint32_t)b0, b0);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0381u);
            wr8(m, a2 + 2u, b0);
            sKk_096C5C(m, r, 0x00096D92u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, b0);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C(m, r, 0x00096DA4u, a1, &d1_w);
        } else {
            uint8_t ch = (uint8_t)(b0 & 0x7Fu);
            wr8(m, a5 + 0x7622u + (uint32_t)ch, b0);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0381u);
            wr8(m, a2 + 2u, b0);
            sKk_096C5C(m, r, 0x00096DC2u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, b0);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C(m, r, 0x00096DD4u, a1, &d1_w);
            a2 = a5 + 0x76A2u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, ch);
            wr8(m, a2 + 3u, rd8(m, a0 + 1u));
            sKk_096C5C(m, r, 0x00096DE6u, a1, &d1_w);
        }
        break;
    }
    case 0x00096DE8u: {
        uint8_t b0 = rd8(m, a0);
        uint8_t ch = (uint8_t)(b0 & 0x7Fu);
        wr8(m, a5 + 0x7622u + (uint32_t)ch, b0);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0381u);
        wr8(m, a2 + 2u, b0);
        sKk_096C5C(m, r, 0x00096E06u, a1, &d1_w);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0486u);
        wr8(m, a2 + 2u, b0);
        wr8(m, a2 + 3u, rd8(m, a0 + 1u));
        sKk_096C5C(m, r, 0x00096E18u, a1, &d1_w);
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x0488u);
        wr8(m, a2 + 2u, b0);
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        sKk_096C5C(m, r, 0x00096E2Au, a1, &d1_w);
        break;
    }
    case 0x00096E2Cu: {
        uint16_t idx = (uint16_t)((((uint16_t)rd8(m, a0) - 1u) << 3) & 0xFFFFu);
        uint8_t lo = (uint8_t)((idx & 0xFFu) + rd8(m, a0 + 2u));
        int16_t sidx = (int16_t)((idx & 0xFF00u) | lo);
        uint32_t ptr_t = a5 + 0x7C0Eu + (uint32_t)(sidx * 2);
        uint32_t ptr_v = a5 + 0x7BFFu + (uint32_t)sidx;
        int16_t dur;

        push_long(m, r, ptr_t);
        push_long(m, r, ptr_v);
        if (rd16(m, ptr_t) != 0u) {
            uint8_t val = rd8(m, ptr_v);
            if (val != 0u) {
                a2 = a5 + 0x76A2u;
                wr16(m, a2, 0x058Fu);
                wr8(m, a2 + 2u, rd8(m, a0));
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));
                wr8(m, a2 + 4u, val);
                sKk_096C5C(m, r, 0x00096E6Au, a1, &d1_w);
            }
        }
        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Du);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));
        sKk_096C5C(m, r, 0x00096E84u, a1, &d1_w);

        a2 = a5 + 0x76A2u;
        wr16(m, a2, 0x068Eu);
        wr8(m, a2 + 2u, rd8(m, a0));
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));
        wr8(m, a2 + 5u, rd8(m, a0 + 1u));
        sKk_096C5C(m, r, 0x00096E9Eu, a1, &d1_w);

        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, a2, rd8(m, a0 + 5u));
        a2 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        dur = (int16_t)(int8_t)rd8(m, a0 + 6u);
        if (dur >= 0) {
            if (dur == 0) {
                dur = 1;
            }
            dur = (int16_t)(dur * 0x3C);
        }
        wr16(m, a2, (uint16_t)dur);
        break;
    }
    case 0x00096EBCu: {
        uint16_t cnt = (uint16_t)rd8(m, a0);
        a0 += 1u;
        for (;;) {
            if (cnt == 0u) {
                break;
            }
            cnt -= 1u;
            wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1_w, rd8(m, a0));
            a0 += 1u;
            d1_w = (uint16_t)((d1_w + 1u) & 0x03FFu);
        }
        break;
    }
    default:
        break;
    }
    r->a[7] += 4u;

    d1_w = (uint16_t)(d1_w + d1_w);
    wr16(m, a1 + 0x0480u, d1_w);

done:
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

int Kk_007B8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[2] + 0xB8u);                        /* 0x007B8A movea.l $b8(a2),a0 */
    uint16_t d1_w;

    r->a[0] = a0;
    r->d[0] = a0;                                                  /* 0x007B8E move.l a0,d0 */
    if (a0 == 0u) {                                                /* 0x007B90 bne.b $7b94 */
        /* 0x007B92 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    d1_w = rd16(m, a0);                                            /* 0x007B94 move.w (a0)+,d1 */
    a0 += 2u;
    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;

    do {
        uint16_t d0_w = rd16(m, a0);                               /* 0x007B96 move.w (a0),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
        if (d0_w != 0u && d0_w == rd16(m, r->a[2] + 0x62u)) {      /* 0x007B98..0x007B9E */
            /* 0x007BA0..0x007BB8 (no capture reaches it yet, not counted) */
            d0_w = rd16(m, a0 + 2u);
            if (rd16(m, r->a[2] + 0x14u) != 6u) {
                d0_w = (uint16_t)(d0_w + 0x00F0u);
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
            push_word(m, r, d0_w);
            push_long(m, r, 0x00007BB8u);
            sKk_096D0A(m, r);
            r->a[7] += 2u;
        }
        a0 += 4u;                                                  /* 0x007BBA addq.l #$4,a0 */
        r->a[0] = a0;
        d1_w = (uint16_t)(d1_w - 1u);                              /* 0x007BBC subq.w #$1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
    } while (d1_w != 0u);                                          /* 0x007BBE bne.b $7b96 */

    r->a[7] += 4u;                                                 /* 0x007BC0 rts */
    return 0;
}
