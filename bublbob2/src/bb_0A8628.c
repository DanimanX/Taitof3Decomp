/* ROM 0x0A8628: enemy state/turn handler: if bit 2 of A6+0x64 is set, step
 * animation at 0x0A81CA; otherwise update edge-turn flags A6+0x71 / A6+0x72,
 * facing bit 0 of A6+0x03, and turn counter A6+0x53. */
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

int Bb_0A8628(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x64u) & 0x04u)                     /* 0x0A8628-0x0A862E */
        return h_0A81CA(m, r);

    wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) | 0x02u)); /* 0x0A8632 */
    if ((rd8(m, a6 + 0x71u) & 0x10u) == 0u) {           /* 0x0A8638-0x0A863E */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) | 0x10u)); /* 0x0A8640 */
        wr8(m, a6 + 0x72u, (uint8_t)((rd8(m, a6 + 0x72u) + 1u) & 3u)); /* 0x0A8646-0x0A864C */
    }
    if ((int8_t)rd8(m, a6 + 0x72u) >= 3) {              /* 0x0A8652-0x0A8658 */
        wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) & ~0x01u)); /* 0x0A86A8 */
        r->a[7] += 4u;                                  /* 0x0A86AE rts */
        return 0;
    }
    if (rd8(m, a6 + 0x03u) & 0x01u) {                   /* 0x0A865A-0x0A8660 */
        if ((rd8(m, a6 + 0x01u) & 0x08u) != 0u &&       /* 0x0A8662-0x0A8668 */
            rd8(m, a6 + 0x53u) != 0u) {                 /* 0x0A866C-0x0A8670 */
            wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A8672 */
            wr8(m, a6 + 0x53u, 1u);                     /* 0x0A8678 */
            wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) ^ 0x01u)); /* 0x0A867E */
        }
    } else {
        if ((rd8(m, a6 + 0x01u) & 0x04u) != 0u &&       /* 0x0A8686-0x0A868C */
            rd8(m, a6 + 0x53u) != 0u) {                 /* 0x0A868E-0x0A8692 */
            wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A8694 */
            wr8(m, a6 + 0x53u, 0xFFu);                  /* 0x0A869A */
            wr8(m, a6 + 0x71u, (uint8_t)(rd8(m, a6 + 0x71u) ^ 0x01u)); /* 0x0A86A0 */
        }
    }
    r->a[7] += 4u;                                      /* 0x0A86A6 rts */
    return 0;
}
