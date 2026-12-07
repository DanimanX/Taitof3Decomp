/* ROM 0x14F97C: run the object's A4+0x38 linked-list scripts (0x14FA0C), then
 * tail-jump through the 0x3AA6 thunk to the object's current step handler held
 * at A4+0x18 (for the captured objects that is 0x15B03E, the pending-object
 * body, which finishes in the shared 0x3AAC task tail):
 *
 *   14F97C  jsr   $14FA0C
 *   14F982  jmp   $3AA6        ; 3AA6: movea.l $18(A4),A0 ; jmp (A0)
 *
 * The jmp only loads A0 (and pushes nothing), so the handler returns straight
 * to our caller with the rts of its 0x3AAC tail. */
#include "ea_auto.h"

int Ea_14F97C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x14F982u);                    /* 0x14F97C jsr $14FA0C */
    if (Ea_14FA0C(m, r) != 0) return -1;

    /* 0x14F982 jmp $3AA6: load A0 from the object and jump there. */
    r->a[0] = rd32(m, r->a[4] + 0x18u);            /* 0x003AA6 movea.l $18(a4),a0 */
    switch (r->a[0]) {
    case 0x0015B03Eu:                              /* 0x003AAA jmp (a0) */
        return Ea_15B03E(m, r);
    default:
        return -1;                                 /* target not decompiled */
    }
}
