/* ROM 0x09E10C: tick anim and draw sprite for object A4, move Y up by 4 until <= +0x28 then play SFX 0x52 and switch state (A6) to $9e160. */
#include "pb_auto.h"

/* Helper $9a876: decode sprite descriptor from A0+4->+4 and queue via Pb_08A5E2. */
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

int Pb_09E10C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t y, target, d0w;
    int rc;

    push_long(m, r, a4);                            /* 0x09E10C move.l a4, -(a7) */
    push_long(m, r, 0x0009E114u);                   /* 0x09E10E jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09E114 addq.w #$4, a7 */

    r->a[0] = a4;                                   /* 0x09E116 movea.l a4, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09E118 move.w $30fa(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 8u));  /* 0x09E11C move.w $8(a4), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0Cu));/* 0x09E120 move.w $c(a4), d2 */
    r->d[3] = set_word(r->d[3], 0x000Bu);           /* 0x09E124 move.w #$b, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x22u));/* 0x09E128 move.w $22(a4), d4 */
    push_long(m, r, 0x0009E132u);                   /* 0x09E12C jsr $9a876.l */
    if ((rc = helper_09A876(m, r)) < 0) {
        return rc;
    }

    y = (uint16_t)(rd16(m, a4 + 0x0Cu) - 4u);       /* 0x09E132 subq.w #$4, $c(a4) */
    wr16(m, a4 + 0x0Cu, y);
    target = rd16(m, a4 + 0x28u);                   /* 0x09E136 move.w $28(a4), d0 */
    d0w = target;
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < (int16_t)y) {                /* 0x09E13A..0x09E13E cmp.w $c(a4), d0 ; blt.b $9e104 */
        /* Tail at $9e104: keep state pointer at 0x0009E10Cu and return. */
        wr32(m, r->a[6], 0x0009E10Cu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a4 + 0x0Cu, d0w);                       /* 0x09E140 move.w d0, $c(a4) */
    push_word(m, r, 0x0052u);                       /* 0x09E144 move.w #$52, -(a7) */
    push_long(m, r, 0x0009E14Eu);                   /* 0x09E148 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09E14E lea.l $2(a7), a7 */
    wr16(m, a4 + 0x28u, 0x003Bu);                   /* 0x09E152 move.w #$3b, $28(a4) */
    wr32(m, r->a[6], 0x0009E160u);                  /* 0x09E158 move.l #$9e160, (a6) */
    r->a[7] += 4u;                                  /* 0x09E15E rts */
    return 0;
}
