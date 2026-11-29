/* ROM 0x14F95A: toggle bit 0 of the script-visible flag byte at A4+0xB3, then
 * tail-jump through the object slot chain so the object's current step routine
 * runs before returning to the script VM.
 *
 *   14F95A  bchg.b #0,$B3(A4)
 *   14F960  jmp $3AA0.w
 *   003AA0  movea.l $14(A4),A0 ; jmp (A0)
 *
 * 0x003A90/0x003A9A/0x003AA0/0x003AA6 are one-instruction thunks: each loads A0
 * from a task-block slot (+0x0C/+0x10/+0x14/+0x18) and jumps to it, so the
 * "jmp $3AA0.w" walks the chain until it reaches a real step routine (0x3AAC
 * in the captured calls). The jmp is a tail call: nothing is pushed, so the
 * step routine's rts pops the caller's return address (entry SP + 4). */
#include "ea_auto.h"

/* Follow the 0x3A90..0x3AA6 thunk chain from `target`, loading A0 exactly as
 * each thunk does, and return the address of the real step routine (0 when the
 * chain is not resolvable). */
static uint32_t slot_chain(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    int guard;

    for (guard = 0; guard < 8; guard++) {
        uint32_t slot;
        switch (target) {
        case 0x003A90u: slot = 0x000Cu; break;     /* 0x003A94 movea.l $c(a4),a0 */
        case 0x003A9Au: slot = 0x0010u; break;     /* 0x003A9A movea.l $10(a4),a0 */
        case 0x003AA0u: slot = 0x0014u; break;     /* 0x003AA0 movea.l $14(a4),a0 */
        case 0x003AA6u: slot = 0x0018u; break;     /* 0x003AA6 movea.l $18(a4),a0 */
        default:
            return target;                          /* 0x003AA4 jmp (a0) */
        }
        target = rd32(m, r->a[4] + slot);
        r->a[0] = target;
    }
    return 0u;                                      /* runaway slot loop */
}

int Ea_14F95A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t step;
    uint8_t  b;

    b = rd8(m, a4 + 0x00B3u);                      /* 0x14F95A bchg.b #0,$b3(a4) */
    wr8(m, a4 + 0x00B3u, (uint8_t)(b ^ 0x01u));

    step = slot_chain(m, r, 0x003AA0u);            /* 0x14F960 jmp $3AA0.w */
    switch (step) {
    case 0x003AACu:                                /* 0x003B92/0x003A72 task step */
        return Ea_003AAC(m, r);
    case 0x003B96u:                                /* clr.l (a4) ; rts - kill entry */
        return Ea_003B96(m, r);
    default:
        return -1;                                 /* untranslated step routine */
    }
}
