/* ROM 0x0ECBF4: replace the configuration checksum with the negated sum of the first 15 words. */
#include "bb_auto.h"

/* ROM 0x0ECBE4: sum all sixteen words. The caller overwrites the condition codes. */
static void h_0ECBE4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sum = 0u;                               /* 0x0ECBE4 moveq #0,d6 */
    uint32_t address = r->a[5] - 0x7E60u;            /* 0x0ECBE8 lea */

    for (int remaining = 15; remaining >= 0; --remaining) { /* 0x0ECBE6, 0x0ECBEE */
        sum = (uint16_t)(sum + rd16(m, address));     /* 0x0ECBEC add.w (a0)+,d6 */
        address += 2u;
    }
    r->d[6] = sum;
    r->d[7] = 0xFFFFu;
    r->a[0] = address;
    r->a[7] += 4u;                                  /* 0x0ECBF2 rts */
}

int Bb_0ECBF4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t sum, checksum;

    push_long(m, r, 0x000ECBF8u);                    /* 0x0ECBF4 jsr 0x0ECBE4 */
    h_0ECBE4(m, r);
    r->a[0] -= 2u;                                  /* 0x0ECBF8 sub.w -(a0),d6 */
    sum = (uint16_t)(r->d[6] - rd16(m, r->a[0]));
    checksum = (uint16_t)(0u - sum);                 /* 0x0ECBFA neg.w d6 */
    r->d[6] = checksum;
    wr16(m, r->a[5] - 0x7E42u, checksum);            /* 0x0ECBFC move.w */
    r->sr = (uint16_t)((r->sr & ~0x1Fu) |
                      (sum != 0u ? 0x10u : 0u) |
                      (checksum & 0x8000u ? 0x08u : 0u) |
                      (checksum == 0u ? 0x04u : 0u));
    r->a[7] += 4u;                                  /* 0x0ECC00 rts */
    return 0;
}
