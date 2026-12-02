/* ROM 0x0C1316: spawn a sparkle, remove its source, and advance the display slot */
#include "bb_auto.h"

static uint32_t low_word(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Bb_0C1316(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0 = r->a[0], a1 = r->a[1];
    wr32(m, sp - 20u, d0);
    wr32(m, sp - 16u, d1);
    wr32(m, sp - 12u, d2);
    wr32(m, sp - 8u, a0);
    wr32(m, sp - 4u, a1);                             /* 0x0C1316 */
    uint16_t index = rd16(m, a5 + 0x6E84u);            /* 0x0C131A */
    r->d[1] = low_word(d1, (uint16_t)(index * 24u + 0x68u)); /* 0x0C131E-0x0C1326 */
    r->d[2] = low_word(d2, (uint16_t)(index << 3));
    r->d[0] = rd16(m, enemy + 0x5Cu);                  /* 0x0C132A-0x0C132C */
    r->a[7] = sp - 26u;
    wr16(m, sp - 22u, (uint16_t)r->d[0]);              /* 0x0C1330 */
    wr16(m, sp - 24u, (uint16_t)r->d[1]);              /* 0x0C1332 */
    wr16(m, sp - 26u, rd16(m, enemy + 0xAu));          /* 0x0C1334 */
    push_long(m, r, 0x0C133Eu);                       /* 0x0C1338 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    wr32(m, enemy, 0);                                /* 0x0C1342 */
    index = rd16(m, a5 + 0x6E84u) + 1u;              /* 0x0C1344 */
    wr16(m, a5 + 0x6E84u, (int16_t)index >= 8 ? 0u : index); /* 0x0C1348-0x0C1350 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;                                    /* 0x0C1354 */
    r->a[7] = sp + 4u;                               /* 0x0C1358 */
    return 0;
}
