/* ROM 0x0A82B6: run the 3-step turn-around oscillation (+0x66/+0x67), then record waypoint via 0x0A8800 and jump via 0x01C132. */
#include "bb_auto.h"

/* ROM 0x0A8800: save current (X, Y) into (+0x68, +0x6A) and set pending check flag (+0x65 bit 6 or +0x64 bit 6 if +0x6C == 5). */
static void h_0A8800(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x6Cu) == 5u) {                    /* 0x0A8800-0x0A8806 */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x40u)); /* 0x0A881C */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));      /* 0x0A8822 */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8828 */
        wr8(m, a6 + 0x6Cu, 0u);                        /* 0x0A882E */
    } else {
        wr8(m, a6 + 0x65u, (uint8_t)(rd8(m, a6 + 0x65u) | 0x40u)); /* 0x0A8808 */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x06u));      /* 0x0A880E */
        wr16(m, a6 + 0x6Au, rd16(m, a6 + 0x0Au));      /* 0x0A8814 */
    }
    r->a[7] += 4u;                                     /* 0x0A881A / 0x0A8832 rts */
}

int Bb_0A82B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t t;

    if (!(rd8(m, a6 + 0x64u) & 0x01u)) {               /* 0x0A82B6-0x0A82BC */
        wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) | 0x01u)); /* 0x0A82BE */
        wr8(m, a6 + 0x66u, 3u);                        /* 0x0A82C4 */
        wr8(m, a6 + 0x67u, 0x0Au);                     /* 0x0A82CA */
    }
    t = (uint8_t)(rd8(m, a6 + 0x67u) - 1u);            /* 0x0A82D0 */
    wr8(m, a6 + 0x67u, t);
    if (t != 0u) {                                     /* 0x0A82D4 beq */
        r->a[7] += 4u;                                 /* 0x0A82D6 rts */
        return 0;
    }
    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A82D8 */
    wr8(m, a6 + 0x67u, 0x0Au);                         /* 0x0A82DE */
    t = (uint8_t)(rd8(m, a6 + 0x66u) - 1u);            /* 0x0A82E4 */
    wr8(m, a6 + 0x66u, t);
    if (t != 0u) {                                     /* 0x0A82E8 beq */
        r->a[7] += 4u;                                 /* 0x0A82EA rts */
        return 0;
    }
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x01u)); /* 0x0A82EC */
    wr8(m, a6 + 0x66u, 0u);                            /* 0x0A82F2 */
    wr8(m, a6 + 0x67u, 0u);                            /* 0x0A82F6 */
    wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) ^ 0x01u)); /* 0x0A82FA */
    push_long(m, r, 0x000A8304u);                      /* 0x0A8300 bsr.w $a8800 */
    h_0A8800(m, r);
    push_long(m, r, a6);                               /* 0x0A8304 pea (a6) */
    push_word(m, r, 0u);                               /* 0x0A8306 move.w #0,-(a7) */
    push_long(m, r, 0x000A8310u);                      /* 0x0A830A jsr $1c132 */
    if (Bb_01C132(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x0A8310 */
    r->a[7] += 4u;                                     /* 0x0A8314 rts */
    return 0;
}
