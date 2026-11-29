/* ROM 0x142BCC: emit the four sprite records of one object frame. It bails out
 * unless A5+0x34FE is clear, takes the object position A4+0x1E/0x22 relative to
 * the camera A5+0x1BC4/0x1BC6, and pushes records into the two sprite rings
 * (A5+0x1CF0 cursor in A5+0x1D00, A5+0x1CF4 cursor in A5+0x1D08): the mirrored
 * upper pair 0x24 (table 0x142CCC indexed by A4+0x30 bit 0), the lower pair 0x24
 * (table 0x142CD4), the 0x2A marker at +0x90/+0x20 (0x4366E) and the 0x24
 * marker (0x41EAA). */
#include "ea_auto.h"

/* Push one 18-byte sprite record (0, 1, id, y, x, 0, 0, tag.l) in front of
 * the ring cursor, charge one slot and return the new cursor (the ROM leaves
 * A0 there). */
static uint32_t s_sprite(const f3mem_t *m, uint32_t a5, uint32_t ring, uint32_t count,
                     uint16_t id, uint16_t x, uint16_t y, uint32_t tag)
{
    uint32_t a0 = rd32(m, a5 + ring);

    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0001u);                  /* move.w #$1,-(a0) */
    a0 -= 2u; wr16(m, a0, id);                       /* move.w #id,-(a0) */
    a0 -= 2u; wr16(m, a0, y);                        /* move.w d3,-(a0) */
    a0 -= 2u; wr16(m, a0, x);                        /* move.w d2,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, tag);                      /* move.l #tag,-(a0) */
    wr16(m, a5 + count, (uint16_t)(rd16(m, a5 + count) - 1u));
    wr32(m, a5 + ring, a0);
    return a0;
}

int Ea_142BCC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0];

    if (rd16(m, a5 + 0x34FEu) != 0u)                 /* 0x142BCC tst.w/beq */
        goto done;                                   /* 0x142BD4 rts */

    d0 = set_word(d0, rd16(m, a4 + 0x001Eu));        /* 0x142BD6 */
    d1 = set_word(d1, rd16(m, a4 + 0x0022u));        /* 0x142BDA */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x142BDE */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u))); /* 0x142BE2 */

    /* 0x142BE6..0x142C22: upper mirrored pair */
    d2 = set_word(d2, (uint16_t)d0);                 /* 0x142BE6 move.w d0,d2 */
    d3 = set_word(d3, (uint16_t)d1);                 /* 0x142BE8 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x20u)); /* 0x142BEA */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x00u)); /* 0x142BEE */
    d4 = set_word(d4, rd16(m, a4 + 0x0030u));        /* 0x142BF2 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 & 1u)); /* 0x142BF6 andi.w #$1 */
    if (rd16(m, a5 + 0x1CF0u) != 0u)                 /* 0x142BFA tst.w/beq */
        a0 = s_sprite(m, a5, 0x1D00u, 0x1CF0u, 0x0024u, (uint16_t)d2, (uint16_t)d3,
                      rd32(m, 0x00142CCCu + 4u * (uint16_t)d4)); /* 0x142C16 */

    /* 0x142C26..0x142C62: lower pair */
    d2 = set_word(d2, (uint16_t)d0);                 /* 0x142C26 */
    d3 = set_word(d3, (uint16_t)d1);                 /* 0x142C28 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x00u)); /* 0x142C2A */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x08u)); /* 0x142C2E */
    d4 = set_word(d4, rd16(m, a4 + 0x0030u));        /* 0x142C32 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 & 1u)); /* 0x142C36 */
    if (rd16(m, a5 + 0x1CF0u) != 0u)                 /* 0x142C3A */
        a0 = s_sprite(m, a5, 0x1D00u, 0x1CF0u, 0x0024u, (uint16_t)d2, (uint16_t)d3,
                      rd32(m, 0x00142CD4u + 4u * (uint16_t)d4)); /* 0x142C56 */

    /* 0x142C66..0x142C98: the 0x2A marker */
    d2 = set_word(d2, (uint16_t)d0);                 /* 0x142C66 */
    d3 = set_word(d3, (uint16_t)d1);                 /* 0x142C68 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x90u)); /* 0x142C6A */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x20u)); /* 0x142C6E */
    if (rd16(m, a5 + 0x1CF0u) != 0u)                 /* 0x142C72 */
        a0 = s_sprite(m, a5, 0x1D00u, 0x1CF0u, 0x002Au, (uint16_t)d2, (uint16_t)d3,
                      0x0004366Eu);                  /* 0x142C8E */

    /* 0x142C9C..0x142CC6: the second ring */
    d2 = set_word(d2, (uint16_t)d0);                 /* 0x142C9C */
    d3 = set_word(d3, (uint16_t)d1);                 /* 0x142C9E */
    if (rd16(m, a5 + 0x1CF4u) != 0u)                 /* 0x142CA0 */
        a0 = s_sprite(m, a5, 0x1D08u, 0x1CF4u, 0x0024u, (uint16_t)d2, (uint16_t)d3,
                      0x00041EAAu);                  /* 0x142CBC */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;                                    /* 0x142CCA: A0 = the last ring cursor */
    r->a[7] = sp + 4u;                               /* rts */
    return 0;
}
