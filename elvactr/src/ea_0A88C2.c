/* ROM 0x0A88C2: per-frame prologue for the panel actor: refresh the shared
 * ground probe (0x0A832A), then tail-jump through the object's method thunk
 * 0x003FDE (jmp ([$14,A4])) to the current step body, 0x0A8A7A here.
 *
 *   0A88C2  bsr.w  $0A832A
 *   0A88C6  jmp    $3FDE.w        ; 0x3FDE: jmp ([$14,A4])
 *                                 ; 0x3FE4: jmp ([$18,A4])
 *
 * Both transfers are tail calls: the target's rts pops the caller's return
 * address, so no return address is pushed for them. */
#include "ea_auto.h"

int Ea_0A88C2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t fn;

    push_long(m, r, 0x000A88C6u);                  /* 0x0A88C2 bsr.w $0A832A */
    Ea_0A832A(m, r);                               /* pops its return address */

    fn = rd32(m, a4 + 0x0014u);                    /* 0x0A88C6 jmp $3FDE.w */
    if (fn == 0x000A8A7Au)
        return Ea_0A8A7A(m, r);                    /* tail call */

    if (fn == 0x00003FE4u) {                       /* 0x3FE4 jmp ([$18,A4]) */
        fn = rd32(m, a4 + 0x0018u);
        if (fn == 0x000A8BA4u)
            return Ea_0A8BA4(m, r);                /* tail call */
    }

    r->a[7] += 4u;                                 /* unknown target: leave A7 sane */
    return -1;
}
