/* ROM 0x0BFDEC: select the animation for the current phase and advance its state. */
#include "bb_auto.h"

#include <stdbool.h>
/* ROM 0x0BFEBA: advance the frame timer and restart animation at a terminator. */
static void run_animation(const f3mem_t *m, f3regs_t *r)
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
}

int Bb_0BFDEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t phase = rd8(m, a6 + 0x34u);
    uint8_t ended = rd8(m, a6 + 0x33u);
    bool alt = rd8(m, r->a[5] - 0x326Eu) != 0u;
    bool advance = ended != 0u;
    switch (phase) {
    case 0:                                                        /* 0x0BFDEC–0x0BFDF0 */
        wr8(m, a6 + 0x0Eu, alt ? 0xD6u : 0x76u);                   /* 0x0BFDF2, 0x0BFE08 */
        r->a[0] = alt ? 0x0BFF4Eu : 0x0BFF06u;                     /* 0x0BFDF8–0x0BFE04, 0x0BFE0E */
        break;
    case 1:                                                        /* 0x0BFE12–0x0BFE18 */
        wr8(m, a6 + 0x0Eu, alt ? 0xD6u : 0xB6u);                   /* 0x0BFE1A, 0x0BFE30 */
        r->a[0] = alt ? 0x0BFF5Eu : 0x0BFF1Au;                     /* 0x0BFE20–0x0BFE2C, 0x0BFE36 */
        break;
    case 2:                                                        /* 0x0BFE3A–0x0BFE40 */
        wr8(m, a6 + 0x0Eu, 0xB6u);                                 /* 0x0BFE42 */
        r->a[0] = alt ? 0x0BFF72u : 0x0BFF2Eu;                     /* 0x0BFE48–0x0BFE52 */
        advance = rd8(m, a6 + 0x31u) != 0u;                         /* 0x0BFE56–0x0BFE5A */
        if (advance)
            wr8(m, a6 + 0x32u, 0u);                                /* 0x0BFE5C–0x0BFE60 */
        break;
    case 3:                                                        /* 0x0BFE62–0x0BFE68 */
        wr8(m, a6 + 0x0Eu, alt ? 0xD6u : 0x76u);                   /* 0x0BFE6A, 0x0BFE7A */
        r->a[0] = alt ? 0x0BFF7Eu : 0x0BFF3Au;                     /* 0x0BFE70–0x0BFE80 */
        if (ended) {                                               /* 0x0BFE84–0x0BFE88 */
            wr32(m, a6, 0u);                                       /* 0x0BFE8A */
            wr8(m, a6 + 0x34u, 0u);                                /* 0x0BFE8C */
            wr8(m, a6 + 0x33u, 0u);                                /* 0x0BFE90–0x0BFE94 */
        }
        advance = false;
        break;
    }
    if (advance) {                                                 /* 0x0BFE96–0x0BFE9A */
        phase = (uint8_t)(phase + 1u);                              /* 0x0BFE9C */
        wr8(m, a6 + 0x33u, 0u);                                    /* 0x0BFEA0 */
        wr8(m, a6 + 0x34u, (int8_t)phase > 3 ? 3u : phase);         /* 0x0BFEA4–0x0BFEB2 */
    } else {
        push_long(m, r, 0x0BFEB8u);                                /* 0x0BFEB4 */
        run_animation(m, r);
    }
    r->a[7] += 4u;                                                  /* 0x0BFEB8 */
    return 0;
}
