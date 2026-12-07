/* ROM 0x0AF080: retire the current object step — take the object pointer out
 * of A4+4, if it is present clear its word at +0x10, re-arm the A4+0xC slot
 * with the 0x3FD8 stub and hand the frame over to it.
 *
 *   0AF080  move.l  $4(a4),D0        ; D0 = object pointer
 *   0AF084  beq.b   $0AF08C          ; no object -> skip
 *   0AF086  movea.l D0,A0            ; A0 = object
 *   0AF088  clr.w   $10(A0)          ; clear its word at +0x10
 *   0AF08C  move.l  #$3FD8,$C(A4)    ; re-arm the step slot
 *   0AF094  jmp     $3FD8.w          ; tail jump (no return address pushed)
 *
 * 0x3FD8 is the two-word stub "jmp ([$10,a4])".  The captured blocks hold
 * 0x3FDE / 0x3FE4 / 0x3FEA in A4+0x10/+0x14/+0x18, i.e. the stub chain
 * 0x3FD8 -> jmp ([$14,a4]) -> jmp ([$18,a4]) -> 0x3FEA = draw the object
 * through 0x3FF4 and stop.  That chain pops the caller's return address
 * itself, so A7 ends at entry SP + 4 (Ea_003FEA/Ea_003FF4 are translated). */
#include "ea_auto.h"

static int ea_0af080_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, t;

    d0 = rd32(m, a4 + 4u);                         /* 0x0AF080 move.l $4(a4),D0 */
    r->d[0] = d0;

    if (d0 != 0u) {                                /* 0x0AF084 beq.b $0AF08C */
        r->a[0] = d0;                              /* 0x0AF086 movea.l D0,A0 */
        wr16(m, d0 + 0x10u, 0u);                   /* 0x0AF088 clr.w $10(A0) */
    }

    wr32(m, a4 + 0x0Cu, 0x00003FD8u);              /* 0x0AF08C move.l #$3FD8,$C(A4) */

    /* 0x0AF094 jmp $3FD8.w: 0x3FD8 = jmp ([$10,a4]), which skips on through
     * the 0x3FDE / 0x3FE4 stubs exactly as Ea_003FBE's tail does. */
    t = rd32(m, a4 + 0x10u);
    if (t == 0x003FDEu) {
        t = rd32(m, a4 + 0x14u);
        if (t == 0x003FE4u)
            t = rd32(m, a4 + 0x18u);
    } else if (t == 0x003FE4u) {
        t = rd32(m, a4 + 0x18u);
    }

    switch (t) {
    case 0x003FEAu: return Ea_003FEA(m, r);         /* draw, then 0x3FB6 epilogue */
    case 0x003FF0u: return Ea_003FF0(m, r);         /* clr.l (a4) ; rts */
    default: return -1;                             /* slot value not decompiled */
    }
}

/* 0x0AF080 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0AF080(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0af080_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
