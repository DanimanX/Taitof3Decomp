/* ROM 0x0CFF2A: dequeue one pending record from the A5+0x1CF0 counters and
 * their A5+0x1D00 ring bases and push a 9-word record into that ring (the
 * first ring gets D1/D4 plus the long at A3-4, the second D2/D1/D0 plus A0),
 * then copy the byte at (A4) to A4+1 and return:
 *
 *   0CFF2A  D2.w = word(A4+2) ; D3 = 6
 *   0CFF30  if word(A4+0x10) == 0 -> 0CFF80
 *   0CFF36  A1 = long(A3-4) ; D4.w = D0.w + word(A3-0xC) - 4 ; D3 &= 7
 *   0CFF46  slot = A5+0x1CF0 + D3.w*2 ; if word(slot) != 0: --word(slot),
 *           base = A5+0x1D00 + D3.w*4, push 0,0,0x48,D1,D4,0,0,A1 at (base)
 *   0CFF7E  D3 = 3
 *   0CFF80  D3 &= 7 (3, or 6 when the first ring was skipped)
 *   0CFF84  slot = A5+0x1CF0 + D3.w*2 ; if word(slot) != 0: --word(slot),
 *           base = A5+0x1D00 + D3.w*4, push 0,0,D2,D1,D0,0,0,A0 at (base)
 *   0CFFBA  byte(A4+1) = byte(A4) ; rts
 *
 * Only D2, D3, D4, A1, A2 (and the ring/counter words) are left changed. */
#include "ea_auto.h"

int Ea_0CFF2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3;
    uint32_t d4 = r->d[4];
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint16_t w;

    d2 = (d2 & 0xFFFF0000u) | (uint16_t)rd16(m, a4 + 2u);  /* 0x0CFF2A move.w 2(A4),D2 */
    d3 = 6u;                                               /* 0x0CFF2E moveq #6,D3 */

    if (rd16(m, a4 + 0x10u) != 0u) {                       /* 0x0CFF30 tst.w 0x10(A4) */
        /* ---- 0x0CFF36: first ring, indexed by D3 = 6 ---- */
        a1 = rd32(m, a3 - 4u);                             /* 0x0CFF36 movea.l -4(A3),A1 */
        w = (uint16_t)((uint16_t)d0 + (uint16_t)rd16(m, a3 - 0x0Cu)); /* 0x0CFF3A/3C */
        w = (uint16_t)(w - 4u);                            /* 0x0CFF40 subq.w #4,D4 */
        d4 = (d4 & 0xFFFF0000u) | (uint32_t)w;
        d3 &= 7u;                                          /* 0x0CFF42 andi.w #7,D3 */

        a2 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 2);
                                                           /* 0x0CFF46/4A */
        if (rd16(m, a2) != 0u) {                           /* 0x0CFF4E tst.w (A2) */
            wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));     /* 0x0CFF52 subq.w #1,(A2) */

            a2 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 4);
                                                           /* 0x0CFF54/58 */
            d3 = a2;                                       /* 0x0CFF5C move.l A2,D3 */
            a2 = rd32(m, a2);                              /* 0x0CFF5E movea.l (A2),A2 */

            a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFF60 move.w #0,-(A2) */
            a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFF64 */
            a2 -= 2u; wr16(m, a2, 0x0048u);                /* 0x0CFF68 move.w #0x48,-(A2) */
            a2 -= 2u; wr16(m, a2, (uint16_t)d1);           /* 0x0CFF6C move.w D1,-(A2) */
            a2 -= 2u; wr16(m, a2, (uint16_t)d4);           /* 0x0CFF6E move.w D4,-(A2) */
            a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFF70 */
            a2 -= 2u; wr16(m, a2, 0u);                     /* 0x0CFF74 */
            a2 -= 4u; wr32(m, a2, a1);                     /* 0x0CFF78 move.l A1,-(A2) */

            wr32(m, d3, a2);                               /* 0x0CFF7A move.l A2,(D3) */
        }
        d3 = 3u;                                           /* 0x0CFF7E moveq #3,D3 */
    }

    /* ---- 0x0CFF80: second ring ---- */
    d3 &= 7u;                                              /* 0x0CFF80 andi.w #7,D3 */

    a2 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 2);
                                                           /* 0x0CFF84/88 */
    if (rd16(m, a2) != 0u) {                               /* 0x0CFF8C tst.w (A2) */
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));         /* 0x0CFF90 subq.w #1,(A2) */

        a2 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 4);
                                                           /* 0x0CFF92/96 */
        d3 = a2;                                           /* 0x0CFF9A move.l A2,D3 */
        a2 = rd32(m, a2);                                  /* 0x0CFF9C movea.l (A2),A2 */

        a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFF9E move.w #0,-(A2) */
        a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFFA2 */
        a2 -= 2u; wr16(m, a2, (uint16_t)d2);               /* 0x0CFFA6 move.w D2,-(A2) */
        a2 -= 2u; wr16(m, a2, (uint16_t)d1);               /* 0x0CFFA8 move.w D1,-(A2) */
        a2 -= 2u; wr16(m, a2, (uint16_t)d0);               /* 0x0CFFAA move.w D0,-(A2) */
        a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFFAC */
        a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFFB0 */
        a2 -= 4u; wr32(m, a2, a0);                         /* 0x0CFFB4 move.l A0,-(A2) */

        wr32(m, d3, a2);                                   /* 0x0CFFB6 move.l A2,(D3) */
    }

    wr8(m, a4 + 1u, rd8(m, a4));                           /* 0x0CFFBA move.b (A4),1(A4) */

    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = r->a[7] + 4u;                                /* rts pops the caller's PC */
    return 0;
}
