/* ROM 0x0ACB9A: item state 0x13: drop vertically by 2.0 px/frame until Y >= 0xD5,
 * then play sound 0x6F (via 0x0F42E6 unless muted) and transition to state 0x14
 * with timer 0x14A, count 0x0F, and step -8. */
#include "bb_auto.h"

int Bb_0ACB9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if ((int16_t)rd16(m, a4 + 0x0Au) < 0x00D5) {         /* 0x0ACB9A cmpi.w #$d5,$a(a4) ; bge */
        wr32(m, a4 + 0x0Au, rd32(m, a4 + 0x0Au) + 0x00020000u); /* 0x0ACBA2 */
        r->a[7] += 4u;                                   /* 0x0ACBAA rts */
        return 0;
    }
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {                    /* 0x0ACBAC..0x0ACBCC (0x6F != 0x8B) */
        wr16(m, a5 - 0x32B4u, 0x006Fu);                  /* 0x0ACBCE */
        push_word(m, r, 0x006Fu);                        /* 0x0ACBD4 */
        push_long(m, r, 0x000ACBDEu);                    /* 0x0ACBD8 jsr 0x0F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0ACBDE */
    }
    wr16(m, a4 + 0x26u, 0x014Au);                        /* 0x0ACBE0 */
    wr16(m, a4 + 0x2Cu, 0x000Fu);                        /* 0x0ACBE6 */
    wr16(m, a4 + 0x2Eu, 0xFFF8u);                        /* 0x0ACBEC */
    wr8(m, a4 + 0x24u, 0x14u);                           /* 0x0ACBF2 */
    r->a[7] += 4u;                                       /* 0x0ACBF8 rts */
    return 0;
}
