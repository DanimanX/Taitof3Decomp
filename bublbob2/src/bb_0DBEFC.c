/* ROM 0x0DBEFC: initialize the projectile and select its starting angle and mode.
 * Fixed: the prologue's movem.l {D0,A0} save and 0x0C95AA's movem.l {D0,D1,D2} save. */
#include "bb_auto.h"

/* ROM 0x0C95AA: take two timing values from the round-robin tables. */
static void next_timings(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], enemy = r->a[6];

    push_movem(m, r, 0x0007u);                  /* 0x0C95AA movem.l {D0,D1,D2},-(a7) */
    /* 0x0C95AA saves d0-d2. The computation below leaves them intact. */
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t cursor = a5 + 0x6EC8u + i;
        uint32_t table = 0x0C94F4u + 0x2Au * i;
        uint8_t index = rd8(m, cursor);
        uint16_t value;

        if ((int8_t)index > 0x14)                /* 0x0C95B2–0x0C95C6 */
            index = 0;
        value = rd16(m, table + 2u * index);    /* 0x0C95CA–0x0C95CE, 0x0C95E4–0x0C95E8 */
        if (value & 0x80u) {                    /* 0x0C95D4–0x0C95DC, 0x0C95EE–0x0C95F6 */
            index = 0;
            value = rd16(m, table);
        }
        wr16(m, enemy + 0x7Au - 2u * i, value); /* 0x0C95E0, 0x0C95FA */
        wr8(m, cursor, index + 1u);              /* 0x0C95FE–0x0C9602 */
    }
    r->d[0] = rd32(m, r->a[7]);                 /* 0x0C9606 movem.l (a7)+,{D0,D1,D2} */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                              /* 0x0C960A rts */
}

int Bb_0DBEFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_a0 = r->a[0];
    uint16_t sequence;
    uint8_t variant;

    push_movem(m, r, 0x0101u);                  /* 0x0DBEFC movem.l {D0,A0},-(a7) */
    wr16(m, enemy + 4u, 0x14u);                 /* 0x0DBF00 */
    wr16(m, enemy + 0x10u, 0);                  /* 0x0DBF06 */
    wr16(m, enemy + 0x12u, 0x80u);              /* 0x0DBF0C */
    wr8(m, enemy + 0xEu, 0xD0u);                /* 0x0DBF12 */
    wr16(m, enemy + 0x18u, 0x1C17u);            /* 0x0DBF18 */
    wr16(m, enemy + 0x16u, 6u);                 /* 0x0DBF1E */
    sequence = rd16(m, a5 + 0x6E7Au);           /* 0x0DBF24 */
    wr16(m, enemy + 0x12u, 0x80u + (sequence & 0x3Fu)); /* 0x0DBF28–0x0DBF2C */
    wr16(m, a5 + 0x6E7Au, sequence + 2u);       /* 0x0DBF30 */
    wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 0x80u); /* 0x0DBF34 */
    wr32(m, enemy + 0x66u, 0);                  /* 0x0DBF3A */
    wr32(m, enemy + 0x6Au, 0);                  /* 0x0DBF3E */
    wr16(m, enemy + 0x60u, 8u);                 /* 0x0DBF42 */
    variant = rd8(m, enemy + 0x72u);             /* 0x0DBF48–0x0DBF4A */
    r->d[0] = variant;
    wr8(m, enemy + 0x64u, rd8(m, 0x0DC3D0u + 2u * variant)); /* 0x0DBF4E */
    wr8(m, enemy + 0x65u, rd8(m, 0x0DC3D1u + 2u * variant)); /* 0x0DBF58 */
    wr8(m, a5 + 0x6E97u, rd8(m, a5 + 0x6E97u) + 1u); /* 0x0DBF62 */
    push_long(m, r, 0x0DBF6Cu);                 /* 0x0DBF66 */
    next_timings(m, r);
    push_long(m, r, enemy);                     /* 0x0DBF6C */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 4u);                       /* 0x0DBF6E */
    push_long(m, r, 0x0DBF78u);                 /* 0x0DBF72 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                              /* 0x0DBF78 */
    r->d[0] = saved_d0;
    r->a[0] = saved_a0;                         /* 0x0DBF7C */
    r->a[7] = sp + 4u;                          /* 0x0DBF80 */
    return 0;
}
