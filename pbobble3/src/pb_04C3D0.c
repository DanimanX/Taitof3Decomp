/* ROM 0x04C3D0: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; jump table 0x04C3E6 targets 0x12DD86/0x12DDCC/0x12DDEC/0x12DE0C hold ROM data, not code): save D0, mask D0.w to 0..3, and jsr through ([0x04C3E6, PC, D0.w*4]). */
#include "pb_auto.h"

int Pb_04C3D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t idx;
    uint32_t target;

    push_long(m, r, d0);                            /* 0x04C3D0 movem.l d0, -(a7) */
    idx = d0 & 3u;                                  /* 0x04C3D4 andi.w #$3, d0 */
    r->d[0] = set_word(d0, (uint16_t)idx);

    target = rd32(m, 0x0004C3E6u + idx * 4u);       /* 0x04C3D8 jsr ([$4c3e6, pc, d0.w * 4]) */
    push_long(m, r, 0x0004C3DEu);
    /* Targets 0x12DD86, 0x12DDCC, 0x12DDEC, 0x12DE0C lie in a ROM data table. */
    r->pc = target;
    return 0;

    (void)0;                                        /* 0x04C3DE nop */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x04C3E0 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x04C3E4 rts */
    return 0;
}
