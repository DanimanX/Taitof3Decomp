/* ROM 0x030446: check lock-on reticle bounds for enemy sprite and assign lock-on slot */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400) */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u) {
            break;
        }
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) {
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0) {
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd) {
        goto out;
    }

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x03037C: check available player lock-on slots and acquire lock on target */
static int sGl_03037C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->d[1];
    uint16_t d1w = (uint16_t)d1;
    uint16_t d0w, d4w;
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint16_t popped;

    d1w = (uint16_t)((d1w << 8) | (d1w >> 8));          /* 0x03037C rol.w #$8, d1 */
    d1 = (d1 & 0xFFFF0000u) | d1w;
    d4w = (uint16_t)(d1 & 0x0Fu);
    d0w = rd16(m, 0x0003041Au + (uint32_t)d4w * 2u);
    d4w = (uint16_t)((d1 & 0xF0u) >> 4);
    d0w = (uint16_t)(d0w + rd16(m, 0x0003041Au + (uint32_t)d4w * 2u));

    d1 = (d1 << 8) | (d1 >> 24);                        /* 0x030398 rol.l #$8, d1 */
    r->d[1] = d1;
    d4w = (uint16_t)(d1 & 0x0Fu);
    d0w = (uint16_t)(d0w + rd16(m, 0x0003041Au + (uint32_t)d4w * 2u));
    d4w = (uint16_t)((d1 & 0xF0u) >> 4);
    r->d[4] = set_word(r->d[4], d4w);
    d0w = (uint16_t)(d0w + rd16(m, 0x0003041Au + (uint32_t)d4w * 2u));

    r->d[0] = (uint32_t)d0w * 0x00E0u;                  /* 0x0303B4 mulu.w #$e0, d0 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);
    d0w = (uint16_t)(d0w - (uint16_t)r->d[2]);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {
        r->a[7] += 4u;
        return 0;
    }

    d4w = (uint16_t)(rd16(m, a2 + 0x8Eu) - 1u);
    r->d[4] = set_word(r->d[4], d4w);
    if ((int16_t)d4w < 0) {
        r->a[7] += 4u;
        return 0;
    }
    if (d4w > 7u) {
        d4w = 7u;
        r->d[4] = 7u;
    }

    push_word(m, r, d4w);
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);
    popped = rd16(m, r->a[7]);
    r->a[7] += 2u;
    d4w = popped;
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        if (rd16(m, a1) == 0u) {
            break;
        }
        a1 += 0x1C0u;
        r->a[1] = a1;
        d4w = (uint16_t)(d4w - 1u);
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w == 0xFFFFu) {
            r->a[7] += 4u;
            return 0;
        }
    }

    a1 -= 0x30u;
    r->a[1] = a1;
    d4w = (uint16_t)(-(int16_t)d4w);
    r->d[4] = set_word(r->d[4], d4w);
    push_word(m, r, d4w);
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);
    popped = rd16(m, r->a[7]);
    r->a[7] += 2u;
    d4w = (uint16_t)((uint16_t)r->d[4] + popped);
    r->d[4] = set_word(r->d[4], d4w);

    wr8(m, a0, (uint8_t)(rd8(m, a0) | (1u << (d4w & 7u))));
    wr8(m, a0 + 1u, 6u);
    wr16(m, a1 + 0x30u, 0x00F0u);
    wr32(m, a1 + 0x34u, a0);
    wr16(m, a1 + 0x32u, rd16(m, a2 + 0x8Cu));
    wr16(m, a2 + 0x8Cu, (uint16_t)(rd16(m, a2 + 0x8Cu) + 1u));

    push_word(m, r, 0x001Bu);
    push_long(m, r, 0x00030416u);
    if (sGl_0B562A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

static void update_locked_lasers(const f3mem_t *m, f3regs_t *r, uint8_t mask, uint32_t slot_base)
{
    uint32_t a1 = slot_base;
    uint16_t d4w = 0u;
    uint16_t d0w = 8u;

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | mask;
    if (mask == 0u) {
        return;
    }
    r->a[1] = a1;
    r->d[4] = 0u;
    r->d[0] = 8u;
    do {
        if ((r->d[1] & (1u << (d4w & 31u))) != 0u) {
            wr32(m, a1 + 0x38u, rd32(m, r->a[7]));
            wr32(m, a1 + 0x3Cu, r->d[5]);
            wr32(m, a1 + 0x40u, r->d[6]);
            wr32(m, a1 + 0x44u, r->d[7]);
        }
        a1 += 0x1C0u;
        r->a[1] = a1;
        d4w = (uint16_t)(d4w + 1u);
        r->d[4] = set_word(r->d[4], d4w);
    } while (d4w < d0w);
}

int Gl_030446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];

    push_word(m, r, d1w);                               /* 0x030446 movem.w d0-d1, -(a7) */
    push_word(m, r, d0w);

    if (rd16(m, a5 - 0x7F62u) == 0u) {                 /* 0x03044A tst.w -$7f62(a5) ; bne.b $304ca */
        if (rd8(m, a5 - 0x5D1Au) != 0u &&               /* 0x030450 tst.b -$5d1a(a5) ; beq.w $3053c */
            rd8(m, a5 - 0x34C3u) == 0u) {               /* 0x030458 tst.b -$34c3(a5) ; bne.w $3053c */
            uint32_t a1;

            d4w = (uint16_t)((d4w & 0xFFu) << 6);       /* 0x030460..0x030464 */
            r->d[4] = set_word(r->d[4], d4w);
            a1 = 0x00035050u + (uint32_t)(int32_t)(int16_t)d4w; /* 0x030466 lea.l $4be8(pc, d4.w), a1 */
            r->a[1] = a1;

            d2w = (uint16_t)(rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d2w * 2u) >> 1); /* 0x03046C..0x030470 */
            r->d[2] = set_word(r->d[2], d2w);
            d3w = (uint16_t)(rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d3w * 2u) >> 1); /* 0x030472..0x030476 */
            r->d[3] = set_word(r->d[3], d3w);

            d0w = (uint16_t)(d0w + d2w);                /* 0x030478 add.w d2, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if ((int16_t)d0w < (int16_t)rd16(m, a5 - 0x348Cu)) { /* 0x03047A cmp.w -$348c(a5), d0 ; blt.w $3053c */
                goto tail;
            }
            d2w = (uint16_t)(-(int16_t)d2w);            /* 0x030482 neg.w d2 */
            d2w = (uint16_t)(d2w + d2w);                /* 0x030484 add.w d2, d2 */
            d2w = (uint16_t)(d2w + d0w);                /* 0x030486 add.w d0, d2 */
            r->d[2] = set_word(r->d[2], d2w);
            if ((int16_t)d2w > (int16_t)rd16(m, a5 - 0x348Au)) { /* 0x030488 cmp.w -$348a(a5), d2 ; bgt.w $3053c */
                goto tail;
            }
            d1w = (uint16_t)(d1w + d3w);                /* 0x030490 add.w d3, d1 */
            r->d[1] = set_word(r->d[1], d1w);
            if ((int16_t)d1w < (int16_t)rd16(m, a5 - 0x3488u)) { /* 0x030492 cmp.w -$3488(a5), d1 ; blt.w $3053c */
                goto tail;
            }
            d3w = (uint16_t)(-(int16_t)d3w);            /* 0x03049A neg.w d3 */
            d3w = (uint16_t)(d3w + d3w);                /* 0x03049C add.w d3, d3 */
            d3w = (uint16_t)(d3w + d1w);                /* 0x03049E add.w d1, d3 */
            r->d[3] = set_word(r->d[3], d3w);
            if ((int16_t)d3w > (int16_t)rd16(m, a5 - 0x3486u)) { /* 0x0304A0 cmp.w -$3486(a5), d3 ; bgt.w $3053c */
                goto tail;
            }

            r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16); /* 0x0304A8 swap d2 */
            if (rd8(m, a0 + 1u) != 0u) {                /* 0x0304AA (no capture reaches it yet, not counted) */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) - 1u));
            } else {
                r->d[1] = rd32(m, a0);                  /* 0x0304B8 move.l (a0), d1 */
                r->a[1] = a5 + 0x4630u;                 /* 0x0304BA lea.l $4630(a5), a1 */
                r->a[2] = a5 - 0x34ECu;                 /* 0x0304BE lea.l -$34ec(a5), a2 */
                push_long(m, r, 0x000304C6u);           /* 0x0304C2 jsr $3037c(pc) */
                if (sGl_03037C(m, r) < 0) {
                    return -1;
                }
            }
        }
    } else {
        /* 0x0304CA (no capture reaches it yet, not counted) */
        if (rd8(m, a5 - 0x5D18u) != 0u && rd8(m, a5 - 0x33C3u) == 0u) {
            uint32_t a1;

            d4w = (uint16_t)((d4w & 0xFFu) << 6);
            r->d[4] = set_word(r->d[4], d4w);
            a1 = 0x00035050u + (uint32_t)(int32_t)(int16_t)d4w;
            r->a[1] = a1;

            d2w = (uint16_t)(rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d2w * 2u) >> 1);
            r->d[2] = set_word(r->d[2], d2w);
            d3w = (uint16_t)(rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d3w * 2u) >> 1);
            r->d[3] = set_word(r->d[3], d3w);

            d0w = (uint16_t)(d0w + d2w);
            r->d[0] = set_word(r->d[0], d0w);
            if ((int16_t)d0w < (int16_t)rd16(m, a5 - 0x338Cu)) {
                goto tail;
            }
            d2w = (uint16_t)(-(int16_t)d2w);
            d2w = (uint16_t)(d2w + d2w);
            d2w = (uint16_t)(d2w + d0w);
            r->d[2] = set_word(r->d[2], d2w);
            if ((int16_t)d2w > (int16_t)rd16(m, a5 - 0x338Au)) {
                goto tail;
            }
            d1w = (uint16_t)(d1w + d3w);
            r->d[1] = set_word(r->d[1], d1w);
            if ((int16_t)d1w < (int16_t)rd16(m, a5 - 0x3388u)) {
                goto tail;
            }
            d3w = (uint16_t)(-(int16_t)d3w);
            d3w = (uint16_t)(d3w + d3w);
            d3w = (uint16_t)(d3w + d1w);
            r->d[3] = set_word(r->d[3], d3w);
            if ((int16_t)d3w > (int16_t)rd16(m, a5 - 0x3386u)) {
                goto tail;
            }

            r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);
            if (rd8(m, a0 + 3u) != 0u) {
                wr8(m, a0 + 3u, (uint8_t)(rd8(m, a0 + 3u) - 1u));
            } else {
                r->d[1] = rd32(m, a0);
                a0 += 2u;
                r->a[0] = a0;
                r->a[1] = a5 + 0x5430u;
                r->a[2] = a5 - 0x33ECu;
                push_long(m, r, 0x0003053Au);
                if (sGl_03037C(m, r) < 0) {
                    return -1;
                }
                a0 -= 2u;
                r->a[0] = a0;
            }
        }
    }

tail:
    update_locked_lasers(m, r, rd8(m, a0), a5 + 0x4600u);        /* 0x03053C..0x03055E */
    update_locked_lasers(m, r, rd8(m, a0 + 2u), a5 + 0x5400u);   /* 0x030560..0x030584 */
    r->a[7] += 4u;                                              /* 0x030586 addq.l #$4, a7 */
    r->a[7] += 4u;                                              /* 0x030588 rts */
    return 0;
}
