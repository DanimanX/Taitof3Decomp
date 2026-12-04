/* ROM 0x0DD046: set the movement flag and dispatch a phase of the boss entrance. */
#include "bb_auto.h"

/* ROM 0x0DD0D4: move right, then set up the next pass above the screen. */
static int phase_0DD0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);       /* 0x0DD0D4 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);       /* 0x0DD0DA */
    uint16_t x = (uint16_t)(rd16(m, a6 + 6u) + 8u);
    wr16(m, a6 + 6u, x);                             /* 0x0DD0E0 */
    if ((int16_t)x >= 0x1A8) {                        /* 0x0DD0E6-0x0DD0EC */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD0EE */
        wr16(m, a6 + 6u, 0xA0u);                    /* 0x0DD0F2 */
        wr16(m, a6 + 0xAu, 0xFFF0u);                 /* 0x0DD0F8 */
    }
    r->a[7] += 4u;                                   /* 0x0DD0FE */
    return 0;
}

/* ROM 0x0DD100: move down, then reset above the screen for the slow descent. */
static int phase_0DD100(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);       /* 0x0DD100 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);       /* 0x0DD106 */
    uint16_t y = (uint16_t)(rd16(m, a6 + 0xAu) + 8u);
    wr16(m, a6 + 0xAu, y);                            /* 0x0DD10C */
    if ((int16_t)y >= 0x160) {                        /* 0x0DD112-0x0DD118 */
        wr8(m, a6 + 0x73u, rd8(m, a6 + 0x73u) + 1u); /* 0x0DD11A */
        wr16(m, a6 + 6u, 0xA0u);                    /* 0x0DD11E */
        wr16(m, a6 + 0xAu, 0xFFF0u);                 /* 0x0DD124 */
        wr16(m, a6 + 0x5Au, 0xB0u);                 /* 0x0DD12A */
    }
    r->a[7] += 4u;                                   /* 0x0DD130 */
    return 0;
}

/* ROM 0x0DD132: descend half a pixel per tick and advance at the target row. */
static int phase_0DD132(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x40u);       /* 0x0DD132 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);       /* 0x0DD138 */
    uint32_t y = rd32(m, a6 + 0xAu) + 0x8000u;
    wr32(m, a6 + 0xAu, y);                           /* 0x0DD13E */
    r->d[0] = rd16(m, a6 + 0x5Au);                   /* 0x0DD146-0x0DD148 */
    if (r->d[0] == y >> 16) {                         /* 0x0DD14C-0x0DD150 */
        wr8(m, a6 + 0x73u, 0u);                     /* 0x0DD152 */
        wr8(m, a6 + 0x70u, rd8(m, a6 + 0x70u) + 1u); /* 0x0DD156 */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) & ~0x80u);  /* 0x0DD15A */
        wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x40u);  /* 0x0DD160 */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) & ~0x40u);  /* 0x0DD166 */
    }
    r->a[7] += 4u;                                   /* 0x0DD16C */
    return 0;
}

int Bb_0DD046(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x80u);       /* 0x0DD046 */
    r->d[0] = rd8(m, a6 + 0x73u);                    /* 0x0DD04C-0x0DD04E */
    push_long(m, r, 0x0DD058u);                       /* 0x0DD052 */
    switch (rd32(m, 0x0DD05Cu + 4u * r->d[0])) {
    case 0x0DD06Cu:
        /* 0x0DD06C (no capture reaches it yet, not counted): calls Line-A at 0x0DC8E0. */
        return -1;
    case 0x0DD0D4u: phase_0DD0D4(m, r); break;
    case 0x0DD100u: phase_0DD100(m, r); break;
    case 0x0DD132u: phase_0DD132(m, r); break;
    default: return -1;
    }
    r->a[7] += 4u;                                   /* 0x0DD058-0x0DD05A */
    return 0;
}
