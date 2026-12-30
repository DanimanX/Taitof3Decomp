/* ROM 0x00134E: TRAP #11 handler; register task slot header and entry pointer in A5-0x29A8 table. */
#include "pb_auto.h"

int Pb_00134E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint16_t d0w;
    uint32_t a4;
    uint32_t d1;
    uint16_t d2w;
    uint32_t slot_addr;

    r->sr |= 0x0700u;                                   /* 0x00134E ori.w #$700, sr */

    r->a[7] = save_sp;                                  /* 0x001352 movem.l d0-d2/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[4]);

    d0w = (uint16_t)(rd32(m, save_sp + 0x18u) & 0x1Fu); /* 0x001356..0x00135A move.l $18(a7), d0 ; andi.w #$1f, d0 */
    d0w = (uint16_t)(d0w << 2);                         /* 0x00135E asl.w #2, d0 */
    a4 = a5 - 0x29A8u;                                  /* 0x001360 lea.l -$29a8(a5), a4 */

    slot_addr = a4 + (uint32_t)(int32_t)(int16_t)d0w - 4u;
    d1 = rd32(m, slot_addr);                            /* 0x001364 move.l -$4(a4, d0.w), d1 */
    d1 &= 0xFFFF0000u;                                  /* 0x001368 clr.w d1 */
    d1 = (d1 >> 16) | (d1 << 16);                       /* 0x00136A swap d1 */
    d1 = set_word(d1, (uint16_t)(d1 & 0x2000u));        /* 0x00136C andi.w #$2000, d1 */
    d2w = rd16(m, a5 - 0x29BAu);                        /* 0x001370 move.w -$29ba(a5), d2 */
    d1 = (d1 & 0xFFFFFF00u) | (uint8_t)d2w;             /* 0x001374 move.b d2, d1 */
    d1 = (d1 >> 16) | (d1 << 16);                       /* 0x001376 swap d1 */
    wr32(m, slot_addr, d1);                             /* 0x001378 move.l d1, -$4(a4, d0.w) */

    wr32(m, a4 + (uint32_t)(int32_t)(int16_t)d0w + 0x3Cu, rd32(m, save_sp + 0x1Cu)); /* 0x00137C move.l $1c(a7), $3c(a4, d0.w) */

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x001382 movem.l (a7)+, d0-d2/a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[4] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, sp);                                /* 0x001386 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
