/* ROM 0x0B4D9C: count active bubble colors (1..8) and special types (0x24, 0x21) in grid A4 into 0x41CDB0 and A0+0x8E/0x8F, returning distinct color count in D0.b. */
#include "pb_auto.h"

int Pb_0B4D9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t a1, a2;
    uint16_t d0w;
    uint8_t count = 0u;

    r->a[7] = sp - 12u;                                 /* 0x0B4D9C movem.l d1/a1-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    wr8(m, a0 + 0x8Eu, 0u);                             /* 0x0B4DA0 clr.b $8e(a0) */
    wr8(m, a0 + 0x8Fu, 0u);                             /* 0x0B4DA4 clr.b $8f(a0) */
    a1 = 0x0041CDB0u;                                   /* 0x0B4DA8 lea.l $41cdb0, a1 */
    wr32(m, a1 + 0u, 0u);                               /* 0x0B4DAE clr.l (a1) */
    wr32(m, a1 + 4u, 0u);                               /* 0x0B4DB0 clr.l $4(a1) */
    a2 = r->a[4];                                       /* 0x0B4DB4 movea.l a4, a2 */
    d0w = rd16(m, 0x0041F788u);                         /* 0x0B4DB6 move.w $41f788, d0 */

    do {                                                /* 0x0B4DBC..0x0B4DFC */
        if ((rd8(m, a2) & 0x80u) != 0u) {               /* 0x0B4DBC btst.b #7, (a2) */
            uint8_t d1b = rd8(m, a2 + 2u);              /* 0x0B4DC2 move.b $2(a2), d1 */
            if (d1b != 0u) {                            /* 0x0B4DC6..0x0B4DC8 */
                if (d1b < 9u) {                         /* 0x0B4DCA..0x0B4DCE */
                    uint16_t idx = (uint16_t)(int16_t)(int8_t)(d1b - 1u); /* 0x0B4DD0..0x0B4DD2 */
                    wr8(m, a1 + idx, (uint8_t)(rd8(m, a1 + idx) + 1u)); /* 0x0B4DD4 */
                } else if (d1b == 0x24u) {              /* 0x0B4DDC..0x0B4DE0 */
                    wr8(m, a0 + 0x8Eu, (uint8_t)(rd8(m, a0 + 0x8Eu) + 1u)); /* 0x0B4DE2 */
                } else if (d1b == 0x21u) {              /* 0x0B4DEA..0x0B4DEE */
                    wr8(m, a0 + 0x8Fu, (uint8_t)(rd8(m, a0 + 0x8Fu) + 1u)); /* 0x0B4DF0 */
                }
            }
        }
        a2 += 0x10u;                                    /* 0x0B4DF6 adda.l #$10, a2 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0B4DFC dbra d0, $b4dbc */
    } while (d0w != 0xFFFFu);

    for (uint16_t i = 0u; i < 8u; i++) {                /* 0x0B4E00..0x0B4E12 */
        if (rd8(m, a1 + i) != 0u) {
            count++;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFF00u | count;

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x0B4E16 movem.l (a7)+, d1/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x0B4E1A rts */
    return 0;
}
