/* ROM 0x12DF0C: second half of the palette block copy - the two longs at
 * 0x12E1E6 go to palette RAM 0x443C80, then 30 more longs from
 * 0x12E1EE + (A5+0x34C8)*4. Skipped entirely when the word at 0x1FFFFE reads 2
 * (both comparisons test that same word and both LEA arms load the same
 * destination, so the second test folds away). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_12DF0C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    /* 0x12DF0C/0x12DF18 cmpi.w #$2,$1ffffe.l ; 0x12DF14 beq.w $12df4c */
    if (rd16(m, 0x1FFFFEu) == 2u) {
        r->a[7] += 4u;                             /* 0x12DF4C rts */
        return 0;
    }

    r->a[0] = 0x00443C80u;                         /* 0x12DF24/0x12DF2E lea.l */
    r->a[1] = 0x0012E1E6u;                         /* 0x12DF34 lea $12e1e6(pc),a1 */
    wr32(m, r->a[0], rd32(m, r->a[1]));            /* 0x12DF38 move.l (a1)+,(a0)+ */
    r->a[0] += 4u;
    r->a[1] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));            /* 0x12DF3A move.l (a1)+,(a0)+ */
    r->a[0] += 4u;
    r->a[1] += 4u;

    r->d[0] = wset(r->d[0], rd16(m, a5 + 0x34C8u)); /* 0x12DF3C move.w $34c8(a5),d0 */
    r->a[1] += (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4); /* 0x12DF40 */
    r->d[0] = 0x1Du;                               /* 0x12DF44 moveq #$1d,d0 */
    for (;;) {
        wr32(m, r->a[0], rd32(m, r->a[1]));        /* 0x12DF46 move.l (a1)+,(a0)+ */
        r->a[0] += 4u;
        r->a[1] += 4u;
        /* 0x12DF48 dbra d0,$12df46 */
        {
            uint16_t c = (uint16_t)((uint16_t)r->d[0] - 1u);

            r->d[0] = wset(r->d[0], c);
            if (c == 0xFFFFu)
                break;
        }
    }
    r->a[7] += 4u;                                 /* 0x12DF4C rts */
    return 0;
}
