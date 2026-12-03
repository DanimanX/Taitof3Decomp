/* ROM 0x0195C0: resume the player loop after the palette call, then
 * restore the caller's registers. */
#include "bb_auto.h"

int Bb_0195C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 0x10u;            /* 0x0195C0 adda.w */

    r->d[1] = rd32(m, sp);                    /* 0x0195C4 movem.l */
    r->d[2] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[2] = rd32(m, sp + 12u);
    sp += 16u;
    r->a[7] = sp;
    do {
        r->d[2]++;                            /* 0x0195C8 addq.l */
        r->a[0] += 0x80u;                     /* 0x0195CA lea */
        r->a[2] += 0x100u;                    /* 0x0195CE adda.w */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u)); /* 0x0195D2 dbra */
        if ((uint16_t)r->d[1] == 0xFFFFu)
            break;
        if (rd8(m, r->a[1]++) == 2u)           /* 0x01942C-0x019430 */
            return -1;                       /* 0x019434 active player path reaches Line-A at 0x0195BC. */
    } while (1);

    for (unsigned i = 0; i < 5; i++) {        /* 0x0195D6 movem.l */
        r->d[i] = rd32(m, sp + i * 4u);
        r->a[i] = rd32(m, sp + 20u + i * 4u);
    }
    r->pc = rd32(m, sp + 40u) & 0xFFFFFFu;   /* 0x0195DA rts */
    r->a[7] = sp + 44u;
    return 0;
}
