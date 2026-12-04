/* ROM 0x0DCF56: dispatch the falling, pause, and bounce phases. */
#include "bb_auto.h"

/* ROM 0x0DCF72: fall with acceleration until landing or passing the lower edge. */
static int fall(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    if ((int16_t)rd16(m, a6 + 0xAu) > 0xD8 || (rd8(m, a6 + 2u) & 2u)) { /* 0x0DCF72-0x0DCF80 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DCF82 */
        wr32(m, a6 + 0x26u, 0x0DC5E4u);             /* 0x0DCF86 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));   /* 0x0DCF8E */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0DCF94 */
        wr8(m, a6 + 0xEu, 0xAAu);                   /* 0x0DCF98 */
        wr16(m, a6 + 0x68u, 0x10u);                 /* 0x0DCF9E */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);   /* 0x0DCFA4-0x0DCFAA */
    } else {
        uint32_t velocity = rd32(m, a6 + 0x6Cu) + 0x800u;
        wr32(m, a6 + 0x6Cu, velocity);               /* 0x0DCFAC */
        r->d[0] = velocity;                          /* 0x0DCFB4 */
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) + velocity); /* 0x0DCFB8 */
    }
    r->a[7] += 4u;                                   /* 0x0DCFBC */
    return 0;
}

/* ROM 0x0DCFBE: wait, then initialize the bounce velocities. */
static int pause_before_bounce(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t timer = (uint16_t)(rd16(m, a6 + 0x68u) - 1u);
    wr16(m, a6 + 0x68u, timer);                       /* 0x0DCFBE */
    if (timer & 0x8000u) {                           /* 0x0DCFC2 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DCFC4 */
        wr32(m, a6 + 0x68u, 0x10000u);               /* 0x0DCFC8 */
        if (rd8(m, a6 + 3u) & 1u)                   /* 0x0DCFD0-0x0DCFD6 */
            wr32(m, a6 + 0x68u, 0xFFFF0000u);       /* 0x0DCFD8 */
        wr32(m, a6 + 0x6Cu, 0xA0000u);               /* 0x0DCFDC */
    }
    r->a[7] += 4u;                                   /* 0x0DCFE4 */
    return 0;
}

/* ROM 0x0DCFE6: move through the bounce, reversing horizontal speed at walls. */
static int bounce(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);       /* 0x0DCFE6 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);       /* 0x0DCFEC */
    if ((int16_t)rd16(m, a6 + 0xAu) >= 0x108) {      /* 0x0DCFF2-0x0DCFF8 */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DCFFA */
        wr8(m, a6 + 0x73u, 0u);                     /* 0x0DCFFE */
        wr32(m, a6 + 0x68u, 0u);                    /* 0x0DD002 */
        wr32(m, a6 + 0x6Cu, 0u);                    /* 0x0DD006-0x0DD00A */
    } else {
        uint32_t vx = rd32(m, a6 + 0x68u);           /* 0x0DD00C */
        uint8_t wall = vx & 0x80000000u ? 8u : 4u;   /* 0x0DD010 */
        if (rd8(m, a6 + 1u) & wall) {                /* 0x0DD012-0x0DD028 */
            vx = 0u - vx;
            wr32(m, a6 + 0x68u, vx);
        }
        r->d[0] = vx;                                /* 0x0DD02C */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);     /* 0x0DD030 */
        uint32_t vy = rd32(m, a6 + 0x6Cu) - 0x4000u;
        wr32(m, a6 + 0x6Cu, vy);                     /* 0x0DD034 */
        r->d[0] = vy;                                /* 0x0DD03C */
        wr32(m, a6 + 0xAu, rd32(m, a6 + 0xAu) - vy); /* 0x0DD040 */
    }
    r->a[7] += 4u;                                   /* 0x0DD044 */
    return 0;
}

int Bb_0DCF56(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[6] + 0x73u);              /* 0x0DCF56-0x0DCF58 */
    push_long(m, r, 0x0DCF62u);                       /* 0x0DCF5C */
    switch (rd32(m, 0x0DCF66u + 4u * r->d[0])) {
    case 0x0DCF72u: fall(m, r); break;
    case 0x0DCFBEu: pause_before_bounce(m, r); break;
    case 0x0DCFE6u: bounce(m, r); break;
    default: return -1;
    }
    r->a[7] += 4u;                                   /* 0x0DCF62-0x0DCF64 */
    return 0;
}
