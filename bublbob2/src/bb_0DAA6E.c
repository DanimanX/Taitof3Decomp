/* ROM 0x0DAA6E: on timer expiry, scan up to five map cells in the facing direction.
 * Fixed: 0x2160 now writes its movem.l {D0,A0} stack save. */
#include "bb_auto.h"

/* ROM 0x002160: read a map cell indexed by the stack row and column. */
static int step_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                            /* 0x002160 */
    push_long(m, r, r->a[0]);                         /* 0x002160 movem.l {D0,A0},-(a7) */
    push_long(m, r, r->d[0]);
    uint32_t map = rd32(m, sp + 4u);                  /* 0x002164 */
    uint16_t cell = (uint16_t)(rd16(m, sp + 10u) * 36u + rd16(m, sp + 12u)); /* 0x002168-0x002170 */

    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)cell)); /* 0x002174-0x00217C */
    r->a[7] += 8u;                                    /* 0x002180 movem.l (a7)+,{D0,A0} */
    r->a[7] += 4u;                                    /* 0x002184 rts */
    return 0;
}

/* Push the four arguments used by the two map scans. */
static uint16_t read_cell(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    push_word(m, r, col);                             /* 0x0DAAA8 / 0x0DAB58 / 0x0DABB6 */
    push_word(m, r, row);                             /* 0x0DAAAA / 0x0DAB64 / 0x0DABC2 */
    push_word(m, r, 0u);                              /* 0x0DAAAC / 0x0DAB66 / 0x0DABC4 */
    push_long(m, r, r->a[5] - 0xAD8u);               /* 0x0DAAB0 / 0x0DAB6A / 0x0DABC8 */
    push_long(m, r, ret);                             /* 0x0DAAB4 / 0x0DAB6E / 0x0DABCC */
    step_002160(m, r);
    uint16_t result = rd16(m, r->a[7] + 4u);          /* 0x0DAABA / 0x0DAB74 / 0x0DABD2 */
    r->a[7] += 10u;                                   /* 0x0DAABE / 0x0DAB78 / 0x0DABD6 */
    return result;
}

int Bb_0DAA6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];

    if (rd8(m, obj + 0x6Cu) == 3u)                    /* 0x0DAA6E-0x0DAA74 */
        goto done;

    uint16_t timer = (uint16_t)(rd16(m, obj + 0x76u) - 1u);

    wr16(m, obj + 0x76u, timer);                      /* 0x0DAA76 */
    if (!(timer & 0x8000u))                           /* 0x0DAA7A */
        goto done;

    timer = rd16(m, obj + 0x7Au) >> 2;               /* 0x0DAA7C-0x0DAA80 */
    r->d[0] = set_word(r->d[0], timer);
    wr16(m, obj + 0x76u, timer);                      /* 0x0DAA82 */
    if (rd8(m, obj + 0x66u) == 0u)                    /* 0x0DAA86-0x0DAA8A */
        r->d[4] = 1u;                                /* 0x0DAA8C-0x0DAA8E */
    else
        r->d[4] = set_word(r->d[4], 0xFFFFu);         /* 0x0DAA90 */

    uint16_t col = (uint16_t)((rd16(m, obj + 6u) >> 3) - 2u); /* 0x0DAA94-0x0DAA9A */
    uint16_t row = (uint16_t)((rd16(m, obj + 0xAu) >> 3) - 1u); /* 0x0DAA9C-0x0DAAA2 */

    r->d[0] = set_word(r->d[0], col);
    r->d[1] = set_word(r->d[1], row);
    r->d[2] = set_word(r->d[2], 4u);                  /* 0x0DAAA4 */
    for (int i = 4; i >= 0; --i) {                    /* 0x0DAAA8-0x0DAAC8 */
        uint16_t cell = read_cell(m, r, col, row, 0x0DAABAu);

        r->d[3] = set_word(r->d[3], cell);            /* 0x0DAABA */
        if (cell != 0u)                               /* 0x0DAAC2-0x0DAAC4 */
            goto done;
        col = (uint16_t)(col + r->d[4]);              /* 0x0DAAC6 */
        r->d[0] = set_word(r->d[0], col);
        r->d[2] = set_word(r->d[2], (uint16_t)(i - 1)); /* 0x0DAAC8 */
    }
    wr8(m, obj + 0x6Cu, 3u);                         /* 0x0DAACC */
    wr8(m, obj + 0x6Eu, 0u);                         /* 0x0DAAD2 */
done:
    r->a[7] += 4u;                                    /* 0x0DAAD6 */
    return 0;
}
