/* ROM 0x000F94: complete 68020 exception stack frame from saved SR at A5-0x250C and fall into TRAP #2 handler 0x000F9E. */
#include "pb_auto.h"

/* ROM 0x000F9E: TRAP #2 handler; clear task bits in A5-0x29B8 matching mask at SP+8 (preserving bit 0 and current task bit A5-0x29BA). */
static int sub_000F9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t d0;
    uint16_t d1w;

    r->sr |= 0x0700u;                               /* 0x000F9E ori.w #$700, sr */
    r->a[7] = save_sp;                              /* 0x000FA2 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);                  /* 0x000FA6 move.l $10(a7), d0 */
    d1w = rd16(m, a5 - 0x29BAu);                    /* 0x000FAA move.w -$29ba(a5), d1 */
    d0 &= ~(1u << (d1w & 31u));                     /* 0x000FAE bclr d1, d0 */
    d0 &= 0xFFFFFFFEu;                              /* 0x000FB0 andi.l #$fffffffe, d0 */
    d0 = ~d0;                                       /* 0x000FB6 not.l d0 */
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0); /* 0x000FB8 and.l d0, -$29b8(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x000FBC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, sp);                            /* 0x000FC0 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}

int Pb_000F94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t saved_sr = rd16(m, r->a[5] - 0x250Cu);

    wr16(m, sp + 2u, 0u);                           /* 0x000F94 clr.w $2(a7) */
    r->a[7] = sp - 2u;                              /* 0x000F98 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x000F9A move.w -$250c(a5), -(a7) */

    return sub_000F9E(m, r);                        /* 0x000F9E TRAP #2 handler */
}
