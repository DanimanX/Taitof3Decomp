/* ROM 0x0CC0FC: boss spin/bounce sweep: advance position by angle +0x62 at
 * speed 0x20, sweep +0x62 up/down per +0x73, bounce on +0x1 bits 2/3, and
 * advance +0x67 when +0x62 == 0xC0. */
#include "bb_auto.h"

int Bb_0CC0FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint8_t ang;
    uint32_t d0, d1;

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CC0FC */
    wr16(m, a6 + 0x16u, 6u);                   /* 0x0CC102 */
    ang = rd8(m, a6 + 0x62u);                  /* 0x0CC108-0x0CC10A */
    r->d[0] = (uint32_t)ang;
    r->a[7] -= 2u; wr16(m, r->a[7], ang);      /* 0x0CC10E */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0020u);  /* 0x0CC110 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0CC114 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0CC11A */
    push_long(m, r, 0x000CC126u);              /* 0x0CC120 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);                /* 0x0CC126 */
    d1 = rd32(m, r->a[7]);                     /* 0x0CC12A */
    r->a[7] += 0x0Cu;                          /* 0x0CC12C */
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);   /* 0x0CC130 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1); /* 0x0CC134 */

    if (rd8(m, a6 + 0x73u) == 0u)              /* 0x0CC138 */
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) + 1u)); /* 0x0CC13E */
    else
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) - 1u)); /* 0x0CC144 */

    if (rd8(m, a6 + 1u) & 8u) {                /* 0x0CC148 btst #3,$1(a6) ; beq */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0); /* 0x0CC150 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d1); /* 0x0CC154 */
        wr8(m, a6 + 0x62u, 0x40u);             /* 0x0CC158 */
        wr8(m, a6 + 0x73u, 1u);                /* 0x0CC15E */
    }
    if (rd8(m, a6 + 1u) & 4u) {                /* 0x0CC164 btst #2,$1(a6) ; beq */
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) - d0); /* 0x0CC16C */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - d1); /* 0x0CC170 */
        wr8(m, a6 + 0x62u, 0x40u);             /* 0x0CC174 */
        wr8(m, a6 + 0x73u, 0u);                /* 0x0CC17A */
    }
    if (rd8(m, a6 + 0x62u) == 0xC0u)           /* 0x0CC17E */
        wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u)); /* 0x0CC186 */
    r->a[7] += 4u;                             /* 0x0CC18A rts */
    return 0;
}
