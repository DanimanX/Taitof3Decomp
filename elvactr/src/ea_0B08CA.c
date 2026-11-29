/* ROM 0x0B08CA: refresh the actor's ground probe (0x0B030A) and then tail-jump
 * into the object handler dispatch 0x3FDE, i.e. the step body kept at A4+0x14
 * (0x0B0A92 for this actor family), whose own chain (0x3FE4 -> A4+0x18) ends in
 * the per-frame tick 0x0B0BE0:
 *
 *   0B08CA  bsr.w $b030a      probe -> D0.w = 0 (ok) / 0xFFFF (blocked)
 *   0B08CE  jmp $3fde.w       0x3FDE jmp ([$14,a4]) ; 0x3FE4 jmp ([$18,a4])
 *   0B08D2  jmp $3fde.w       the following script stubs jump there too
 *
 * A tail jump pushes no return address, so the handler's own rts pops ours. */
#include "ea_auto.h"

/* 0x003FD2..0x003FE4: the object's handler slots, each a plain `jmp ([d16,a4])`;
 * 0x003AA6 is the `movea.l $18(a4),a0 ; jmp (a0)` trampoline the init code
 * writes into those slots. The chain ends in a real rts that pops the caller's
 * PC, so the terminal Ea_* is entered with no push of our own. */
static int tail_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x00003FD8u:                            /* 0x003FD8 jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x10u);
            break;
        case 0x00003FDEu:                            /* 0x003FDE jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x14u);
            break;
        case 0x00003FE4u:                            /* 0x003FE4 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x18u);
            break;
        case 0x00003AA6u:                            /* movea.l $18(a4),a0 ; jmp (a0) */
            t = rd32(m, a4 + 0x18u);
            r->a[0] = t;
            break;
        case 0x000B0A92u: return Ea_0B0A92(m, r);     /* this family's step body */
        case 0x000B0BE0u: return Ea_0B0BE0(m, r);     /* the actor's tick */
        case 0x00003FEAu: return Ea_003FEA(m, r);     /* 0x003FEA bsr $3ff4 */
        case 0x00003FF4u: return Ea_003FF4(m, r);     /* the render/physics body */
        case 0x00003AACu: return Ea_003AAC(m, r);     /* screen-enter step */
        case 0x00003B96u: return Ea_003B96(m, r);     /* clr.l (a4) ; rts: delete */
        default: return -1;                           /* handler not decompiled */
        }
    }
    return -1;
}

int Ea_0B08CA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000B08CEu);                    /* 0x0B08CA bsr.w $b030a */
    if (Ea_0B030A(m, r) < 0)                         /* ground box -> D0.w */
        return -1;

    return tail_dispatch(m, r, 0x00003FDEu);         /* 0x0B08CE jmp $3fde.w */
}
