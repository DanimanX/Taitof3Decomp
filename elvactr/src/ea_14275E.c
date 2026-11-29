/* ROM 0x14275E: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x14275E: the bare rts that is state 8 of the object dispatcher at
 * 0x142750 -- that dispatcher does
 *
 *   142750  move.w $1c(a4),d0                 ; state word of the object
 *   142754  movea.l $142760(pc,d0.w),a0       ; long table, 9 entries
 *   142758  nop ; 14275A nop
 *   14275C  jsr (a0)                          ; 0x14275E is the return PC
 *   14275E  rts
 *
 * and entry 8 of the table at 0x142760 is 0x0014275E itself, so for state 8
 * the dispatcher jumps to this rts: the state does nothing at all. (The other
 * entries are real handlers: 0x142784, 0x1427CE, 0x142820, 0x142872,
 * 0x14290C, 0x142956, 0x14297A, 0x14295C.)
 *
 * State 8 is never selected: the handlers store 1..4 (0x1427A8, 0x1427FA,
 * 0x14284C, 0x1428A2) and the wrappers 0x14272C/0x142738/0x142744 store
 * 5/6/7; no instruction in the dispatcher's range 0x142750-0x142D60 writes 8
 * to +0x1C. 0x14275E is, however, the return PC that `jsr (a0)` pushes, so
 * every dispatch returns *through* this instruction.
 *
 * No register other than SP moves and no memory is touched; the rts pops the
 * caller's return address. */
#include "ea_auto.h"

int Ea_14275E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[7] = r->a[7] + 4u;                        /* 0x14275E rts */
    return 0;
}
