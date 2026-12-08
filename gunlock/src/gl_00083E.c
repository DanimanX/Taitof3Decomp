/* ROM 0x00083E: initialise the two tile layers' control blocks at 0x600000 and
 * 0x608000 (mode word depends on the flag byte at 0x4022AF) and point the
 * layer-0 pointer at 0x608000. */
#include "gl_auto.h"

int Gl_00083E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd8(m, a5 - 0x5D51u) == 0u) {           /* 0x00083E tst.b -$5d51(a5) */
        r->d[0] = set_word(r->d[0], 0x100u);    /* 0x000844 move.w #$100,d0 */
        r->d[1] = set_word(r->d[1], 0x101u);    /* 0x000848 move.w #$101,d1 */
        r->d[6] = set_word(r->d[6], 0xA0CEu);   /* 0x00084C move.w #$a0ce,d6 */
        r->d[7] = set_word(r->d[7], 0x8Fu);     /* 0x000850 move.w #$8f,d7 */
        /* 0x000854 bra.s $866 */
    } else {                                    /* 0x000842 bne.s $856 */
        r->d[0] = set_word(r->d[0], 0x2100u);   /* 0x000856 move.w #$2100,d0 */
        r->d[1] = set_word(r->d[1], 0x2101u);   /* 0x00085A move.w #$2101,d1 */
        r->d[6] = set_word(r->d[6], 0xA132u);   /* 0x00085E move.w #$a132,d6 */
        r->d[7] = set_word(r->d[7], 0x71u);     /* 0x000862 move.w #$71,d7 */
    }

    a0 = 0x600000u;                             /* 0x000866 lea $600000.l,a0 */
    wr16(m, a0 + 0x06u, 0x8000u);               /* 0x00086C */
    wr16(m, a0 + 0x0Au, (uint16_t)r->d[0]);     /* 0x000872 */
    wr16(m, a0 + 0x02u, 0xFFFFu);               /* 0x000876 */
    wr16(m, a0 + 0x04u, 0x07FFu);               /* 0x00087C */
    wr16(m, a0 + 0x14u, (uint16_t)r->d[6]);     /* 0x000882 */
    wr16(m, a0 + 0x16u, (uint16_t)r->d[7]);     /* 0x000886 */
    wr16(m, a0 + 0x24u, 0x5000u);               /* 0x00088A */
    wr16(m, a0 + 0x26u, 0u);                    /* 0x000890 */

    a0 = 0x608000u;                             /* 0x000894 lea $608000.l,a0 */
    wr16(m, a0 + 0x06u, 0x8000u);               /* 0x00089A */
    wr16(m, a0 + 0x0Au, (uint16_t)r->d[1]);     /* 0x0008A0 */
    wr16(m, a0 + 0x02u, 0xFFFFu);               /* 0x0008A4 */
    wr16(m, a0 + 0x04u, 0x07FFu);               /* 0x0008AA */
    wr16(m, a0 + 0x14u, (uint16_t)r->d[6]);     /* 0x0008B0 */
    wr16(m, a0 + 0x16u, (uint16_t)r->d[7]);     /* 0x0008B4 */
    wr16(m, a0 + 0x24u, 0x5000u);               /* 0x0008B8 */
    wr16(m, a0 + 0x26u, 0u);                    /* 0x0008BE */

    r->a[0] = a0;                               /* 0x000894 lea leaves a0 = $608000 */
    wr8(m, a5 - 0x7FF4u, 0u);                   /* 0x0008C2 sf.b -$7ff4(a5) */
    wr8(m, a5 - 0x7FF3u, 1u);                   /* 0x0008C6 move.b #$1,-$7ff3(a5) */
    wr32(m, a5 - 0x7FF8u, 0x608000u);           /* 0x0008CC move.l #$608000,-$7ff8(a5) */
    r->a[7] += 4u;                              /* 0x0008D4 rts */
    return 0;
}
