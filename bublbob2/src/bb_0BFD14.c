/* ROM 0x0BFD14: update pursuit and animation. */
#include "bb_auto.h"

#include <stdbool.h>

/* ROM 0x0BFD56: switch axis and pause after accumulating enough travel. */
static void update_axis(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->d[0] = rd32(m, a6 + 0x24u);                                  /* 0x0BFD56 */
    if (r->d[0] & 0x80000000u)                                     /* 0x0BFD5A–0x0BFD5C */
        r->d[0] = 0u - r->d[0];                                     /* 0x0BFD5E */
    if ((int32_t)r->d[0] >= 0x440000) {                             /* 0x0BFD60–0x0BFD66 */
        wr8(m, a6 + 0x22u, rd8(m, a6 + 0x22u) ^ 1u);                /* 0x0BFD68 */
        wr32(m, a6 + 0x24u, 0u);                                    /* 0x0BFD6E */
        wr8(m, a6 + 0x35u, 1u);                                     /* 0x0BFD72 */
    }
    r->a[7] += 4u;                                                   /* 0x0BFD78 */
}

/* ROM 0x0BFD7A: move horizontally toward the target and update the facing bit. */
static void move_x(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->d[0] = rd32(m, a6 + 0x28u);                                  /* 0x0BFD7A */
    wr32(m, a6 + 0x24u, rd32(m, a6 + 0x24u) + r->d[0]);             /* 0x0BFD7E */
    r->d[1] = rd32(m, r->a[0] + 6u);                                /* 0x0BFD82 */
    uint32_t x = rd32(m, a6 + 6u);
    uint8_t flags = rd8(m, a6);
    if ((int32_t)r->d[1] > (int32_t)x) {                            /* 0x0BFD86–0x0BFD8A */
        wr8(m, a6, flags & 0xFDu);                                  /* 0x0BFD8C */
        wr32(m, a6 + 6u, x + r->d[0]);                              /* 0x0BFD90 */
    } else {
        wr8(m, a6, flags | 2u);                                     /* 0x0BFD96 */
        wr32(m, a6 + 6u, x - r->d[0]);                              /* 0x0BFD9A */
    }
    r->a[7] += 4u;                                                   /* 0x0BFD94, 0x0BFD9E */
}

/* ROM 0x0BFDA0: move vertically toward the target. */
static void move_y(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->d[0] = rd32(m, a6 + 0x28u);                                  /* 0x0BFDA0 */
    wr32(m, a6 + 0x24u, rd32(m, a6 + 0x24u) + r->d[0]);             /* 0x0BFDA4 */
    r->d[1] = rd32(m, r->a[0] + 10u);                               /* 0x0BFDA8 */
    uint32_t y = rd32(m, a6 + 10u);
    if ((int32_t)r->d[1] > (int32_t)y)                              /* 0x0BFDAC–0x0BFDB0 */
        wr32(m, a6 + 10u, y + r->d[0]);                             /* 0x0BFDB2 */
    else
        wr32(m, a6 + 10u, y - r->d[0]);                             /* 0x0BFDB8 */
    r->a[7] += 4u;                                                   /* 0x0BFDB6, 0x0BFDBC */
}

/* ROM 0x0BFDBE: count down the pause and shorten successive pauses. */
static void update_pause(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if (rd8(m, a6 + 0x35u)) {                                      /* 0x0BFDBE–0x0BFDC2 */
        uint16_t timer = (uint16_t)(rd16(m, a6 + 0x2Cu) - 1u);
        wr16(m, a6 + 0x2Cu, timer);                                 /* 0x0BFDC4 */
        if (timer & 0x8000u) {                                      /* 0x0BFDC8 */
            wr8(m, a6 + 0x35u, 0u);                                 /* 0x0BFDCA */
            uint16_t reload = rd16(m, a6 + 0x2Eu);
            wr16(m, a6 + 0x2Cu, reload);                            /* 0x0BFDCE */
            reload = (uint16_t)(reload - 2u);                       /* 0x0BFDD4 */
            if (reload & 0x8000u) {                                 /* 0x0BFDDA */
                wr16(m, a6 + 0x2Eu, 0u);                            /* 0x0BFDE6 */
            } else {
                wr16(m, a6 + 0x2Eu, reload);
                wr32(m, a6 + 0x28u, rd32(m, a6 + 0x28u) + 0x2000u); /* 0x0BFDDC–0x0BFDE4 */
            }
        }
    }
    r->a[7] += 4u;                                                   /* 0x0BFDEA */
}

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

/* ROM 0x0BFDEC: select the animation for the current phase and advance its state. */
static void update_animation(const f3mem_t *m, f3regs_t *r)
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
}

int Bb_0BFD14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->a[0] = rd32(m, a6 + 0x3Cu);                                   /* 0x0BFD14 */
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);                        /* 0x0BFD18 */
    if (rd8(m, a6 + 0x34u) == 2u) {                                  /* 0x0BFD1E–0x0BFD24 */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) & 0x7Fu);                    /* 0x0BFD26 */
        push_long(m, r, 0x0BFD30u);                                   /* 0x0BFD2C */
        update_pause(m, r);
        if (!rd8(m, a6 + 0x35u)) {                                   /* 0x0BFD30–0x0BFD34 */
            push_long(m, r, 0x0BFD3Au);                               /* 0x0BFD36 */
            update_axis(m, r);
            r->d[0] = rd8(m, a6 + 0x22u);                             /* 0x0BFD3A–0x0BFD3C */
            uint32_t handler = rd32(m, 0x0BFD4Eu + 4u * r->d[0]);     /* 0x0BFD40 */
            push_long(m, r, 0x0BFD46u);
            switch (handler) {
            case 0x0BFD7Au: move_x(m, r); break;
            case 0x0BFDA0u: move_y(m, r); break;
            default: return -1;
            }
        }
    }
    push_long(m, r, 0x0BFD4Cu);                                       /* 0x0BFD46–0x0BFD48 */
    update_animation(m, r);
    r->a[7] += 4u;                                                     /* 0x0BFD4C */
    return 0;
}
