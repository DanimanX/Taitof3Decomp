/* ROM 0x0D1914: spawn boss HP indicator effect 0x2D via 0x042694 on timer
 * A5+0x6F19 when A5+0x6F15 is clear (reset if A5+0x6F17 is set). */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect spawner 0x2D (Bb_0C8DEA) via table 0x0426DE. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d[5] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4] };
    uint32_t sv_a[4] = { r->a[0], r->a[1], r->a[2], r->a[6] };
    uint16_t d0 = rd16(m, sp + 4u), d3;
    uint32_t a6 = rd32(m, sp + 6u);
    uint32_t d2 = rd32(m, sp + 0x0Au);
    uint32_t d1 = rd32(m, sp + 0x0Eu);
    uint32_t a0 = 0x000426DEu + (uint32_t)d0 * 8u;
    uint32_t a1 = rd32(m, a0);
    uint32_t target = rd32(m, a0 + 4u);
    uint32_t extra = sp + 0x12u;
    uint16_t d4 = 0x0012u;
    int i;

    r->a[7] -= 36u;
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 4; i++)
        wr32(m, r->a[7] + 20u + (uint32_t)i * 4u, sv_a[i]);

    d3 = rd16(m, extra);
    extra += 2u;
    if (d3 > 0u) {
        uint16_t cnt = (uint16_t)(d3 - 1u);
        uint32_t src = extra + (uint32_t)cnt * 2u + 2u;
        for (;;) {
            src -= 2u;
            push_word(m, r, rd16(m, src));
            d4 = (uint16_t)(d4 + 2u);
            if (cnt-- == 0u)
                break;
        }
    }
    r->a[6] = a6;
    r->a[0] = a0 + 4u;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, a6);
    push_long(m, r, a1);
    push_long(m, r, d1);
    push_long(m, r, d2);
    push_word(m, r, d0);
    push_long(m, r, 0x000426D6u);
    if (target == 0x000C8DEAu) {
        if (Bb_0C8DEA(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    r->a[7] += (uint32_t)d4;
    for (i = 0; i < 5; i++)
        r->d[i] = sv_d[i];
    r->a[0] = sv_a[0];
    r->a[1] = sv_a[1];
    r->a[2] = sv_a[2];
    r->a[6] = sv_a[3];
    r->a[7] += 36u;
    r->a[7] += 4u;
    return 0;
}

int Bb_0D1914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x6F17u) != 0u)            /* 0x0D1914-0x0D1918 */
        wr8(m, a5 + 0x6F15u, 0u);              /* 0x0D191A */
    if (rd8(m, a5 + 0x6F15u) == 0u) {          /* 0x0D191E-0x0D1922 */
        uint8_t t = (uint8_t)(rd8(m, a5 + 0x6F19u) - 1u);

        wr8(m, a5 + 0x6F19u, t);               /* 0x0D1924 */
        if (t & 0x80u) {                       /* 0x0D1928 bpl */
            wr8(m, a5 + 0x6F19u, 0x10u);       /* 0x0D192A */
            wr8(m, a5 + 0x6F15u, 1u);          /* 0x0D1930 */
            push_word(m, r, 0u);               /* 0x0D1936 */
            push_long(m, r, 0u);               /* 0x0D193A */
            push_long(m, r, 0u);               /* 0x0D1940 */
            push_long(m, r, r->a[6]);          /* 0x0D1946 */
            push_word(m, r, 0x002Du);          /* 0x0D1948 */
            push_long(m, r, 0x000D1952u);      /* 0x0D194C jsr $42694 */
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;                  /* 0x0D1952 lea $10(a7),a7 */
        }
    }
    r->a[7] += 4u;                             /* 0x0D1956 rts */
    return 0;
}
