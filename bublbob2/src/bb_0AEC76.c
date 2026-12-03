/* ROM 0x0AEC76: track the last three pickups and spawn a bonus on a match. */
#include "bb_auto.h"

int Bb_0AEC76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t history = a5 + 0x160u;
    for (uint32_t i = 0; i < 3u; i++)                 /* 0x0AEC76–0x0AEC88 */
        wr8(m, history + i, rd8(m, history + i + 1u)); /* 0x0AEC7C */
    uint16_t kind = (rd16(m, a4 + 0x22u) - 0x10Cu) & 0xFu; /* 0x0AEC8C–0x0AEC94 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | kind;
    wr8(m, history + 2u, (uint8_t)kind);              /* 0x0AEC98 */

    uint16_t slot = 2u;                               /* 0x0AEC9C */
    do {
        if ((uint8_t)kind != rd8(m, history + slot)) { /* 0x0AECA0–0x0AECA6 */
            r->d[5] = (r->d[5] & 0xFFFF0000u) | slot;
            goto finish;
        }
    } while (slot-- != 0u);                           /* 0x0AECA8 */

    slot = (uint16_t)(kind - 1u);                     /* 0x0AECAC–0x0AECAE */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | slot;
    if (rd8(m, a5 + 0x6A4Cu + (int32_t)(int16_t)slot) != 0u) { /* 0x0AECB0–0x0AECB6 */
        kind += 12u;                                 /* 0x0AECB8 */
        if (kind > 20u)                               /* 0x0AECBC–0x0AECC0 */
            kind = 19u;                              /* 0x0AECC2 */
    }
    wr32(m, history, 0u);                            /* 0x0AECC6 */
    uint16_t bonus = rd16(m, 0x0AECFAu + 2u * kind);  /* 0x0AECCA */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | bonus;
    r->a[7] -= 2u;
    wr16(m, r->a[7], bonus);                          /* 0x0AECD0 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], rd16(m, a4 + 6u));               /* 0x0AECD2 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], rd16(m, a4 + 0xAu));             /* 0x0AECD6 */
    push_long(m, r, 0x0AECE0u);                       /* 0x0AECDA */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                   /* 0x0AECE0 */
    if (!(r->sr & 1u)) {                              /* 0x0AECE4 */
        wr32(m, r->a[3] + 0x2Cu, 0u);                /* 0x0AECE6 */
        wr32(m, r->a[3] + 0x28u, 0xFFFA0000u);       /* 0x0AECEA */
    }

finish:
    wr8(m, a5 + 0x6CE2u, (uint8_t)(rd8(m, a5 + 0x6CE2u) + 1u)); /* 0x0AECF2 */
    wr32(m, a4, 0u);                                  /* 0x0AECF6 */
    r->a[7] += 4u;                                    /* 0x0AECF8 */
    return 0;
}
