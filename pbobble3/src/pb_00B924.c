/* ROM 0x00B924: clear tilemap/scroll RAM blocks via 0x00B956, set A5-0x0464, and write palette entries at 0x4403E0. */
#include "pb_auto.h"

/* ROM 0x00B956: write (D7+1) negated longs from (A0)+ into (A1)+. */
static int sub_00B956(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, a0);                      /* 0x00B956 movea.l (a0)+, a1 */
    uint32_t d7 = rd32(m, a0 + 4u);                 /* 0x00B958 move.l (a0)+, d7 */
    uint16_t d7w = (uint16_t)d7;
    uint32_t d0;

    a0 += 8u;
    for (;;) {
        d0 = rd32(m, a0);                           /* 0x00B95A move.l (a0)+, d0 */
        a0 += 4u;
        d0 = (uint32_t)(-(int32_t)d0);              /* 0x00B95C neg.l d0 */
        wr32(m, a1, d0);                            /* 0x00B95E move.l d0, (a1)+ */
        a1 += 4u;
        d7w--;                                      /* 0x00B960 dbra d7, $b95a */
        d7 = set_word(d7, d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[7] = d7;
    r->a[7] += 4u;                                  /* 0x00B964 rts */
    return 0;
}

int Pb_00B924(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint32_t a1;

    r->a[0] = 0x0000B966u;                          /* 0x00B924 lea.l $b966.l, a0 */
    push_long(m, r, 0x0000B92Eu);                   /* 0x00B92A bsr.w $b956 */
    sub_00B956(m, r);

    r->a[0] = 0x0000B98Eu;                          /* 0x00B92E lea.l $b98e.l, a0 */
    d0 = rd32(m, r->a[0]);                          /* 0x00B934 move.l (a0), d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0010u)); /* 0x00B936 addi.w #$10, d0 */
    r->d[0] = d0;
    wr32(m, a5 - 0x0464u, d0);                      /* 0x00B93A move.l d0, -$464(a5) */

    push_long(m, r, 0x0000B942u);                   /* 0x00B93E bsr.w $b956 */
    sub_00B956(m, r);

    a1 = 0x004403E0u;                               /* 0x00B942 lea.l $4403e0.l, a1 */
    wr32(m, a1, 0x000311DCu);                       /* 0x00B948 move.l #$311dc, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00031204u);                       /* 0x00B94E move.l #$31204, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;

    r->a[7] += 4u;                                  /* 0x00B954 rts */
    return 0;
}
