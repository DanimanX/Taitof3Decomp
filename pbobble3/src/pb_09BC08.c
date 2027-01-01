/* ROM 0x09BC08: draw transition sprite via sub_09BC9A, advance Y velocity/position, and loop until reaching target Y from 09A806, then play sound 0x20 and advance state (A6) to 09BC52. */
#include "pb_auto.h"

/* Local helper for 09A806 (already in pb_09C780.c). */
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

    ptr = rd32(m, (uint32_t)(0x0009A8E8 + idx * 4));
    d2w = (uint16_t)rd8(m, ptr);
    d2w = (uint16_t)((d2w << 1) + (uint16_t)idx);
    d2w = rd16(m, (uint32_t)(0x0009A8F4 + (int32_t)(int16_t)d2w * 2));
    y = rd16(m, (uint32_t)(0x0009A8E0 + idx * 4 + 2));
    x = (uint16_t)(rd16(m, (uint32_t)(0x0009A8E0 + idx * 4)) + d2w);
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);

    r->d[2] = rd32(m, save_sp + 0u);
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;
    return 0;
}

/* Local helper for 09A862 (already in pb_09C7C0.c). */
static int helper_09A862(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint16_t d0w = (uint16_t)r->d[0];

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);

    d0w = rd16(m, 0x0009A8F0u + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    r->d[0] = set_word(r->d[0], d0w);

    r->a[0] = rd32(m, save_sp);
    r->a[7] = sp + 4u;
    return 0;
}

/* Local helper for 09A876 (already in pb_09C9C2.c). */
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

/* ROM 0x09BC9A: draw object A4 sprite at ($8(A4), $C(A4)) with palette D2.w and priority 3 via 09A876. */
static int sub_09BC9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int rc;

    r->a[0] = a4;                                   /* 0x09BC9A movea.l a4, a0 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[2]); /* 0x09BC9C move.w d2, d4 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09BC9E move.w $30fa(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 8u));  /* 0x09BCA2 move.w $8(a4), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0Cu)); /* 0x09BCA6 move.w $c(a4), d2 */
    r->d[3] = set_word(r->d[3], 0x0003u);           /* 0x09BCAA move.w #$3, d3 */
    push_long(m, r, 0x0009BCB4u);                   /* 0x09BCAE jsr $9a876.l */
    if ((rc = helper_09A876(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09BCB4 rts */
    return 0;
}

int Pb_09BC08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t d1w;
    int rc;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09BC08 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009BC12u);                   /* 0x09BC0C jsr $9a862.l */
    if ((rc = helper_09A862(m, r)) < 0) {
        return rc;
    }
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x09BC12 move.w d0, d2 */

    push_long(m, r, 0x0009BC18u);                   /* 0x09BC14 bsr.w $9bc9a */
    if ((rc = sub_09BC9A(m, r)) < 0) {
        return rc;
    }

    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + 0x00002000u); /* 0x09BC18 addi.l #$2000, $14(a4) */
    d0 = rd32(m, a4 + 0x14u);                       /* 0x09BC20 move.l $14(a4), d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09BC24 add.l d0, $c(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09BC28 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009BC32u);                   /* 0x09BC2C jsr $9a806.l */
    if ((rc = helper_09A806(m, r)) < 0) {
        return rc;
    }

    d1w = (uint16_t)r->d[1];
    if ((int16_t)d1w > (int16_t)rd16(m, a4 + 0x0Cu)) { /* 0x09BC32..0x09BC36 cmp.w $c(a4), d1 ; bgt.b $9bc00 */
        wr32(m, r->a[6], 0x0009BC08u);              /* state-rearm thunk at 9bc00 */
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, 0x0020u);                       /* 0x09BC38 move.w #$20, -(a7) */
    push_long(m, r, 0x0009BC42u);                   /* 0x09BC3C jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09BC42 lea.l $2(a7), a7 */

    wr16(m, a4 + 0x0Cu, d1w);                       /* 0x09BC46 move.w d1, $c(a4) */
    wr32(m, r->a[6], 0x0009BC52u);                  /* 0x09BC4A move.l #$9bc52, (a6) */
    r->a[7] += 4u;                                  /* 0x09BC50 rts */
    return 0;
}
