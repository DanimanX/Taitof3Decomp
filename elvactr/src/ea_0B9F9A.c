/* ROM 0x0B9F9A: run one step of an F3 object (A4 = object) by tail-jumping
 * through the object's RAM step hooks into the shared step body 0x003AAC,
 * which re-arms the object at 0x003A7A and rts's to our caller:
 *
 *   0B9F9A  jmp $3AA0.l                 ; 0x3AA0: A0 = (A4+0x14); jmp (A0)
 *   3AA6    A0 = (A4+0x18); jmp (A0)    ; A4+0x14 holds 0x3AA6
 *   0B9FA6  D0 = (A4+4); if D0 { A0 = D0; byte[A0+0x12] = 1 } ; jmp 0x3AAC
 *   3AAC    ... shared step body (Ea_003AAC) ... ; jsr 0x4856 ; bra 0x3A72
 *   3A72    A6 = 0x3A7A ; (A4) = A6 ; rts
 *
 * A4+0x14 and A4+0x18 are RAM function pointers, so 0x0B9F9A is a dispatch on
 * the object's step hook. The two step routines the shipped object data holds
 * there are 0x0B9FA6 (mark the shadow/parts object at A4+4 active, then run
 * the shared step) and 0x3AAC (shared step only); any other hook is a path
 * this draft does not decode and reports as undecompiled (-1).
 *
 * There is no stack frame of our own: the tail jumps reuse our return address
 * and Ea_003AAC pops it (its internal jsr/pushes are balanced), so the entry
 * SP is left pointing at the caller's return address as the ROM's rts finds
 * it. */
#include "ea_auto.h"

int Ea_0B9F9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x0B9F9A jmp $3AA0.l ; 0x003AA0 movea.l $14(a4),a0 ; jmp (a0) */
    a0 = rd32(m, a4 + 0x0014u);
    if (a0 != 0x00003AA6u)
        return -1;                            /* step hook not translated */

    /* 0x003AA6 movea.l $18(a4),a0 ; jmp (a0) */
    a0 = rd32(m, a4 + 0x0018u);
    r->a[0] = a0;

    switch (a0) {
    case 0x000B9FA6u:
        /* 0x0B9FA6 move.l $4(a4),d0 ; beq $0B9FB4 ; movea.l d0,a0 ;
         *          move.b #1,$12(a0) ; jmp $3AAC */
        r->d[0] = rd32(m, a4 + 0x0004u);
        if (r->d[0] != 0u) {
            r->a[0] = r->d[0];
            wr8(m, r->d[0] + 0x0012u, 1u);
        }
        break;
    case 0x00003AACu:
        /* 0x003AAC: the shared step body, already translated */
        break;
    default:
        return -1;                            /* step routine not translated */
    }

    return Ea_003AAC(m, r);
}
