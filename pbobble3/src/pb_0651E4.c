/* ROM 0x0651E4: swap sprite buffer banks, flush sprite list terminators, and update sprite RAM control/scroll registers. */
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
        wr16(m, a5 + 0x1DE8u, (uint16_t)((rd16(m, a5 + 0x1DE8u) & 0x8000u) | 0x3FF0u)); /* 0x065196..0x06519C */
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

/* ROM 0x065164: toggle bank flag A5+0x1DE4, update A5+0x1DE2 bit 0, and reset A5+0x1DE6 pointer. */
static int sub_065164(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x1DE4u);           /* 0x065164 move.w $1de4(a5), d0 */
    uint32_t d0;

    wr16(m, a5 + 0x1DE4u, (uint16_t)(~d0w));        /* 0x065168 not.w $1de4(a5) */
    wr16(m, a5 + 0x1DE2u, (uint16_t)((rd16(m, a5 + 0x1DE2u) & 0xFFFEu) | (d0w & 1u))); /* 0x06516C bfins d0, $1de2(a5){15:1} */
    d0 = ((uint32_t)(uint16_t)(~d0w) & 0x00008000u) | 0x00600310u; /* 0x065172..0x06517A */
    wr32(m, a5 + 0x1DE6u, d0);                      /* 0x065180 move.l d0, $1de6(a5) */

    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x065184 rts */
    return 0;
}

/* ROM 0x065114: write 12-bit sprite scroll offsets A5+0x1DDA/1DDE into 0x600024/26 and 0x608024/26. */
static int sub_065114(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00600020u;                      /* 0x065114 lea.l $600020.l, a0 */
    uint16_t d0w;

    d0w = rd16(m, a5 + 0x1DDAu);                    /* 0x06511A move.w $1dda(a5), d0 */
    wr16(m, a0 + 0x0004u, (uint16_t)((rd16(m, a0 + 0x0004u) & 0xF000u) | (d0w & 0x0FFFu))); /* 0x06511E bfins d0, $4(a0){4:12} */
    wr16(m, a0 + 0x8004u, (uint16_t)((rd16(m, a0 + 0x8004u) & 0xF000u) | (d0w & 0x0FFFu))); /* 0x065124 bfins d0, $8004(a0){4:12} */

    d0w = rd16(m, a5 + 0x1DDEu);                    /* 0x06512E move.w $1dde(a5), d0 */
    wr16(m, a0 + 0x0006u, (uint16_t)((rd16(m, a0 + 0x0006u) & 0xF000u) | (d0w & 0x0FFFu))); /* 0x065132 bfins d0, $6(a0){4:12} */
    wr16(m, a0 + 0x8006u, (uint16_t)((rd16(m, a0 + 0x8006u) & 0xF000u) | (d0w & 0x0FFFu))); /* 0x065138 bfins d0, $8006(a0){4:12} */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                  /* 0x065142 rts */
    return 0;
}

/* ROM 0x065144: write sprite control word A5+0x1DE2 to 0x60000A and 0x60800A. */
static int sub_065144(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00600000u;
    uint16_t v;

    push_long(m, r, r->a[0]);                       /* 0x065144 movem.l a0, -(a7) */
    r->a[0] = a0;                                   /* 0x065148 lea.l $600000.l, a0 */
    v = rd16(m, a5 + 0x1DE2u);
    wr16(m, a0 + 0x000Au, v);                       /* 0x06514E move.w $1de2(a5), $a(a0) */
    wr16(m, a0 + 0x800Au, v);                       /* 0x065154 move.w $1de2(a5), $800a(a0) */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x06515E movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x065162 rts */
    return 0;
}

int Pb_0651E4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 16u;                                 /* 0x0651E4 movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    push_long(m, r, 0x000651EAu);                   /* 0x0651E8 bsr.b $65186 */
    sub_065186(m, r);
    push_long(m, r, 0x000651EEu);                   /* 0x0651EA bsr.w $65164 */
    sub_065164(m, r);
    push_long(m, r, 0x000651F2u);                   /* 0x0651EE bsr.w $65114 */
    sub_065114(m, r);
    push_long(m, r, 0x000651F6u);                   /* 0x0651F2 bsr.w $65144 */
    sub_065144(m, r);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0651F6 movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0651FA rts */
    return 0;
}
