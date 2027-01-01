/* ROM 0x05A38E: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x002E32 is mid-routine inside Pb_002E0E without its link/movem prologue, causing stack corruption on unlk a6 / rts): compute palette transfer index/source and call 0x002E32. */
#include "pb_auto.h"

int Pb_05A38E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;                    /* 0x05A38E movem.l d0-d3/a0, -(a7) */
    uint16_t d0w, d2w, d3w;
    uint32_t a0;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);

    d2w = (uint16_t)((uint16_t)r->d[2] << 6);       /* 0x05A392 lsl.w #$6, d2 */
    d3w = (uint16_t)((uint16_t)r->d[3] << 2);       /* 0x05A394 lsl.w #$2, d3 */
    r->d[3] = set_word(r->d[3], d3w);
    d2w = (uint16_t)(d2w + d3w);                    /* 0x05A396 add.w d3, d2 */
    d2w &= 0xFFFFu;                                 /* 0x05A398 andi.w #$ffff, d2 */
    r->d[2] = set_word(r->d[2], d2w);

    d0w = (uint16_t)((uint16_t)r->d[0] << 2);       /* 0x05A39C lsl.w #$2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = (uint32_t)(r->a[0] + (uint32_t)(int32_t)(int16_t)d0w); /* 0x05A39E adda.w d0, a0 */
    r->a[0] = a0;

    push_word(m, r, (uint16_t)r->d[1]);             /* 0x05A3A0 move.w d1, -(a7) */
    push_word(m, r, 0u);                            /* 0x05A3A2 clr.w -(a7) */
    push_long(m, r, r->d[2]);                       /* 0x05A3A4 move.l d2, -(a7) */
    push_long(m, r, a0);                            /* 0x05A3A6 move.l a0, -(a7) */
    push_long(m, r, 0x0005A3AEu);                   /* 0x05A3A8 jsr $2e32.l (mid-routine of Pb_002E0E, skips prologue) */
    r->pc = 0x00002E32u;
    return 0;

    r->a[7] += 0x0Cu;                               /* 0x05A3AE lea.l $c(a7), a7 */
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x05A3B2 movem.l (a7)+, d0-d3/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x05A3B6 rts */
    return 0;
}
