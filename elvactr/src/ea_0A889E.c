/* ROM 0x0A889E: advance the object's scripted state. It first runs the shared
 * per-frame prologue 0x0A832A and the state predicate 0x0045E2; while that
 * predicate returns zero it swaps in the next script address 0xA8DC0, re-seeds
 * the work-area pointer A4+0x20 with A4+0x34 and clears A4+0x44. It then
 * tail-jumps through the object's method vector chain 0x3FDE -> (A4+0x14) ->
 * 0x3FE4 -> (A4+0x18), whose verified target here is 0x0A8BA4.
 *
 *   0A889E  bsr.w 0x0A832A
 *   0A88A2  jsr $45e2.w ; tst.w d0 ; bne.b 0x0A88BE
 *   0A88AA  move.l #$a8dc0,$1c(a4)
 *   0A88B2  lea.l $34(a4),a0 ; move.l a0,$20(a4) ; clr.w $44(a4)
 *   0A88BE  jmp $3fde.w            ; 0x3FDE: jmp ([$14,a4])
 *                                  ; 0x3FE4: jmp ([$18,a4])
 *
 * The jump is a tail transfer: the target's rts pops the caller's return
 * address, so the target is called here without pushing one. */
#include "ea_auto.h"

int Ea_0A889E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0, fn;

    push_long(m, r, 0x000A88A2u);                  /* 0x0A889E bsr.w $a832a */
    Ea_0A832A(m, r);

    push_long(m, r, 0x000A88A6u);                  /* 0x0A88A2 jsr $45e2.w */
    Ea_0045E2(m, r);

    if ((uint16_t)r->d[0] == 0u) {                 /* 0x0A88A6 tst.w / 0x0A88A8 bne.b */
        wr32(m, a4 + 0x001Cu, 0x000A8DC0u);        /* 0x0A88AA */
        a0 = a4 + 0x0034u;                         /* 0x0A88B2 lea.l $34(a4),a0 */
        r->a[0] = a0;
        wr32(m, a4 + 0x0020u, a0);                 /* 0x0A88B6 */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x0A88BA clr.w */
    }

    /* 0x0A88BE jmp $3fde.w -> 0x3FDE jmp ([$14,a4]) */
    fn = rd32(m, a4 + 0x0014u);
    if (fn == 0x00003FE4u) {                       /* 0x3FE4 jmp ([$18,a4]) */
        fn = rd32(m, a4 + 0x0018u);
        if (fn == 0x000A8BA4u)
            return Ea_0A8BA4(m, r);                /* tail call, pops the caller's PC */
    }

    r->a[7] += 4u;                                 /* unknown target: leave A7 sane */
    return -1;
}
