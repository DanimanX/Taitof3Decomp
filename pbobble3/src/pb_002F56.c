/* ROM 0x002F56: initialize D2.w 24-byte RGB fade entries at 0x410000+D6 from source (A0)+ and target (A1)+ 0x00RRGGBB arrays using shift D1.w. */
#include "pb_auto.h"

static uint32_t asr32(uint32_t v, uint32_t cnt)
{
    uint32_t s = cnt & 63u;
    if (s == 0u)
        return v;
    if (s >= 32u)
        return (v & 0x80000000u) ? 0xFFFFFFFFu : 0u;
    if (v & 0x80000000u)
        return (v >> s) | (~0u << (32u - s));
    return v >> s;
}

int Pb_002F56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00410000u + r->d[6];            /* 0x002F56-0x002F5C lea $410000,a2 ; adda.l d6,a2 */
    uint16_t d6w = (uint16_t)r->d[1];               /* 0x002F5E move.w d1,d6 */
    uint16_t d7w = (uint16_t)((uint16_t)r->d[2] - 1u); /* 0x002F60-0x002F62 move.w d2,d7 ; subq.w #$1,d7 */

    for (;;) {
        uint32_t d0 = rd32(m, r->a[0]);             /* 0x002F64 move.l (a0)+,d0 */
        uint32_t d1 = d0;                           /* 0x002F66 move.l d0,d1 */
        uint32_t d2 = d0;                           /* 0x002F68 move.l d0,d2 */
        uint32_t d3 = rd32(m, r->a[1]);             /* 0x002F6A move.l (a1)+,d3 */
        uint32_t d4 = d3;                           /* 0x002F6C move.l d3,d4 */
        uint32_t d5 = d3;                           /* 0x002F6E move.l d3,d5 */

        r->a[0] += 4u;
        r->a[1] += 4u;

        d0 &= 0x00FF0000u;                          /* 0x002F70 andi.l #$ff0000,d0 */
        wr32(m, a2, d0);                            /* 0x002F76 move.l d0,(a2) */
        d3 &= 0x00FF0000u;                          /* 0x002F78 andi.l #$ff0000,d3 */
        d3 -= d0;                                   /* 0x002F7E sub.l d0,d3 */
        d3 = asr32(d3, d6w);                        /* 0x002F80 asr.l d6,d3 */
        wr32(m, a2 + 0x0Cu, d3);                    /* 0x002F82 move.l d3,$c(a2) */

        d1 = (d1 & 0x0000FF00u) << 8;               /* 0x002F86-0x002F8C andi.l #$ff00,d1 ; lsl.l #$8,d1 */
        wr32(m, a2 + 4u, d1);                       /* 0x002F8E move.l d1,$4(a2) */
        d4 = (d4 & 0x0000FF00u) << 8;               /* 0x002F92-0x002F98 andi.l #$ff00,d4 ; lsl.l #$8,d4 */
        d4 -= d1;                                   /* 0x002F9A sub.l d1,d4 */
        d4 = asr32(d4, d6w);                        /* 0x002F9C asr.l d6,d4 */
        wr32(m, a2 + 0x10u, d4);                    /* 0x002F9E move.l d4,$10(a2) */

        d2 &= 0x000000FFu;                          /* 0x002FA2 andi.l #$ff,d2 */
        d2 = (d2 >> 16) | (d2 << 16);               /* 0x002FA8 swap d2 */
        wr32(m, a2 + 8u, d2);                       /* 0x002FAA move.l d2,$8(a2) */
        d5 &= 0x000000FFu;                          /* 0x002FAE andi.l #$ff,d5 */
        d5 = (d5 >> 16) | (d5 << 16);               /* 0x002FB4 swap d5 */
        d5 -= d2;                                   /* 0x002FB6 sub.l d2,d5 */
        d5 = asr32(d5, d6w);                        /* 0x002FB8 asr.l d6,d5 */
        wr32(m, a2 + 0x14u, d5);                    /* 0x002FBA move.l d5,$14(a2) */

        a2 += 0x18u;                                /* 0x002FBE lea $18(a2),a2 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = d5;

        d7w = (uint16_t)(d7w - 1u);                 /* 0x002FC2 dbra d7,$2f64 */
        if (d7w == 0xFFFFu)
            break;
    }

    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x002FC6 rts */
    return 0;
}
