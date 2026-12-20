/* ROM 0x02B174: CPU fighter picks an action (random) and starts it */
#include "kk_auto.h"

/* 0x02A96A up to the first yield inside 0x02A8A2 */
static void sub_02A96A(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);   /* 0x02A96A */
    r->d[1] = 7u;                                  /* 0x02A96E moveq #8 ; 0x02A970 subq */
    push_long(m, r, 0x02A97Au);                    /* 0x02A976 jsr $2a8a2 */
    push_word(m, r, 1u);                           /* 0x02A8A2 */
    push_long(m, r, 0x02A8AAu);                    /* 0x02A8A6 jsr $a86 */
    r->pc = 0x000A86u;
}

int Kk_02B174(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a5 = r->a[5];
    int i;

    if (r->pc != 0x02B174u) return -1;
    r->a[4] = rd32(m, r->a[7]);                    /* 0x02B174 */
    r->a[7] += 4u;

    if ((rd8(m, rd32(m, a2 + 0x2Cu) + 1u) & 0x80u) ||   /* 0x02B178 */
        (rd8(m, rd32(m, a2 + 0x30u) + 1u) & 0x80u)) {   /* 0x02B182 */
        r->d[0] = set_word(r->d[0], 0x0Cu);        /* 0x02B1D2 */
        push_long(m, r, 0x02B1DCu);                /* 0x02B1D6 */
        sub_02A96A(m, r);
        return 0;
    }

    for (i = 0; i < 1000; i++) {
        if ((int8_t)rd8(m, a5 + 0x1398u) <= 0 &&   /* 0x02B18C */
            rd16(m, a5 + 0x13A6u) != 1u &&         /* 0x02B192 */
            (int16_t)rd16(m, a2 + 0x60u) <= 0x22) { /* 0x02B19A */
            push_long(m, r, 0x02B1A6u);            /* 0x02B1A2 */
            if (Kk_001FFA(m, r)) return -1;
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu)); /* 0x02B1A6 */
            if ((uint16_t)r->d[0] == 0u) {
                r->d[0] = set_word(r->d[0], 0x42u); /* 0x02B1AC */
                push_long(m, r, 0x02B1B6u);        /* 0x02B1B0 */
                sub_02A96A(m, r);
                return 0;
            }
        }
        push_long(m, r, 0x02B1BCu);                /* 0x02B1B8 */
        if (Kk_001FFA(m, r)) return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x02B1BC */
        if ((uint16_t)r->d[0] < 5u) {              /* 0x02B1C0 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Eu)); /* 0x02B1C6 */
            push_long(m, r, 0x02B1D0u);            /* 0x02B1CA */
            sub_02A96A(m, r);
            return 0;
        }
    }
    return -1;
}
