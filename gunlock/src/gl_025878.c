/* ROM 0x025878: search the 0x20-byte records at A5-0x3CF0 for one that
 * brackets D5/D4/D3/D2; return 0xFF in D0 on a match, 0 otherwise. D7 is
 * saved/restored around the record counter. */
#include "gl_auto.h"

int Gl_025878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d7 = r->d[7];

    push_long(m, r, d7);                                /* 0x025878 move.l d7,-(a7) */
    d7 = (d7 & 0xFFFF0000u) | rd16(m, a5 - 0x3CF8u);    /* 0x02587A move.w -$3cf8(a5),d7 */
    if ((d7 & 0x8000u) != 0u) {                         /* 0x02587E bpl.b $25886 */
        r->d[7] = rd32(m, r->a[7]);                     /* 0x025880 move.l (a7)+,d7 */
        r->a[7] += 4u;
        r->d[0] = 0u;                                   /* 0x025882 moveq #0,d0 */
        r->a[7] += 4u;                                  /* 0x025884 rts */
        return 0;
    }

    a0 = a5 - 0x3CF0u;                                  /* 0x025886 lea.l -$3cf0(a5),a0 */
    for (;;) {
        if ((int32_t)d5 <= (int32_t)rd32(m, a0 + 0u)) { /* 0x02588A cmp.l (a0)+,d5 */
            a0 += 4u + 0x1Cu;                           /* 0x0258A8 lea.l $1c(a0),a0 */
        } else if ((int32_t)d4 > (int32_t)rd32(m, a0 + 4u)) { /* 0x02588E cmp.l (a0)+,d4 */
            a0 += 8u + 0x18u;                           /* 0x0258B6 lea.l $18(a0),a0 */
        } else if ((int32_t)d3 <= (int32_t)rd32(m, a0 + 8u)) { /* 0x025892 cmp.l (a0)+,d3 */
            a0 += 12u + 0x14u;                          /* 0x0258C4 lea.l $14(a0),a0 */
        } else if ((int32_t)d2 <= (int32_t)rd32(m, a0 + 12u)) { /* 0x025896 cmp.l (a0)+,d2 */
            r->d[7] = rd32(m, r->a[7]);                 /* 0x0258D2 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->d[0] = 0x000000FFu;                      /* 0x0258D4 moveq #$ff,d0 */
            r->a[7] += 4u;                              /* 0x0258D6 rts */
            return 0;
        } else {
            a0 += 16u + 0x10u;                          /* 0x02589A lea.l $10(a0),a0 */
        }
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 - 1u);  /* 0x02589E dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu) {
            r->d[7] = rd32(m, r->a[7]);                 /* 0x0258A2 move.l (a7)+,d7 */
            r->a[7] += 4u;
            r->d[0] = 0u;                               /* 0x0258A4 moveq #0,d0 */
            r->a[7] += 4u;                              /* 0x0258A6 rts */
            return 0;
        }
    }
}
