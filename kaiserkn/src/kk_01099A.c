/* ROM 0x01099A: test the aerial throw and select the fallback attack animation. */
#include "kk_auto.h"

int Kk_01099A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fighter = r->a[2];
    if (!(r->sr & 4u) && (uint8_t)r->d[0] != 1u) {           /* 0x01099A..0x0109A0 */
        push_long(m, r, 0x0109A6u);                         /* 0x0109A2 */
        if (Kk_007722(m, r) < 0)
            return -1;
        if ((int16_t)r->d[0] <= 0x44) {                     /* 0x0109A6..0x0109AA */
            uint32_t target = rd32(m, fighter + 0x6Cu);
            uint16_t height_delta = rd16(m, target + 8u);    /* 0x0109AC */
            height_delta -= rd16(m, fighter + 8u);           /* 0x0109B4 */
            r->d[0] = set_word(r->d[0], height_delta);
            if ((int16_t)height_delta >= -0x20 &&
                (int16_t)height_delta <= 0x20) {             /* 0x0109B8..0x0109C2 */
                r->d[0] = 8u;                               /* 0x0109C4 */
                r->d[1] = 0;                                /* 0x0109C6 */
                push_long(m, r, 0x0109CCu);                   /* 0x0109C8 */
                if (Kk_007B0C(m, r) < 0)
                    return -1;
                if ((int16_t)r->d[0] >= 0) {                 /* 0x0109CC..0x0109CE */
                    r->pc = 0x011A8Cu;
                    return 0;
                }
            }
        }
    }
    push_long(m, r, r->d[0]);                                /* 0x0109D2 */
    r->d[0] = set_word(r->d[0], 0xB1u);                      /* 0x0109D6 */
    push_long(m, r, 0x0109E0u);                              /* 0x0109DA */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                              /* 0x0109E0 */
    r->a[7] += 4u;
    if (rd32(m, fighter + 0x34u))                            /* 0x0109E4..0x0109E8 */
        wr16(m, fighter + 0x5Au, 0x3Fu);                     /* 0x0109F4 */
    else
        wr16(m, fighter + 0x5Au, 0x35u);                     /* 0x0109EA */
    r->pc = 0x005CB4u;                                       /* 0x0109F0 / 0x0109FA */
    return 0;
}
