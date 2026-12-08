/* ROM 0x030798: count how many of the object's collision layers are active.
 * D1.w = 0x10 per set bit of A4+0x3C (table A5+0x4648, stride 0x1C0) plus
 * 0x10 per set bit of A4+0x3E (table A5+0x5448); a layer counts only when
 * its word is non-zero and A5-0x34EE is set. A0 = A4+0x3C, A1 past the loops. */
#include "gl_auto.h"

int Gl_030798(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint16_t d1 = 0;
    uint8_t d3;

    r->a[0] = a0;                                                      /* 0x030798 lea.l $3c(a4), a0 */
    r->d[1] = 0u;                                                      /* 0x03079C moveq #$0, d1 */
    d3 = rd8(m, a0);                                                   /* 0x03079E move.b (a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                   /* 0x0307A0 beq.b $307c6 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x4648u;                             /* 0x0307A2 lea.l $4648(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                                  /* 0x0307A6 moveq #$0, d0 */
        r->d[2] = 8u;                                                  /* 0x0307A8 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {                 /* 0x0307AA btst.l d0, d3 */
                if (rd16(m, a1) != 0u                                /* 0x0307AE tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {           /* 0x0307B2 tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                     /* 0x0307B8 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                              /* 0x0307BC lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307C0 addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                               /* 0x0307C2 cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    d3 = rd8(m, a0 + 2u);                                              /* 0x0307C6 move.b $2(a0), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    if (d3 != 0u) {                                                    /* 0x0307CA beq.b $307f0 */
        uint16_t i;
        uint32_t a1 = 0x408000u + 0x5448u;                             /* 0x0307CC lea.l $5448(a5), a1 */

        r->a[1] = a1;
        r->d[0] = 0u;                                                  /* 0x0307D0 moveq #$0, d0 */
        r->d[2] = 8u;                                                  /* 0x0307D2 moveq #$8, d2 */
        for (i = 0;; i++) {
            if (((r->d[3] >> (i & 31u)) & 1u) != 0u) {                 /* 0x0307D4 btst.l d0, d3 */
                if (rd16(m, a1) != 0u                                /* 0x0307D8 tst.w (a1) */
                    && rd8(m, 0x408000u - 0x34EEu) != 0u) {           /* 0x0307DC tst.b -$34ee(a5) */
                    d1 = (uint16_t)(d1 + 0x10u);                     /* 0x0307E2 addi.w #$10, d1 */
                }
            }
            a1 += 0x1C0u;                                              /* 0x0307E6 lea.l $1c0(a1), a1 */
            r->a[1] = a1;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 1u); /* 0x0307EA addq.w #$1, d0 */
            if ((uint16_t)r->d[0] >= 8u)                               /* 0x0307EC cmp.w d2, d0 ; bcs */
                break;
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }

    /* 0x0307F0 tst.w d1 (flags only) ; 0x0307F2 rts */
    r->a[7] += 4u;
    return 0;
}
