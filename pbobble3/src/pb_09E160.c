/* ROM 0x09E160: tick anim and draw sprite for object A4 with priority 0xB via $9A876, decrement timer A4+0x28 until < 0 then set A5-0x3F6 = 3 and switch state (A6) to $9E19A. */
#include "pb_auto.h"

/* Local helper for $9A876 (already validated in pb_09C9C2.c, not counted here). */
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

int Pb_09E160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t timer;
    int rc;

    push_long(m, r, a4);                            /* 0x09E160 move.l a4, -(a7) */
    push_long(m, r, 0x0009E168u);                   /* 0x09E162 jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09E168 addq.w #$4, a7 */

    r->a[0] = a4;                                   /* 0x09E16A movea.l a4, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09E16C move.w $30fa(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 8u));  /* 0x09E170 move.w $8(a4), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0Cu));/* 0x09E174 move.w $c(a4), d2 */
    r->d[3] = set_word(r->d[3], 0x000Bu);           /* 0x09E178 move.w #$b, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x22u));/* 0x09E17C move.w $22(a4), d4 */
    push_long(m, r, 0x0009E186u);                   /* 0x09E180 jsr $9a876.l */
    if ((rc = helper_09A876(m, r)) < 0) {
        return rc;
    }

    timer = (uint16_t)(rd16(m, a4 + 0x28u) - 1u);   /* 0x09E186 subq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, timer);
    if ((int16_t)timer >= 0) {                      /* 0x09E18A bpl.b $9e158 */
        /* Tail at $9e158: keep state pointer (A6) at $9e160 and return. */
        wr32(m, r->a[6], 0x0009E160u);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x03F6u, 0x0003u);                 /* 0x09E18C move.w #$3, -$3f6(a5) */
    wr32(m, r->a[6], 0x0009E19Au);                  /* 0x09E192 move.l #$9e19a, (a6) */
    r->a[7] += 4u;                                  /* 0x09E198 rts */
    return 0;
}
