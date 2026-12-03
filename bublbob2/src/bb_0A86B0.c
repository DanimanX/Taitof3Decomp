/* ROM 0x0A86B0: advance enemy horizontal position A6+0x06 from speed table
 * 0x0A8F58[A6+0x4C + 1] (negated when facing left); then step animation
 * 0x0A81CA if A6+0x64 bit 2 is set, or update wall-contact bits in A6+0x71. */
#include "bb_auto.h"

/* ROM 0x0A81CA: step animation table 0x0A8BD8[A6+0x77] using index A6+0x6F
 * and timer A6+0x6E. */
static int h_0A81CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t t = (uint8_t)(rd8(m, a6 + 0x6Eu) - 1u);     /* 0x0A81CA */

    wr8(m, a6 + 0x6Eu, t);
    if (t != 0u) {                                      /* 0x0A81CE bne */
        r->a[7] += 4u;                                  /* 0x0A8254 rts */
        return 0;
    }
    {
        uint32_t a2 = 0x000A8BD8u;                      /* 0x0A81D2 */
        uint16_t d0 = rd8(m, a6 + 0x77u);               /* 0x0A81D8-0x0A81DA */
        uint32_t a1 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0A81DE */
        uint16_t idx = (uint16_t)(rd8(m, a6 + 0x6Fu) << 2); /* 0x0A81E2-0x0A81E8 */
        uint16_t spr;
        uint8_t flag;

        a1 += (uint32_t)(int32_t)(int16_t)idx;          /* 0x0A81EA */
        wr8(m, a6 + 0x6Fu, (uint8_t)(rd8(m, a6 + 0x6Fu) + 1u)); /* 0x0A81EC */
        r->a[2] = a2;
        spr = rd16(m, a1);                              /* 0x0A81F0 */
        if (spr == 0u) {                                /* 0x0A81F2 beq */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
            r->a[1] = a1;
            wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) & ~0x10u)); /* 0x0A8256 */
            wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x04u)); /* 0x0A825C */
            r->a[7] += 4u;                              /* 0x0A8262 rts */
            return 0;
        }
        wr16(m, a6 + 0x04u, spr);                       /* 0x0A81F4 */
        wr8(m, a6 + 0x6Eu, rd8(m, a1 + 2u));            /* 0x0A81F8 */
        flag = rd8(m, a1 + 3u);                         /* 0x0A81FC */
        a1 += 4u;
        r->a[1] = a1;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | flag;
        if (flag == 0u) {                               /* 0x0A81FE beq */
            r->a[7] += 4u;                              /* 0x0A8254 rts */
            return 0;
        }
        /* 0x0A8200 (no capture reaches it yet, not counted) */
        if (rd8(m, a6 + 0x77u) == 6u) {
            r->a[7] += 4u;
            return 0;
        }
        return -1;                                      /* 0x0A8226/0x0A824A jsr $42694 */
    }
}

int Bb_0A86B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a2 = 0x000A8F58u;                          /* 0x0A86B2 */
    uint16_t d1 = (uint16_t)(rd16(m, a6 + 0x4Cu) + 1u); /* 0x0A86B0-0x0A86BC */
    uint32_t d7 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x0A86BE */

    r->a[2] = a2;
    r->d[1] = d1;
    if (rd8(m, a6 + 0x03u) & 0x01u)                     /* 0x0A86C2-0x0A86C8 */
        d7 = 0u - d7;                                   /* 0x0A86CA neg.l d7 */
    r->d[7] = d7;
    wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + d7);      /* 0x0A86CC */

    if (rd8(m, a6 + 0x64u) & 0x04u)                     /* 0x0A86D0-0x0A86D6 */
        return h_0A81CA(m, r);
    if (rd8(m, a6 + 0x03u) & 0x01u) {                   /* 0x0A86DA-0x0A86E0 */
        if (rd8(m, a6 + 0x01u) & 0x08u)                 /* 0x0A86E2-0x0A86E8 */
            wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) | 0x08u)); /* 0x0A86EC */
    } else {
        if (rd8(m, a6 + 0x01u) & 0x04u)                 /* 0x0A86F4-0x0A86FA */
            wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) | 0x04u)); /* 0x0A86FC */
    }
    r->a[7] += 4u;                                      /* 0x0A86F2/0x0A8702/0x0A8704 rts */
    return 0;
}
