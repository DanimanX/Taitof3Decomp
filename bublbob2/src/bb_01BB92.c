/* ROM 0x01BB92: does the bubble SP+4 catch one of the 16 enemies at A5-0x3EB8
 * (0x80 apart; alive, not caught, not dying, catchable state)? On a box hit
 * (0x016ADE) the enemy is linked to the bubble and put in state 1. */
#include "bb_auto.h"

static void pushl(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }
int Bb_01BB92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 20u;
    uint32_t a1 = rd32(m, r->a[7] + 4u), a0 = r->a[5] - 0x3EB8u;
    uint32_t d2 = 0u;
    uint16_t d0 = 0x0Fu, d1;

    wr32(m, sp, r->d[0]); wr32(m, sp + 4u, r->d[1]); wr32(m, sp + 8u, r->d[2]); /* 0x01BB92 movem.l */
    wr32(m, sp + 12u, r->a[0]); wr32(m, sp + 16u, r->a[1]);
    r->a[7] = sp;
    for (;;) {
        if ((rd8(m, a0) & 0x80u) && !(rd8(m, a0 + 1u) & 0x40u) && !(rd8(m, a0 + 3u) & 0x80u)) { /* 0x01BBA4-0x01BBB6 */
            uint16_t s = rd16(m, a0 + 0x58u);

            if (rd16(m, a0 + 0x3Eu) != 0u || s == 0u || s == 4u || s == 5u) { /* 0x01BBC0-0x01BBDC */
                pushl(m, r, a0);               /* 0x01BBDE pea (a0) */
                pushl(m, r, a1);               /* 0x01BBE0 pea (a1) */
                r->a[7] -= 2u; wr16(m, r->a[7], 0u); /* 0x01BBE2 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; r->d[2] = d2;
                r->a[0] = a0; r->a[1] = a1;
                push_long(m, r, 0x0001BBECu);  /* 0x01BBE6 jsr 0x016ADE */
                Bb_016ADE(m, r);
                d1 = rd16(m, r->a[7]);         /* 0x01BBEC */
                r->a[7] += 0x0Au;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                if (d1 != 0u) {                /* 0x01BBF4: caught */
                    wr32(m, a1 + 0x22u, a0);   /* 0x01BBF6 */
                    wr32(m, r->a[5] + 0x2A4u + d2 * 4u, a1); /* 0x01BBFA */
                    wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) & ~0x40u)); /* 0x01BC00 */
                    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x40u)); /* 0x01BC06 */
                    wr16(m, a0 + 0x12u, (uint16_t)(rd16(m, a1 + 0x12u) - 2u)); /* 0x01BC0C-0x01BC12 */
                    wr16(m, a0 + 0x58u, 1u);   /* 0x01BC16 */
                    pushl(m, r, a0);           /* 0x01BC1C pea (a0) */
                    r->a[7] -= 2u; wr16(m, r->a[7], 0u); /* 0x01BC1E */
                    push_long(m, r, 0x0001BC28u); /* 0x01BC22 jsr 0x01BE54 */
                    Bb_01BE54(m, r);
                    r->a[7] += 6u;
                    pushl(m, r, a0);           /* 0x01BC2C */
                    r->a[7] -= 2u; wr16(m, r->a[7], 7u); /* 0x01BC2E */
                    push_long(m, r, 0x0001BC38u); /* 0x01BC32 jsr 0x01B308 */
                    Bb_01B308(m, r);
                    r->a[7] += 6u;
                    pushl(m, r, a0);           /* 0x01BC3C */
                    push_long(m, r, 0x0001BC44u); /* 0x01BC3E jsr 0x01B34E */
                    Bb_01B34E(m, r);
                    r->a[7] += 4u;
                    break;                     /* 0x01BC48 bra 0x01BC54 */
                }
            }
        }
        d2 += 1u;                              /* 0x01BC4A */
        a0 += 0x80u;
        d0 = (uint16_t)(d0 - 1u);              /* dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, sp); r->d[1] = rd32(m, sp + 4u); r->d[2] = rd32(m, sp + 8u); /* 0x01BC54 movem.l (a7)+ */
    r->a[0] = rd32(m, sp + 12u); r->a[1] = rd32(m, sp + 16u);
    r->a[7] = sp + 24u;                        /* rts */
    return 0;
}

