/* ROM 0x09E744: wait for A5-0x3F6 >= 2, then initialize character jump sprite/position/palette at A4 and advance (A6) to $9E790. */
#include "pb_auto.h"

/* partial 0x09A806: compute transition sprite screen position (D0.w, D1.w) for player index D0.w. */
static int sub_09A806(const f3mem_t *m, f3regs_t *r)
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

/* partial 0x09A862: look up sprite palette/priority word from ROM 0x09A8F0[D0.w]. */
static int sub_09A862(const f3mem_t *m, f3regs_t *r)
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

int Pb_09E744(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    int rc;

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 2) {       /* 0x09E744 cmpi.w #$2, -$3f6(a5) ; 0x09E74A blt.b $9e73c */
        wr32(m, r->a[6], 0x0009E744u);              /* 0x09E73C move.l #$9e744, (a6) */
        r->a[7] += 4u;                              /* 0x09E742 rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09E74C move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009E756u);                   /* 0x09E750 jsr $9a83e.l */
    if ((rc = Pb_09A83E(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, a4);                            /* 0x09E756 move.l a4, -(a7) */
    push_long(m, r, r->d[0]);                       /* 0x09E758 move.l d0, -(a7) */
    push_long(m, r, 0x0009E760u);                   /* 0x09E75A jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09E760 addq.w #$8, a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09E762 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009E76Cu);                   /* 0x09E766 jsr $9a806.l */
    if ((rc = sub_09A806(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 8u, (uint16_t)r->d[0]);            /* 0x09E76C move.w d0, $8(a4) */
    wr16(m, a4 + 0x28u, (uint16_t)r->d[1]);         /* 0x09E770 move.w d1, $28(a4) */
    wr16(m, a4 + 0x0Cu, 0x0190u);                   /* 0x09E774 move.w #$190, $c(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09E77A move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009E784u);                   /* 0x09E77E jsr $9a862.l */
    if ((rc = sub_09A862(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 0x22u, (uint16_t)r->d[0]);         /* 0x09E784 move.w d0, $22(a4) */
    wr32(m, r->a[6], 0x0009E790u);                  /* 0x09E788 move.l #$9e790, (a6) */
    r->a[7] += 4u;                                  /* 0x09E78E rts */
    return 0;
}
