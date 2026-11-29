/* ROM 0x003AA0: object-task entry trampoline: fetch the state handler kept at
 * A4+0x14 and jump to it (0x003AA6 -> A4+0x18), which runs the object's
 * per-type step and returns straight to the task caller. */
#include "ea_auto.h"

/* A `jmp (An)` pushes nothing: the target is entered with the caller's return
 * address still on the stack, and the target's own rts pops it. Entering the
 * translated Ea_* function without a push_long reproduces that exactly, because
 * each of them finishes by accounting a[7] += 4 over the frame it was entered
 * with. A0 holds the address jumped to at the moment of the jump. */
static int ea_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    r->a[0] = target;                             /* A0 = the jump target */

    switch (target) {
    case 0x00003AA6u:
        /* 0x003AA6 movea.l $18(a4),a0 ; 0x003AAA jmp (a0): per-type handler */
        return ea_dispatch(m, r, rd32(m, r->a[4] + 0x18u));

    case 0x00154F8Cu:
        /* 0x154F8C jmp $3AA0.l: object type that bounces back to this entry */
        return ea_dispatch(m, r, rd32(m, r->a[4] + 0x14u));

    case 0x0014F988u:
        /* 0x14F988 bsr.w $14F2E0 ; 0x14F98C jmp $3AAC.l (render step) */
        push_long(m, r, 0x0014F98Cu);
        if (Ea_14F2E0(m, r) < 0)
            return -1;
        return Ea_003AAC(m, r);

    case 0x00154F92u:                             /* "grab / throw" actor step */
        return Ea_154F92(m, r);

    case 0x001572BAu:                             /* security-door step */
        return Ea_1572BA(m, r);

    case 0x0015BED6u:                             /* elevator-door step */
        return Ea_15BED6(m, r);

    case 0x00003AACu:                             /* handler that needs no prologue */
        return Ea_003AAC(m, r);

    case 0x00003B96u:                             /* clr.l (a4) ; rts: delete */
        return Ea_003B96(m, r);

    default:
        /* A handler address this file does not have (the A4+0x18 table also
         * holds 0x14F992 = bsr $14F316 ; jmp $3AAC, unused by the captures). */
        return -1;
    }
}

int Ea_003AA0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x003AA0 movea.l $14(a4),a0 ; 0x003AA4 jmp (a0) */
    return ea_dispatch(m, r, rd32(m, r->a[4] + 0x14u));
}
