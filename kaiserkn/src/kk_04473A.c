/* ROM 0x04473A: animation viewer input, bits 0 and 1 of D0 (step the mode $20(a2) forward or back through its handler table);
 * the other bits go on to 0x04474E. */
#include "kk_auto.h"

/* Handlers of the two tables; D7 selects one. */
static int run_handler(const f3mem_t *m, f3regs_t *r, uint32_t table)
{
    uint32_t handler = rd32(m, table + (uint32_t)(int32_t)(int16_t)r->d[7] * 4u);

    switch (handler) {
    case 0x000447A2u: return Kk_0447A2(m, r);
    case 0x000447AAu: return Kk_0447AA(m, r);
    case 0x000447B0u: return Kk_0447B0(m, r);
    case 0x000447B6u: return Kk_0447B6(m, r);
    case 0x000447BEu: return Kk_0447BE(m, r);
    case 0x000447E6u: return Kk_0447E6(m, r);
    case 0x000447EEu: return Kk_0447EE(m, r);
    case 0x000447F6u: return Kk_0447F6(m, r);
    case 0x000447FCu: return Kk_0447FC(m, r);
    default: return -1;
    }
}

int Kk_04473A(const f3mem_t *m, f3regs_t *r)
{
    /* DATA 0x044788-0x04479B: 5 handler addresses, base of the jmp ([$44788,pc,d7.w*4]) at 0x04479C */
    /* DATA 0x0447CC-0x0447DF: 5 handler addresses, base of the jmp ([$447cc,pc,d7.w*4]) at 0x0447E0 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[2] + 0x20u));              /* 0x04473A move.w $20(a2),d7 */
    if ((r->d[0] & 0x01u) != 0u)                                        /* 0x04473E btst #0,d0; 0x044742 bne $4479c */
        return run_handler(m, r, 0x00044788u);                          /* 0x04479C jmp ([$44788,pc,d7.w*4]) */
    if ((r->d[0] & 0x02u) != 0u)                                        /* 0x044746 btst #1,d0; 0x04474A bne $447e0 */
        return run_handler(m, r, 0x000447CCu);                          /* 0x0447E0 jmp ([$447cc,pc,d7.w*4]) */
    return Kk_04474E(m, r);
}
