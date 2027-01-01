/* ROM 0x09B2F8: draw character sprite rising toward target Y and advance state (A6) to $9B348 on arrival. */
#include "pb_auto.h"

/* Helper 0x09A806 (already validated in pb_09C780.c, not counted here). */
static int helper_09A806(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int32_t idx = (int32_t)(int16_t)r->d[0];
    uint32_t ptr;
    uint16_t d2w, x, y;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->a[0]);

    ptr = rd32(m, (uint32_t)(0x0009A8E8u + (uint32_t)(idx * 4)));
    d2w = (uint16_t)rd8(m, ptr);
    d2w = (uint16_t)((d2w << 1) + (uint16_t)idx);
    d2w = rd16(m, (uint32_t)(0x0009A8F4u + (uint32_t)((int32_t)(int16_t)d2w * 2)));
    y = rd16(m, (uint32_t)(0x0009A8E0u + (uint32_t)(idx * 4) + 2u));
    x = (uint16_t)(rd16(m, (uint32_t)(0x0009A8E0u + (uint32_t)(idx * 4))) + d2w);
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);

    r->d[2] = rd32(m, save_sp + 0u);
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;
    return 0;
}

/* Helper 0x09A862 (already validated in pb_09C7C0.c, not counted here). */
static int helper_09A862(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a0 = 0x0009A8F0u;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);

    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    r->d[0] = set_word(r->d[0], d0w);

    r->a[0] = rd32(m, save_sp);
    r->a[7] = sp + 4u;
    return 0;
}

/* Helper 0x09A876 (already validated in pb_09C9C2.c, not counted here). */
static int helper_09A876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w;
    uint16_t d6w = (uint16_t)r->d[6];
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a0 + 4u);
    a0 = rd32(m, a0 + 4u);
    d5w = rd16(m, a0 + 8u);
    d0w &= 1u;
    d5w ^= d0w;
    d6w = (uint16_t)(d6w + rd16(m, a0 + 0x0Au));

    if ((d5w & 1u) != 0u) {
        d1w = (uint16_t)(d1w - rd16(m, a0 + 4u));
    } else {
        d1w = (uint16_t)(d1w + rd16(m, a0 + 4u));
    }
    d2w = (uint16_t)(d2w + rd16(m, a0 + 6u));
    a0 = rd32(m, a0);

    d0w = (uint16_t)((((uint16_t)rd8(m, a0 + 1u) & 0x00FFu) + 1u) << 3);
    d1w = (uint16_t)(d1w - d0w);
    d0w = (uint16_t)((((uint16_t)rd8(m, a0) & 0x00FFu) + 1u) << 4);
    d2w = (uint16_t)(d2w - d0w);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;

    push_word(m, r, d3w);
    push_word(m, r, d4w);
    push_word(m, r, d5w);
    push_word(m, r, 0x0000u);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_long(m, r, a0);
    push_long(m, r, 0x0009A8D6u);
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 16u;
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_09B2F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t y;
    int rc;

    push_long(m, r, a4);                            /* 0x09B2F8 move.l a4, -(a7) */
    push_long(m, r, 0x0009B300u);                   /* 0x09B2FA jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09B300 addq.w #$4, a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09B302 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009B30Cu);                   /* 0x09B306 jsr $9a862.l */
    if ((rc = helper_09A862(m, r)) < 0) {
        return rc;
    }

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x09B30C move.w d0, d4 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09B30E move.w $30fa(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 8u));  /* 0x09B312 move.w $8(a4), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0Cu)); /* 0x09B316 move.w $c(a4), d2 */
    r->d[3] = set_word(r->d[3], 0x0004u);           /* 0x09B31A move.w #$4, d3 */
    r->a[0] = a4;                                   /* 0x09B31E movea.l a4, a0 */
    push_long(m, r, 0x0009B326u);                   /* 0x09B320 jsr $9a876.l */
    if ((rc = helper_09A876(m, r)) < 0) {
        return rc;
    }

    y = (uint16_t)(rd16(m, a4 + 0x0Cu) - 4u);       /* 0x09B326 subq.w #$4, $c(a4) */
    wr16(m, a4 + 0x0Cu, y);

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09B32A move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009B334u);                   /* 0x09B32E jsr $9a806.l */
    if ((rc = helper_09A806(m, r)) < 0) {
        return rc;
    }

    if ((int16_t)r->d[1] < (int16_t)y) {            /* 0x09B334 cmp.w $c(a4), d1 */
        wr32(m, r->a[6], 0x0009B2F8u);              /* 0x09B338 blt.b $9b2f0 */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x03F6u, 4u);                      /* 0x09B33A move.w #$4, -$3f6(a5) */
    wr32(m, r->a[6], 0x0009B348u);                  /* 0x09B340 move.l #$9b348, (a6) */
    r->a[7] += 4u;                                  /* 0x09B346 rts */
    return 0;
}
