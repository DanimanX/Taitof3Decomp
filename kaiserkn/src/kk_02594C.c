/* ROM 0x02594C: divide D0 by D2 for one decimal digit (quotient in D1, remainder in D0), draw 1x2 tile digit pair at A0 and A0-0x80 (or blank if leading zero with D3.w == 0), advance A0 -= 2, and set D3 = -1 once a digit is drawn. */
#include "kk_auto.h"

int Kk_02594C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d1;
    uint16_t w;

    if (d2 == 0u) {
        return -1; /* not counted: a zero divide is an endless trap of the game */
    }
    d1 = d0 / d2;                                                  /* 0x02594C..0x02594E move.l d0,d1 ; divul.l d2,d0:d1 */
    r->d[0] = d0 % d2;
    r->d[1] = d1;

    if ((d1 & 0xFFFFu) == 0u && (r->d[3] & 0xFFFFu) == 0u) {      /* 0x025952..0x025958 tst.w d1 ; bne ; tst.w d3 ; bne */
        wr16(m, r->a[0], 0u);                                      /* 0x02595A move.w #$0,(a0) */
        wr16(m, r->a[0] - 0x80u, 0u);                              /* 0x02595E move.w #$0,-$80(a0) */
        r->a[0] -= 2u;                                             /* 0x025964 subq.w #$2,a0 */
        r->a[7] += 4u;                                             /* 0x025966 rts */
        return 0;
    }

    w = (uint16_t)(((d1 + 0x00C0u) & 0xFFFFu) | (r->d[6] & 0xFFFFu)); /* 0x025968..0x02596C addi.w #$c0,d1 ; or.w d6,d1 */
    wr16(m, r->a[0], w);                                           /* 0x02596E move.w d1,(a0) */
    w = (uint16_t)(w + 0x0010u);                                   /* 0x025970 addi.w #$10,d1 */
    r->d[1] = (d1 & 0xFFFF0000u) | w;
    wr16(m, r->a[0] - 0x80u, w);                                   /* 0x025974 move.w d1,-$80(a0) */
    r->a[0] -= 2u;                                                 /* 0x025978 subq.w #$2,a0 */
    r->d[3] = 0xFFFFFFFFu;                                         /* 0x02597A moveq #$ff,d3 */
    r->a[7] += 4u;                                                 /* 0x02597C rts */
    return 0;
}
