/* ROM 0x0678CE: compute 8-bit angle (0..255) from signed (dx=D0.w, dy=D1.w) via 0x1FBE6 octant table. */
#include "pb_auto.h"

int Pb_0678CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a0;
    uint16_t d0w, d1w, d2w, d3w, val, ofs;

    r->a[7] = save_sp;                              /* 0x0678CE movem.l d1-d3/a0, -(a7) */
    wr32(m, save_sp + 0u, d1);
    wr32(m, save_sp + 4u, d2);
    wr32(m, save_sp + 8u, r->d[3]);
    wr32(m, save_sp + 12u, r->a[0]);

    a0 = 0x0001FBE6u;                               /* 0x0678D2 lea.l $1fbe6.l, a0 */
    d2w = 0u;                                       /* 0x0678D8 clr.w d2 */

    d0w = (uint16_t)d0;
    if ((int16_t)d0w < 0) {                         /* 0x0678DA..0x0678DC tst.w d0 ; bpl.w $678e6 */
        d2w |= 2u;                                  /* 0x0678E0 bset #1, d2 */
        d0w = (uint16_t)(-(int16_t)d0w);            /* 0x0678E4 neg.w d0 */
        d0 = set_word(d0, d0w);
    }

    d1w = (uint16_t)d1;
    if ((int16_t)d1w < 0) {                         /* 0x0678E6..0x0678E8 tst.w d1 ; bpl.w $678f2 */
        d2w |= 4u;                                  /* 0x0678EC bset #2, d2 */
        d1w = (uint16_t)(-(int16_t)d1w);            /* 0x0678F0 neg.w d1 */
        d1 = set_word(d1, d1w);
    }

    val = ((int16_t)d1w > (int16_t)d0w) ? d1w : d0w; /* 0x0678F2..0x067900 cmp.w d0, d1 ; bgt.w $67900 */
    d3w = 16u;                                      /* bfffo dX{16:16}, d3 */
    if (val == 0u) {
        d3w = 32u;
    } else {
        while ((val & 0x8000u) == 0u) {
            val <<= 1;
            d3w++;
        }
    }

    d3w = (uint16_t)(d3w - 0x001Au);                /* 0x067904 subi.w #$1a, d3 */
    if ((int16_t)d3w < 0) {                         /* 0x067908 bpl.w $67912 */
        d3w = (uint16_t)(-(int16_t)d3w);            /* 0x06790C neg.w d3 */
        d0w >>= (d3w & 63u);                        /* 0x06790E lsr.w d3, d0 */
        d1w >>= (d3w & 63u);                        /* 0x067910 lsr.w d3, d1 */
        d0 = set_word(d0, d0w);
        d1 = set_word(d1, d1w);
    }

    if (d2w != 0u && d2w != 6u) {                   /* 0x067912..0x06791C tst.w d2 ; beq ; cmpi.w #6, d2 ; beq */
        uint32_t tmp = d0;                          /* 0x067920 exg.l d1, d0 */
        d0 = d1;
        d1 = tmp;
        d0w = (uint16_t)d0;
        d1w = (uint16_t)d1;
    }

    d1w = (uint16_t)(d1w << 6);                     /* 0x067922 lsl.w #6, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x067924 adda.w d1, a0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x067926 move.b (a0, d0.w), d0 */

    ofs = rd16(m, 0x0006793Eu + (uint32_t)(int32_t)(int16_t)d2w); /* 0x06792A..0x067930 lea $6793e(pc), a0 ; add.w (a0, d2.w), d0 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 + ofs) & 0x00FFu)); /* 0x067934 andi.w #$ff, d0 */

    r->d[0] = d0;
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x067938 movem.l (a7)+, d1-d3/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[3] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x06793C rts */
    return 0;
}
