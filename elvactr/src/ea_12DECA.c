/* ROM 0x12DECA: copy palette block 0x12E0EA (two longs) into palette RAM at
 * 0x443C00, then 30 more longs from 0x12E0F2 + (A5+0x34C4)*4. Skipped entirely
 * when the word at 0x1FFFFE reads 2 (both comparisons test that same word and
 * both LEA arms load the same destination, so the second test folds away). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_12DECA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    /* 0x12DECA/0x12DED6 cmpi.w #$2,$1ffffe.l ; 0x12DED2 beq.w $12df0a */
    if (rd16(m, 0x1FFFFEu) == 2u) {
        r->a[7] += 4u;                             /* 0x12DF0A rts */
        return 0;
    }

    r->a[0] = 0x00443C00u;                         /* 0x12DEE2/0x12DEEC lea.l */
    r->a[1] = 0x0012E0EAu;                         /* 0x12DEF2 lea $12e0ea(pc),a1 */
    wr32(m, r->a[0], rd32(m, r->a[1]));            /* 0x12DEF6 move.l (a1)+,(a0)+ */
    r->a[0] += 4u;
    r->a[1] += 4u;
    wr32(m, r->a[0], rd32(m, r->a[1]));            /* 0x12DEF8 move.l (a1)+,(a0)+ */
    r->a[0] += 4u;
    r->a[1] += 4u;

    r->d[0] = wset(r->d[0], rd16(m, a5 + 0x34C4u)); /* 0x12DEFA move.w $34c4(a5),d0 */
    r->a[1] += (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4); /* 0x12DEFE */
    r->d[0] = 0x1Du;                               /* 0x12DF02 moveq #$1d,d0 */
    for (;;) {
        wr32(m, r->a[0], rd32(m, r->a[1]));        /* 0x12DF04 move.l (a1)+,(a0)+ */
        r->a[0] += 4u;
        r->a[1] += 4u;
        /* 0x12DF06 dbra d0,$12df04 */
        {
            uint16_t c = (uint16_t)((uint16_t)r->d[0] - 1u);

            r->d[0] = wset(r->d[0], c);
            if (c == 0xFFFFu)
                break;
        }
    }
    r->a[7] += 4u;                                 /* 0x12DF0A rts */
    return 0;
}
