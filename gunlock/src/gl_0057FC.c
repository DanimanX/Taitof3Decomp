/* ROM 0x0057FC: Clamp each nibble of palette brightness word (0x4000D6 or 0x4000EA) to [7, 15] after adding D2.w */
#include "gl_auto.h"

int Gl_0057FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], rd16(m, a5 - 0x7F2Au)); /* 0x0057FC move.w -$7f2a(a5), d0 */
    uint32_t d1 = r->d[1];
    uint16_t d2_w = (uint16_t)r->d[2];
    int i;

    if ((rd8(m, a5 - 0x7F14u) & 0x80u) != 0u) {             /* 0x005800..0x005804 tst.b -$7f14(a5); bpl */
        d0 = set_word(d0, rd16(m, a5 - 0x7F16u));           /* 0x005806 move.w -$7f16(a5), d0 */
    }

    for (i = 0; i < 4; i++) {                               /* 0x00580A..0x00582E moveq #3,d3 .. dbra d3 */
        uint16_t nib = (uint16_t)(d0 & 0x000Fu);            /* 0x00580C..0x00580E move.w d0,d1; andi.w #$f,d1 */
        if (nib < 7u) {                                     /* 0x005812..0x005816 cmpi.w #$7,d1; bcc */
            d1 = 7u;                                        /* 0x005818 moveq #$7, d1 */
            nib = 7u;
        } else {
            d1 = set_word(d1, nib);
        }
        nib = (uint16_t)(nib + d2_w);                       /* 0x00581A add.w d2, d1 */
        if (nib > 0x000Fu) {                                /* 0x00581C..0x005820 cmpi.w #$f,d1; bls */
            nib = 0x000Fu;                                  /* 0x005822 move.w #$f, d1 */
        }
        d1 = set_word(d1, nib);
        {
            uint16_t w = (uint16_t)(((uint16_t)d0 & 0xFFF0u) | nib); /* 0x005826..0x00582A andi.w #$fff0,d0; or.w d1,d0 */
            w = (uint16_t)((w << 4) | (w >> 12));           /* 0x00582C rol.w #$4, d0 */
            d0 = set_word(d0, w);
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = 0x0000FFFFu;                                  /* 0x00582E dbra finishes with d3.w = 0xFFFF */
    r->a[7] += 4u;                                          /* 0x005832 rts */
    return 0;
}
