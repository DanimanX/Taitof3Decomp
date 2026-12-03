/* ROM 0x0B0402: replace each active enemy with an object of type SP+4. */
#include "bb_auto.h"

int Bb_0B0402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d6 = r->d[6], d7 = r->d[7], a2 = r->a[2];
    push_movem(m, r, 0x04C0u);                 /* 0x0B0402 movem.l d6-d7/a2 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[7] + 16u)); /* 0x0B0406 */
    r->a[2] = 0x404148u;                      /* 0x0B040A */
    r->d[7] = set_word(r->d[7], 15u);          /* 0x0B0410 */
    do {
        uint32_t enemy = r->a[2];
        if (rd8(m, enemy) & 0x80u) {           /* 0x0B0414-0x0B0418 */
            wr32(m, enemy, 0u);                /* 0x0B041A */
            push_word(m, r, (uint16_t)r->d[6]); /* 0x0B041C */
            push_word(m, r, rd16(m, enemy + 6u)); /* 0x0B041E */
            push_word(m, r, rd16(m, enemy + 0xAu)); /* 0x0B0422 */
            push_long(m, r, 0x0B042Au);        /* 0x0B0426 */
            if (Bb_0AFC24(m, r) < 0)
                return -1;
            r->a[7] += 6u;                     /* 0x0B042A */
        }
        r->a[2] += 0x80u;                      /* 0x0B042E */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x0B0434 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[2] = a2;
    r->a[7] += 16u;                            /* 0x0B0438-0x0B043C */
    return 0;
}
