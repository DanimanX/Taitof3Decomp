/* ROM 0x13807A: while the sprite queue A5+0x1CF0 still has room, push four
 * 18-byte sprite records (tile long, 0, 0, y, x, 0x80, 0, 0) at the queue
 * pointer A5+0x1D00, walking x/y from A4+0x14/0x18 minus A4+0x8/0xC. The two
 * tile longs come from the ROM pairs at 0x138166+2*(A4+0x26 & 2) and
 * 0x13816E+2*(A4+0x26 & 2); the third and fourth are fixed.
 * Bails out at once when A5+0x34FE is set. */
#include "ea_auto.h"

/* One 18-byte record, pushed downwards from the queue pointer. */
static void push_rec(const f3mem_t *m, uint32_t a5, uint16_t x, uint16_t y,
                     uint32_t tile)
{
    uint32_t a0 = rd32(m, a5 + 0x1D00u);

    a0 -= 2u; wr16(m, a0, 0u);            /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);            /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0080u);       /* move.w #$80,-(a0) */
    a0 -= 2u; wr16(m, a0, y);             /* move.w d1,-(a0) */
    a0 -= 2u; wr16(m, a0, x);             /* move.w d0,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);            /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);            /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, tile);          /* move.l #tile,-(a0) */
    wr16(m, a5 + 0x1CF0u,                /* subq.w #$1,$1cf0(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);            /* move.l a0,$1d00(a5) */
}

int Ea_13807A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    /* 0x13807A tst.w $34fe(a5) ; 0x13807E beq.w $138084 ; 0x138082 rts */
    if (rd16(m, a5 + 0x34FEu) != 0u) {
        r->a[7] = sp0 + 4u;
        return 0;
    }

    a1 = 0x00138166u;                     /* 0x138084 lea.l $138166(pc),a1 */
    a2 = 0x0013816Eu;                     /* 0x138088 lea.l $13816e(pc),a2 */
    d0 = set_word(d0, (uint16_t)(rd16(m, r->a[4] + 0x0014u)
                                 - rd16(m, r->a[4] + 0x0008u))); /* 0x13808C..0x138094 */
    d1 = set_word(d1, (uint16_t)(rd16(m, r->a[4] + 0x0018u)
                                 - rd16(m, r->a[4] + 0x000Cu))); /* 0x138090..0x138098 */
    d2 = set_word(d2, (uint16_t)(rd16(m, r->a[4] + 0x0026u) & 0x0002u)); /* 0x13809C */
    a1 += (uint32_t)(int16_t)(uint16_t)d2 * 2u;  /* 0x1380A4 lea.l (a1,d2.w*2),a1 */
    a2 += (uint32_t)(int16_t)(uint16_t)d2 * 2u;  /* 0x1380A8 lea.l (a2,d2.w*2),a2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x00B0u)); /* 0x1380AC */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0008u)); /* 0x1380B0 */

    /* 0x1380B4..0x1380D4: first record, tile from (a2) */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        push_rec(m, a5, (uint16_t)d0, (uint16_t)d1, rd32(m, a2));
        a0 = rd32(m, a5 + 0x1D00u);
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0xFF10u)); /* 0x1380D8 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0xFFF8u)); /* 0x1380DC */

    /* 0x1380E0..0x138100: second record, tile from (a1) */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        push_rec(m, a5, (uint16_t)d0, (uint16_t)d1, rd32(m, a1));
        a0 = rd32(m, a5 + 0x1D00u);
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0070u)); /* 0x138104 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x0020u)); /* 0x138108 */

    /* 0x13810C..0x138130: third record, fixed tile 0x4223A */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        push_rec(m, a5, (uint16_t)d0, (uint16_t)d1, 0x0004223Au);
        a0 = rd32(m, a5 + 0x1D00u);
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0xFFD0u)); /* 0x138134 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0xFFE0u)); /* 0x138138 */

    /* 0x13813C..0x138160: fourth record, fixed tile 0x41EAA */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        push_rec(m, a5, (uint16_t)d0, (uint16_t)d1, 0x00041EAAu);
        a0 = rd32(m, a5 + 0x1D00u);
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
    r->a[7] = sp0 + 4u;                   /* 0x138164 rts */
    return 0;
}
