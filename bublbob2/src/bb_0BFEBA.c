/* ROM 0x0BFEBA: advance the frame timer and restart animation at a terminator. */
#include "bb_auto.h"

int Bb_0BFEBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x33u))                                       /* 0x0BFEBA–0x0BFEBE */
        wr8(m, a6 + 0x33u, 0u);                                    /* 0x0BFEC0 */
    uint8_t timer = (uint8_t)(rd8(m, a6 + 0x32u) - 1u);
    wr8(m, a6 + 0x32u, timer);                                      /* 0x0BFEC4 */
    if (timer & 0x80u) {                                            /* 0x0BFEC8 */
        uint8_t frame = rd8(m, a6 + 0x23u);                         /* 0x0BFECA–0x0BFECC */
        r->d[0] = rd32(m, r->a[0] + 4u * frame);                    /* 0x0BFED0 */
        if (r->d[0] & 0x8000u) {                                   /* 0x0BFED4–0x0BFED6 */
            wr8(m, a6 + 0x33u, 1u);                                /* 0x0BFED8 */
            wr8(m, a6 + 0x23u, 0u);                                /* 0x0BFEDE */
            wr8(m, a6 + 0x32u, 0u);                                /* 0x0BFEE2 */
        } else {                                                   /* 0x0BFEE6–0x0BFEEA */
            frame = rd8(m, a6 + 0x23u);                             /* 0x0BFEEC–0x0BFEEE */
            r->d[0] = rd32(m, r->a[0] + 4u * frame);                /* 0x0BFEF2 */
            wr8(m, a6 + 0x32u, (uint8_t)r->d[0]);                  /* 0x0BFEF6 */
            r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x0BFEFA */
            wr16(m, a6 + 4u, (uint16_t)r->d[0]);                   /* 0x0BFEFC */
            wr8(m, a6 + 0x23u, (uint8_t)(frame + 1u));              /* 0x0BFF00 */
        }
    }
    r->a[7] += 4u;                                                  /* 0x0BFF04 */
    return 0;
}
