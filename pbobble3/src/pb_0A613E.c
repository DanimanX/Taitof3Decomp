/* ROM 0x0A613E: initialize 3 sprite overlay slots at 0x41CF70 (stride 0x10) from ROM tables 0x0A619A and 0x0A61B2. */
#include "pb_auto.h"

int Pb_0A613E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041CF70u;                      /* 0x0A613E lea.l $41cf70.l, a0 */
    uint32_t a1 = 0x000A619Au;                      /* 0x0A6144 lea.l $a619a.l, a1 */
    uint16_t d0w = 2u;                              /* 0x0A614A move.w #$2, d0 */
    uint16_t d1w = (uint16_t)r->d[1];

    for (;;) {
        wr16(m, a0 + 0u, 0u);                       /* 0x0A614E clr.w (a0) */
        wr16(m, a0 + 2u, rd16(m, a1));              /* 0x0A6150 move.w (a1)+, $2(a0) */
        a1 += 2u;
        wr16(m, a0 + 12u, rd16(m, a1));             /* 0x0A6154 move.w (a1)+, $c(a0) */
        a1 += 2u;
        wr16(m, a0 + 14u, rd16(m, a1));             /* 0x0A6158 move.w (a1)+, $e(a0) */
        a1 += 2u;
        wr8(m, a0 + 8u, 0u);                        /* 0x0A615C move.b #$0, $8(a0) */
        wr8(m, a0 + 9u, 0u);                        /* 0x0A6162 move.b #$0, $9(a0) */
        wr16(m, a0 + 10u, 0xFFFFu);                 /* 0x0A6168 move.w #$ffff, $a(a0) */

        d1w = rd16(m, a1);                          /* 0x0A616E move.w (a1)+, d1 */
        a1 += 2u;
        if (d1w == 2u) {                            /* 0x0A6170..0x0A6174 cmpi.w #$2, d1 ; bne */
            if ((rd8(m, 0x0041F83Cu) & 0x10u) == 0u) { /* 0x0A6176..0x0A617E btst #4,$41f83c ; bne */
                d1w = (uint16_t)(d1w + 1u);         /* 0x0A6180 addi.w #$1, d1 */
            }
        }
        /* 0x0A6184 move.l $a61b2(pc, d1.w*4), $4(a0) */
        wr32(m, a0 + 4u, rd32(m, (uint32_t)(0x000A61B2 + (int32_t)(int16_t)d1w * 4)));
        a0 += 0x10u;                                /* 0x0A618E adda.l #$10, a0 */

        d0w = (uint16_t)(d0w - 1u);                 /* 0x0A6194 dbra d0, $a614e */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0A6198 rts */
    return 0;
}
