/* ROM 0x0077E4: D0 = 0 if bit 7 of 2(A2) is set, else fall into 0x0077F0 (command sequence match) */
#include "kk_auto.h"

int Kk_0077E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a0, a1 = r->a[1];
    uint32_t d0, d1 = r->d[1];
    uint16_t cnt;
    uint8_t b;

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                  /* every path ends in rts */
    if (rd8(m, a2 + 2u) & 0x80u) {                  /* 0x0077E4 btst / 0x0077EA beq */
        r->d[0] = 0u;                               /* 0x0077EC moveq #$0, d0 ; 0x0077EE rts */
        return 0;
    }

    d0 = rd32(m, rd32(m, a2 + 0x6Cu) + 4u);         /* 0x0077F0 */
    if (!((int32_t)d0 > (int32_t)rd32(m, a2 + 4u))) /* 0x0077F8..0x0077FC */
        a1 = r->a[0];                               /* 0x0077FE */
    d0 = 7u;                                        /* 0x00780C */
    a0 = rd32(m, a2 + 0x70u);                       /* 0x00780E */
    if (rd8(m, a2) & 0x80u)                         /* 0x007812 */
        d0 = 0x000Bu;                               /* 0x00781A */

    for (;;) {                                      /* 0x00781E */
        b = (uint8_t)(~rd8(m, a0) & 0x0Fu);
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1))
            break;
        a0 += 1u;
        cnt = (uint16_t)(d0 - 1u);                  /* 0x00782E dbra */
        d0 = (d0 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu)
            goto done;                              /* 0x007832 */
    }
    for (;;) {
        a0 += 1u;                                   /* 0x007834 / 0x007854 */
        a1 += 1u;
        d0 = 9u;                                    /* 0x00783C */
        if ((int8_t)rd8(m, a1) < 0)                 /* 0x00785E */
            goto done;
        for (;;) {                                  /* 0x00783E */
            b = (uint8_t)(~rd8(m, a0) & 0x0Fu);
            d1 = (d1 & 0xFFFFFF00u) | b;
            if (b == rd8(m, a1))
                break;
            a0 += 1u;
            cnt = (uint16_t)(d0 - 1u);              /* 0x00784E dbra */
            d0 = (d0 & 0xFFFF0000u) | cnt;
            if (cnt == 0xFFFFu)
                goto done;                          /* 0x007852 */
        }
    }
done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    return 0;
}
