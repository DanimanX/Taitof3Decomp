/* ROM 0x003A9A: object state-dispatch thunk — load the handler pointer stored
 * at A4+0x10 and jump to it, so the handler's rts returns straight to the
 * caller of 0x003A9A:
 *
 *   003A9A  movea.l $10(a4),a0
 *   003A9E  jmp     (a0)
 *
 * The pointer always lands in the little tail-jump table the game keeps at
 * 0x003A90..0x003AB2 (one `movea.l off(A4),A0 ; jmp (A0)` stub per state
 * slot), or in a stub of the 0x14F96x group that hops into it, so the jump is
 * resolved the same way the ROM resolves it: one slot read per stub, until a
 * real handler is reached.
 *
 *   003A94  movea.l $0c(a4),a0 ; jmp (a0)      slot 0x0C
 *   003A9A  movea.l $10(a4),a0 ; jmp (a0)      slot 0x10  <- entry
 *   003AA0  movea.l $14(a4),a0 ; jmp (a0)      slot 0x14
 *   003AA6  movea.l $18(a4),a0 ; jmp (a0)      slot 0x18
 *   154F8C  jmp $003AA0.l       14F960  jmp $003AA0.w
 *   14F988  bsr $14F2E0 ; jmp $003AAC.l
 *   14F992  bsr $14F316 ; jmp $003AAC.l
 *
 * The handlers (0x003AAC, 0x154F92, 0x1572BA, 0x15BED6) are already translated
 * and each pops the caller's return address, which is exactly what a tail jump
 * leaves on the stack. Any other pointer is a state that is not decompiled yet
 * and is reported with -1. */

#include "ea_auto.h"

/* Hand control to the state handler at `target`. A tail `jmp` enters the
 * handler with A7 still at the caller's return address, so the handler is
 * called with the stack untouched: its own prologue and rts then land exactly
 * where the ROM's do. 0x003A9A's own rts pops that return address, so A7 ends
 * at entry SP + 4 either way. */
static int enter_handler(const f3mem_t *m, f3regs_t *r, uint32_t entry_sp, uint32_t target)
{
    int rc;

    switch (target) {
    case 0x003AACu: rc = Ea_003AAC(m, r); break;
    case 0x154F92u: rc = Ea_154F92(m, r); break;
    case 0x1572BAu: rc = Ea_1572BA(m, r); break;
    case 0x15BED6u: rc = Ea_15BED6(m, r); break;
    default:        r->a[7] = entry_sp + 4u; return -1;  /* state not decompiled */
    }
    r->a[7] = entry_sp + 4u;
    return rc < 0 ? -1 : 0;
}

int Ea_003A9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t entry_sp = r->a[7];
    uint32_t a0;

    a0 = rd32(m, a4 + 0x10u);                     /* 0x003A9A movea.l $10(a4),a0 */

    for (;;) {
        r->a[0] = a0;                             /* 0x003A9E jmp (a0) */
        switch (a0) {
        case 0x003A94u:                           /* 0x003A94 movea.l $0c(a4),a0 */
            a0 = rd32(m, a4 + 0x0Cu);
            continue;
        case 0x003A9Au:                           /* 0x003A9A movea.l $10(a4),a0 */
            a0 = rd32(m, a4 + 0x10u);
            continue;
        case 0x003AA0u:                           /* 0x003AA0 movea.l $14(a4),a0 */
            a0 = rd32(m, a4 + 0x14u);
            continue;
        case 0x003AA6u:                           /* 0x003AA6 movea.l $18(a4),a0 */
            a0 = rd32(m, a4 + 0x18u);
            continue;
        case 0x154F8Cu:                           /* 0x154F8C jmp $003AA0.l */
        case 0x14F960u:                           /* 0x14F960 jmp $003AA0.w */
            a0 = 0x003AA0u;
            continue;
        case 0x14F988u:                           /* 0x14F988 bsr.w $14F2E0 */
            push_long(m, r, 0x14F98Cu);
            if (Ea_14F2E0(m, r) < 0) {
                r->a[7] = entry_sp + 4u;
                return -1;
            }
            return enter_handler(m, r, entry_sp, 0x003AACu); /* 0x14F98C jmp $003AAC */
        case 0x14F992u:                           /* 0x14F992 bsr.w $14F316 */
            push_long(m, r, 0x14F996u);
            if (Ea_14F316(m, r) < 0) {
                r->a[7] = entry_sp + 4u;
                return -1;
            }
            return enter_handler(m, r, entry_sp, 0x003AACu); /* 0x14F996 jmp $003AAC */
        default:
            return enter_handler(m, r, entry_sp, a0);
        }
    }
}
