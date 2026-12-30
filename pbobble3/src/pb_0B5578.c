/* ROM 0x0B5578: choose target angle from matching cluster candidates (branch thunk to 0x0B5614). */
#include "pb_auto.h"

/* ROM 0x0B5614: choose target angle from matching cluster candidates with max +2 score and min +6 distance. */
static int sub_0B5614(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u; /* 0x0B5614..0x0B5624 */
    uint16_t cnt = rd16(m, a0 + 0xA6u);             /* 0x0B562A move.w $a6(a0), d0 */
    uint16_t d0w, d1w;
    uint8_t d2b = (uint8_t)r->d[2];
    uint8_t d3b = (uint8_t)r->d[3];

    if (cnt == 0u) {                                /* 0x0B562E beq.w $b5698 */
        wr8(m, a0 + 0xA6u, 0u);                     /* 0x0B5698 clr.b $a6(a0) */
        r->d[0] = set_word(r->d[0], 0u);
        r->a[1] = a1;
        r->a[7] += 4u;                              /* 0x0B569C rts */
        return 0;
    }

    d0w = (uint16_t)(cnt - 1u);                     /* 0x0B5632 subi.w #$1, d0 */
    d3b = rd8(m, a1 + 2u);                          /* 0x0B5636..0x0B5640 move.b $2(a1), d3 */
    a1 += 0x10u;                                    /* 0x0B5644 adda.l #$10, a1 */
    while (d0w != 0u) {                             /* 0x0B564A dbra d0, $b5638 */
        d0w = (uint16_t)(d0w - 1u);
        d2b = rd8(m, a1 + 2u);                      /* 0x0B5638 move.b $2(a1), d2 */
        if (d2b > d3b) {                            /* 0x0B563C..0x0B563E cmp.b d2, d3 ; bcc.b $b5644 */
            d3b = d2b;                              /* 0x0B5640 */
        }
        a1 += 0x10u;
    }

    a1 = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? 0x0041E7F0u : 0x0041D7F0u; /* 0x0B564E..0x0B565E */
    d0w = (uint16_t)(rd16(m, a0 + 0xA6u) - 1u);     /* 0x0B5664..0x0B5668 */
    d1w = 0x1000u;                                  /* 0x0B566C move.w #$1000, d1 */
    do {                                            /* 0x0B5670..0x0B568E */
        d2b = rd8(m, a1 + 2u);
        if (d2b == d3b) {
            uint16_t dist = rd16(m, a1 + 6u);       /* 0x0B5678 move.w $6(a1), d2 */
            r->d[2] = set_word(r->d[2], dist);
            if (dist <= d1w) {                      /* 0x0B567C..0x0B567E cmp.w d2, d1 ; bcs.b $b5688 */
                d1w = dist;                         /* 0x0B5680 */
                wr8(m, a0 + 0xA6u, rd8(m, a1));     /* 0x0B5684 move.b (a1), $a6(a0) */
            }
        } else {
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        }
        a1 += 0x10u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    if (d1w == 0x1000u) {                           /* 0x0B5692..0x0B5696 */
        wr8(m, a0 + 0xA6u, 0u);                     /* 0x0B5698 clr.b $a6(a0) */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0B569C rts */
    return 0;
}

int Pb_0B5578(const f3mem_t *m, f3regs_t *r)
{
    return sub_0B5614(m, r);                        /* 0x0B5578 bra.w $b5614 */
}
