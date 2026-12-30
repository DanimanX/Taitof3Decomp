/* ROM 0x064F34: reset sprite RAM via Pb_06507E, configure sprite control/clipping headers for both banks, and call 0x065186. */
#include "pb_auto.h"

/* ROM 0x065186: clamp sprite cursor A5+0x1DE8 to 0x3FF0, terminate previous bank list, and set up new bank sentinel. */
static int sub_065186(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x1DE8u) & 0x7FF0u); /* 0x065186..0x06518A */
    uint32_t d0;
    uint32_t a0;
    uint32_t a1;

    if (d0w > 0x3FF0u) {                            /* 0x06518E..0x065192 cmpi.w #$3ff0, d0 ; bls.w $651a2 */
        wr16(m, a5 + 0x1DE8u, (uint16_t)((rd16(m, a5 + 0x1DE8u) & 0x8000u) | 0x3FF0u)); /* 0x065196 (no capture reaches it yet, not counted) */
    }

    d0 = (rd32(m, a5 + 0x1DE6u) >> 15) & 1u;        /* 0x0651A2 bfextu $1de6(a5){16:1}, d0 */
    a0 = a5 + 0x1DEAu + (uint32_t)((int32_t)(int16_t)d0 * 4); /* 0x0651A8 lea.l $1dea(a5, d0.w * 4), a0 */
    a1 = rd32(m, a0);                               /* 0x0651AE movea.l (a0), a1 */
    wr16(m, a1 + 0x0Cu, 0u);                        /* 0x0651B0 clr.w $c(a1) */

    a1 = rd32(m, a5 + 0x1DE6u);                     /* 0x0651B4 movea.l $1de6(a5), a1 */
    wr32(m, a0, a1);                                /* 0x0651B8 move.l a1, (a0) */
    wr16(m, a1, 0u);                                /* 0x0651BA clr.w (a1) */

    d0w = (uint16_t)(((uint16_t)d0 >> 5) | ((uint16_t)d0 << 11)); /* 0x0651BC ror.w #$5, d0 */
    d0w |= 0x83FFu;                                 /* 0x0651BE ori.w #$83ff, d0 */
    wr16(m, a1 + 0x0Cu, d0w);                       /* 0x0651C2 move.w d0, $c(a1) */

    d0 = (rd32(m, a5 + 0x1DE6u) & 0xFFFF8000u) | 0x00003FF0u; /* 0x0651C6..0x0651D0 */
    a1 = d0;                                        /* 0x0651D4 movea.l d0, a1 */
    wr16(m, a1, 0u);                                /* 0x0651D6 clr.w (a1) */
    d0w = (uint16_t)(((uint16_t)d0 >> 4) | 0x8000u); /* 0x0651D8..0x0651DA */
    wr16(m, a1 + 0x0Cu, d0w);                       /* 0x0651DE move.w d0, $c(a1) */

    r->d[0] = set_word(d0, d0w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0651E2 rts */
    return 0;
}

int Pb_064F34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint16_t d0w;

    r->a[7] -= 12u;                                 /* 0x064F34 movem.l d0/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    push_long(m, r, 0x00064F3Cu);                   /* 0x064F38 bsr.w $6507e */
    if (Pb_06507E(m, r) < 0) {
        return -1;
    }

    a0 = 0x00600000u;                               /* 0x064F3C lea.l $600000.l, a0 */
    a1 = 0x00600010u;                               /* 0x064F42 lea.l $600010.l, a1 */
    wr16(m, a0 + 0x0002u, 0xFFFFu);                 /* 0x064F48 move.w #$ffff, $2(a0) */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                 /* 0x064F4E move.w #$ffff, $8002(a0) */
    wr16(m, a0 + 0x0006u, 0x8000u);                 /* 0x064F58 move.w #$8000, $6(a0) */
    wr16(m, a0 + 0x8006u, 0x8000u);                 /* 0x064F5E move.w #$8000, $8006(a0) */
    wr16(m, a1 + 0x0002u, 0xFFFFu);                 /* 0x064F68 move.w #$ffff, $2(a1) */
    wr16(m, a1 + 0x8002u, 0xFFFFu);                 /* 0x064F6E move.w #$ffff, $8002(a1) */

    d0w = (uint16_t)(rd16(m, a5 - 0x7EC2u) & 0x0001u); /* 0x064F78..0x064F7C */
    if (d0w == 0u) {                                /* 0x064F80 bne.b $64fa4 */
        wr16(m, a1 + 0x0004u, 0xA02Eu);             /* 0x064F82 */
        wr16(m, a1 + 0x8004u, 0xA02Eu);             /* 0x064F88 */
        wr16(m, a1 + 0x0006u, 0x0018u);             /* 0x064F92 */
        wr16(m, a1 + 0x8006u, 0x0018u);             /* 0x064F98 */
    } else {
        wr16(m, a1 + 0x0004u, 0xA092u);             /* 0x064FA4 (no capture reaches it yet, not counted) */
        wr16(m, a1 + 0x8004u, 0xA092u);             /* 0x064FAA (no capture reaches it yet, not counted) */
        wr16(m, a1 + 0x0006u, 0x0000u);             /* 0x064FB4 (no capture reaches it yet, not counted) */
        wr16(m, a1 + 0x8006u, 0x0000u);             /* 0x064FBA (no capture reaches it yet, not counted) */
    }

    d0w = (uint16_t)((d0w >> 3) | (d0w << 13));     /* 0x064FC4 ror.w #$3, d0 */
    d0w |= 0x0100u;                                 /* 0x064FC6 ori.w #$100, d0 */
    wr16(m, a0 + 0x000Au, d0w);                     /* 0x064FCA move.w d0, $a(a0) */
    wr16(m, a0 + 0x800Au, d0w);                     /* 0x064FCE move.w d0, $800a(a0) */
    wr16(m, a5 + 0x1DE2u, d0w);                     /* 0x064FD6 move.w d0, $1de2(a5) */

    a0 = 0x00600020u;                               /* 0x064FDA lea.l $600020.l, a0 */
    wr16(m, a0 + 0x0002u, 0xFFFFu);                 /* 0x064FE0 */
    wr16(m, a0 + 0x8002u, 0xFFFFu);                 /* 0x064FE6 */
    wr16(m, a0 + 0x0004u, 0x5000u);                 /* 0x064FF0 */
    wr16(m, a0 + 0x8004u, 0x5000u);                 /* 0x064FF6 */

    a0 = 0x00603FF0u;                               /* 0x065000 lea.l $603ff0.l, a0 */
    wr16(m, a0 + 0x0000u, 0x0000u);                 /* 0x065006 */
    wr16(m, a0 + 0x8000u, 0x0000u);                 /* 0x06500A */
    wr16(m, a0 + 0x0004u, 0x0000u);                 /* 0x065014 */
    wr16(m, a0 + 0x8004u, 0x0000u);                 /* 0x06501A */
    wr16(m, a0 + 0x0006u, 0x0000u);                 /* 0x065024 */
    wr16(m, a0 + 0x8006u, 0x0000u);                 /* 0x06502A */
    wr16(m, a0 + 0x0008u, 0x0000u);                 /* 0x065034 */
    wr16(m, a0 + 0x8008u, 0x0000u);                 /* 0x06503A */
    wr16(m, a0 + 0x000Au, 0x0000u);                 /* 0x065044 */
    wr16(m, a0 + 0x800Au, 0x0000u);                 /* 0x06504A */
    wr16(m, a0 + 0x000Cu, 0x83FFu);                 /* 0x065054 */
    wr16(m, a0 + 0x800Cu, 0x8BFFu);                 /* 0x06505A */
    wr16(m, a0 + 0x000Eu, 0x0000u);                 /* 0x065064 */
    wr16(m, a0 + 0x800Eu, 0x0000u);                 /* 0x06506A */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x00065078u);                   /* 0x065074 bsr.w $65186 */
    sub_065186(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x065078 movem.l (a7)+, d0/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x06507C rts */
    return 0;
}
