/* ROM 0x04C49C: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; jump table 0x04C4B2..0x04C4C1 entries 0..3 point to ROM data 0x12DE52..0x12DEB8, not code): save D0, mask D0.w &= 3, and jsr via 0x04C4B2[D0.w]. */
#include "pb_auto.h"

int Pb_04C49C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint16_t d0w;
    uint32_t target;

    r->a[7] = save_sp;                              /* 0x04C49C movem.l d0, -(a7) */
    wr32(m, save_sp, r->d[0]);

    d0w = (uint16_t)r->d[0] & 0x0003u;              /* 0x04C4A0 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    target = rd32(m, 0x0004C4B2u + (uint32_t)(d0w * 4u)); /* 0x04C4A4 jsr ([$4c4b2, pc, d0.w * 4]) */
    push_long(m, r, 0x0004C4AAu);                   /* table entries 0..3 (0x12DE52..0x12DEB8) hold ROM data, not code */
    r->pc = target;
    return 0;

    /* 0x04C4AA nop */
    r->d[0] = rd32(m, save_sp);                     /* 0x04C4AC movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                              /* 0x04C4B0 rts */
    return 0;
}
