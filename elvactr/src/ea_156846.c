/* ROM 0x156846: object state step. Runs the state handler at $14(A4) through
 * the 0x3AA0 tail jump after either ticking the $56(A4) delay down (when it
 * is still positive) or, when it has expired, either re-arming state 0x1567BE
 * with the 16-bit table at ROM 0x156940 (word at A5+0x3790 <= 1) or killing
 * the object (A5+0x3790 > 1: decrement it and clear the object's long).
 *
 *   156846  tst.w $56(a4) ; bgt 0x15687C
 *   15684E  cmpi.w #1,$3790(a5) ; bgt 0x156886
 *   156858  $D6(A4) = 0x156940 ; d4.w = word 0x156940 ; $1C(A4) = 0x1567BE
 *   156870  A0 = A4+0x34 ; $20(A4) = A0 ; $44(A4) = 0
 *   15687C  subq.w #1,$56(A4) ; jmp 0x3AA0 (run $14(A4))
 *   156886  subq #1,A5+0x3790 ; jmp 0x3B96 (clr.l (A4) ; rts)
 *
 * Only memory changes; the 0x3B96 tail leaves A7 at the caller's return. */
#include "ea_auto.h"

/* 0x003AA0: movea.l $14(A4),A0 ; jmp (A0).  Only the generic kill entry
 * 0x3B96 (clr.l (A4) ; rts) is modelled; other live handlers are separate
 * states and report -1. */
static int s_003AA0(const f3mem_t *m, f3regs_t *r, uint32_t sp)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x14u);

    r->a[0] = a0;
    if (a0 == 0x3B96u) {                            /* 0x3B96 clr.l (a4) ; rts */
        wr32(m, a4, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }
    return -1;
}

int Ea_156846(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if ((int16_t)rd16(m, a4 + 0x56u) > 0)           /* 0x156846 tst.w/bgt */
        goto L_15687C;
    if ((int16_t)rd16(m, a5 + 0x3790u) > 1) {       /* 0x15684E/0x156854 */
        wr16(m, a5 + 0x3790u,                       /* 0x156886 subi.w #1 */
             (uint16_t)(rd16(m, a5 + 0x3790u) - 1u));
        wr32(m, a4, 0u);                            /* 0x15688C jmp 0x3B96 */
        r->a[7] = sp + 4u;                          /* 0x3B98 rts */
        return 0;
    }
    /* 0x156858..0x156878: re-arm state 0x1567BE */
    wr32(m, a4 + 0xD6u, 0x00156940u);
    wr16(m, a4 + 0xD4u, rd16(m, 0x156940u));        /* 0x156860 move.w d16(pc) */
    wr32(m, a4 + 0x1Cu, 0x001567BEu);
    wr32(m, a4 + 0x20u, a4 + 0x34u);                /* lea $34(A4),A0 ; store */
    wr16(m, a4 + 0x44u, 0u);

L_15687C:
    wr16(m, a4 + 0x56u,                             /* 0x15687C subq.w #1 */
         (uint16_t)(rd16(m, a4 + 0x56u) - 1u));
    return s_003AA0(m, r, sp);                      /* 0x156880 jmp 0x3AA0 */
}
