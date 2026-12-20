/* ROM 0x02C378: pick a taunt/idle action (random 0x2E..0x32, or 7 if either opponent flag is set) and yield. */
/*
 * seg.py cap 02C378 all
 * Segment: entry -> the jsr $A86 inside 0x02A8A2 (called from 0x02A96A).
 */
#include "kk_auto.h"

/* ROM 0x02A96A: store the action id and enter the 7-frame wait loop, up to its first yield. */
static int start_action(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                      /* 0x02A96A */
    r->d[1] = 7u;                                                     /* 0x02A96E, 0x02A970, 0x02A972 */
    push_long(m, r, 0x02A97Au);                                       /* 0x02A976 jsr $2a8a2 */
    push_word(m, r, 1u);                                              /* 0x02A8A2 */
    push_long(m, r, 0x02A8AAu);                                       /* 0x02A8A6 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_02C378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc != 0x02C378u) return -1;

    r->a[4] = rd32(m, r->a[7]);                                       /* 0x02C378 movem.l (a7)+, a4 */
    r->a[7] += 4u;

    if (!(rd8(m, rd32(m, a2 + 0x2Cu) + 1u) & 0x80u) &&                /* 0x02C37C, 0x02C384 */
        !(rd8(m, rd32(m, a2 + 0x30u) + 1u) & 0x80u)) {                /* 0x02C386, 0x02C38E */
        do {
            push_long(m, r, 0x02C394u);                               /* 0x02C390 jsr $1ffa */
            if (Kk_001FFA(m, r) != 0) return -1;
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));    /* 0x02C394 */
        } while ((int16_t)r->d[0] >= 5);                              /* 0x02C398, 0x02C39C */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu));     /* 0x02C39E */
        push_long(m, r, 0x02C3A8u);                                   /* 0x02C3A2 */
        return start_action(m, r);
    }
    r->d[0] = 7u;                                                     /* 0x02C3AA */
    push_long(m, r, 0x02C3B2u);                                       /* 0x02C3AC */
    return start_action(m, r);
}
