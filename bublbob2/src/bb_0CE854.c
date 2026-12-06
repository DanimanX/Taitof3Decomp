/* ROM 0x0CE854: steer boss (A6) toward (0xA0, 0xA0) at speed 0x10 using
 * 0x0BDC16/0x0BDD3E; once within 5 px on both axes, snap to (0xA0, 0xA0),
 * clear A6+0x70, and advance A6+0x6C.
 * Fixed: 0x0CE878..82 now sets D0 = angle (used by the 0x0BDD3E frame).
 */
#include "bb_auto.h"

int Bb_0CE854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t ang, w;
    uint32_t dx, dy;

    r->a[7] -= 4u; wr32(m, r->a[7], 0x00A00000u); /* 0x0CE854 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0x00A00000u); /* 0x0CE85A */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 6u)); /* 0x0CE860 */
    r->a[7] -= 4u; wr32(m, r->a[7], rd32(m, a6 + 0x0Au)); /* 0x0CE864 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);          /* 0x0CE868 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);          /* 0x0CE86C */
    push_long(m, r, 0x000CE878u);                 /* 0x0CE872 jsr $bdc16.l */
    Bb_0BDC16(m, r);
    ang = (uint16_t)((rd16(m, r->a[7] + 4u) >> 8) & 0x00FFu); /* 0x0CE878..0x0CE882 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ang;      /* 0x0CE878-0x0CE882 move.w $4(a7),d0 ; lsr.w #8 ; andi.w #$ff */
    r->a[7] += 0x16u;                             /* 0x0CE87C adda.w #$16,a7 */

    r->a[7] -= 2u; wr16(m, r->a[7], ang);         /* 0x0CE886 */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0010u);     /* 0x0CE888 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);          /* 0x0CE88C */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);          /* 0x0CE892 */
    push_long(m, r, 0x000CE89Eu);                 /* 0x0CE898 jsr $bdd3e.l */
    Bb_0BDD3E(m, r);
    dx = rd32(m, r->a[7] + 4u);                   /* 0x0CE89E */
    dy = rd32(m, r->a[7]);                        /* 0x0CE8A2 */
    r->a[7] += 0x0Cu;                             /* 0x0CE8A4 */
    r->d[0] = dx;
    r->d[1] = dy;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + dx);      /* 0x0CE8A8 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + dy); /* 0x0CE8AC */

    w = (uint16_t)(rd16(m, a6 + 6u) - 0x00A0u);   /* 0x0CE8B0..0x0CE8BA */
    if (w & 0x8000u)
        w = (uint16_t)(0u - w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((int16_t)w <= 5) {                        /* 0x0CE8BC cmpi.w #$5,d0 ; bgt */
        w = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x00A0u); /* 0x0CE8C2..0x0CE8CC */
        if (w & 0x8000u)
            w = (uint16_t)(0u - w);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        if ((int16_t)w <= 5) {                    /* 0x0CE8CE cmpi.w #$5,d0 ; bgt */
            wr16(m, a6 + 6u, 0x00A0u);            /* 0x0CE8D4 */
            wr16(m, a6 + 0x0Au, 0x00A0u);         /* 0x0CE8DA */
            wr8(m, a6 + 0x70u, 0u);               /* 0x0CE8E0 */
            wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0CE8E4 */
        }
    }
    r->a[7] += 4u;                                /* 0x0CE8E8 rts */
    return 0;
}
