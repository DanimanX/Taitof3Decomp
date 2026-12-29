/* ROM 0x0023F4: pop one byte from the 128-byte ring at A5-0x24B0 and clock it out via 0x00210E. */
#include "pb_auto.h"

/* ROM 0x00210E: bit-bang 10-bit serial word from SP+4 out to A5-0x69A and 0x4A0013. */
static int s00210E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x069Au;            /* 0x00210E lea -$69a(a5),a0 */
    uint32_t a1 = 0x4A0013u;                    /* 0x002112 lea $4a0013.l,a1 */
    uint16_t d0 = rd16(m, r->a[7] + 4u);        /* 0x002118 move.w $4(a7),d0 */
    uint16_t d1 = 9u;                           /* 0x00211C moveq #$9,d1 */
    uint8_t latch;

    do {                                        /* 0x00211E-0x00213C */
        uint16_t c = d0 & 1u;
        d0 >>= 1;
        latch = rd8(m, a0);
        if (c) {
            latch |= 0x01u;                     /* 0x00212A bset #0,(a0) */
        } else {
            latch &= (uint8_t)~0x01u;           /* 0x002122 bclr #0,(a0) */
        }
        wr8(m, a0, latch);
        wr8(m, a1, latch);
        latch &= (uint8_t)~0x02u;               /* 0x002130 bclr #1,(a0) */
        wr8(m, a0, latch);
        wr8(m, a1, latch);
        latch |= 0x02u;                         /* 0x002136 bset #1,(a0) */
        wr8(m, a0, latch);
        wr8(m, a1, latch);
    } while (d1-- != 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x002140 rts */
    return 0;
}

int Pb_0023F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x242Eu);        /* 0x0023F4 move.w -$242e(a5),d0 */
    uint32_t a0;
    uint16_t w;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == rd16(m, a5 - 0x2430u)) {          /* 0x0023F8-0x0023FC cmp.w -$2430(a5),d0 ; beq */
        r->d[0] = 0u;                           /* 0x00242A moveq #0,d0 */
        r->a[7] += 4u;                          /* 0x00242C rts */
        return 0;
    }
    push_word(m, r, d0);                        /* 0x0023FE move.w d0,-(a7) */
    a0 = a5 - 0x24B0u;                          /* 0x002400 lea -$24b0(a5),a0 */
    r->a[0] = a0;
    w = (uint16_t)((d0 & 0xFF00u) | rd8(m, a0 + (uint32_t)(int16_t)d0)); /* 0x002404 */
    w = (uint16_t)((w << 1) | 0x0200u);         /* 0x002408-0x00240A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    push_word(m, r, w);                         /* 0x00240E move.w d0,-(a7) */
    push_long(m, r, 0x002414u);                 /* 0x002410 bsr.w $210e */
    if (s00210E(m, r) < 0) return -1;
    r->a[7] += 2u;                              /* 0x002414 addq.l #2,a7 */

    d0 = rd16(m, r->a[7]);                      /* 0x002416 move.w (a7)+,d0 */
    r->a[7] += 2u;
    d0 = (uint16_t)(d0 + 1u);                   /* 0x002418 addq.w #1,d0 */
    if (d0 == 0x0080u) {                        /* 0x00241A-0x002420 */
        d0 = 0u;
    }
    wr16(m, a5 - 0x242Eu, d0);                  /* 0x002422 move.w d0,-$242e(a5) */
    r->d[0] = 1u;                               /* 0x002426 moveq #1,d0 */
    r->a[7] += 4u;                              /* 0x00242C rts */
    return 0;
}
