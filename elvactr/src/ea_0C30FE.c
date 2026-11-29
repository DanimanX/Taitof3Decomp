/* ROM 0x0C30FE: one frame of the walking actor at A4, the second script-handler
 * body variant. A set A5+0x1BEE freeze word only re-arms the A4+0x82A timer
 * with 0xB4; otherwise a set A4+0x828 hit flag, or a negative A4+0x82A with
 * A4+0x826 set, drains A4+0x52 by A4+0x5A and tail-jumps to 0x0C2AD8. The main
 * path runs the ten shared object helpers (the 0x0C07D6/0x0C177A/0x0C0E92 trio
 * gated on A4+0x848), the 0x0C3C44 cabin-pair spawner entry and 0x0C2062, and
 * -- unless frozen -- the 0x0C216E walk probe (or the 0x0C20D6 landing probe)
 * with its 0x0C2216 / 0x0C2204 re-arm, then either the pose handler at
 * [[A4+0x72]+4] (the 0x0C21EC/0x0C21F8 records, which point back at this entry,
 * 0x0C34BC, 0x0C382A or 0x0C3880) or the 0x0C2416 / 0x0C2706 tail that ends in
 * the 0x0C24D4 floor-contact sound.
 *
 * There is no TRAP #5 in this body or in any of its callees: the routine returns
 * inside one frame, and every path ends in a tail jump (bra 0x0C2AD8, the
 * pose jmp, or jmp 0x0C24D4) whose rts pops the caller's return address.
 *
 * Segment check (F3_EXIT=ret, 30 pairs): this body matches the ROM's control
 * flow and D0-D7/A0-A3 at every checkpoint (0x0C05A2, 0x0C03CC, 0x0BFB20,
 * 0x0C216E, 0x0C20D6, 0x0C2416, 0x0C2706, 0x0C24D4) on all pairs.
 *
 * All four pairs that used to differ diverged inside accepted callees, never in
 * this body; with the corrected callees swapped in it is 30/30 bit-exact. The
 * three causes, all fixed in elvactr/work/drafts/fix_ea_<ADDR>.c:
 *  - 0x0BFB20's hook scan tested `D0.w == 0` for `jsr (a3) ; beq 0x0BFB46`, but
 *    the ROM tests the callee's CCR: 0x0C29D8's normal exit ends in
 *    `addq.w #2,D1` (D1 = 0, Z set) with D0 = a non-zero cell index, so the ROM
 *    keeps scanning where the model stopped (pair 27); the same file also read
 *    the live D4 of 0x0C054E as A4+0x84 instead of the A4+0x6A word 0x0BFA96
 *    leaves in D4, and its inline Sub_BFA96 did not publish D3/D4 at all
 *    (pairs 28/29).
 *  - 0x0C0196/0x0C019E read 0x0C01DC `movea.l ([$9c,a4]),a0` as one load (the
 *    frame record itself) instead of the memory-indirect double load, so the
 *    cell mirror width came from the wrong long (pairs 28/29).
 *  - 0x0C05A2's 0x0C04CA likewise single-loaded that pointer (pairs 28/29). */
#include "ea_auto.h"

int Ea_0C30FE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    /* the caller's return address: the tail callee's rts pops it, so it is the
     * PC this segment ends at */
    const uint32_t ret = rd32(m, r->a[7]);
    uint32_t a0;

    /* 0x0C30FE tst.w $1bee(a5) ; 0x0C3102 bne.b $c312c */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u) {
        wr16(m, a4 + 0x082Au, 0x00B4u);                    /* 0x0C312C move.w #$b4 */
        goto L_C3132;
    }
    /* 0x0C3104 tst.l $9c(a4) ; 0x0C3108 ble.b $c3132 */
    if ((int32_t)rd32(m, a4 + 0x009Cu) > 0) {
        /* 0x0C310A tst.w $828(a4) ; 0x0C310E bne.w $c2ad8 */
        if (rd16(m, a4 + 0x0828u) != 0u)
            goto L_C2AD8;
        /* 0x0C3112 tst.w $82a(a4) ; 0x0C3116 bpl.b $c3132 */
        if ((int16_t)rd16(m, a4 + 0x082Au) < 0
            /* 0x0C3118 tst.w $826(a4) ; 0x0C311C beq.w $c3132 */
            && rd16(m, a4 + 0x0826u) != 0u) {
            uint32_t d0 = rd32(m, a4 + 0x005Au);           /* 0x0C3120 move.l $5a(a4),d0 */

            r->d[0] = d0;
            wr32(m, a4 + 0x0052u, rd32(m, a4 + 0x0052u) - d0); /* 0x0C3124 */
            goto L_C2AD8;                                  /* 0x0C3128 bra.w */
        }
    }

L_C3132:
    /* 0x0C3132..0x0C3168: the shared object helper chain */
    push_long(m, r, 0x000C3138u); if (Ea_0BFA38(m, r) < 0) return -1;
    push_long(m, r, 0x000C313Eu); if (Ea_0C1A1E(m, r) < 0) return -1;
    push_long(m, r, 0x000C3144u); if (Ea_0C18F2(m, r) < 0) return -1;
    push_long(m, r, 0x000C314Au); if (Ea_0C00A2(m, r) < 0) return -1;
    push_long(m, r, 0x000C3150u); if (Ea_0C1A8C(m, r) < 0) return -1;
    push_long(m, r, 0x000C3156u); if (Ea_0C05A2(m, r) < 0) return -1;
    push_long(m, r, 0x000C315Cu); if (Ea_0C03CC(m, r) < 0) return -1;
    push_long(m, r, 0x000C3162u); if (Ea_0BFB20(m, r) < 0) return -1;
    push_long(m, r, 0x000C3168u); if (Ea_0BFA96(m, r) < 0) return -1;
    push_long(m, r, 0x000C316Eu); if (Ea_0C0196(m, r) < 0) return -1;

    /* 0x0C316E tst.w $848(a4) ; 0x0C3172 bne.b $c3186 */
    if (rd16(m, a4 + 0x0848u) == 0u) {
        push_long(m, r, 0x000C317Au); if (Ea_0C07D6(m, r) < 0) return -1;
        push_long(m, r, 0x000C3180u); if (Ea_0C177A(m, r) < 0) return -1;
        push_long(m, r, 0x000C3186u); if (Ea_0C0E92(m, r) < 0) return -1;
    }
    push_long(m, r, 0x000C318Cu); if (Ea_0C3C44(m, r) < 0) return -1;
    push_long(m, r, 0x000C3192u); if (Ea_0C2062(m, r) < 0) return -1;

    /* 0x0C3192 tst.w $1bee(a5) ; 0x0C3196 bne.b $c31da */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u)
        goto L_C31DA;

    /* 0x0C3198 jsr $c216e ; 0x0C319E beq.b $c31ba (the callee leaves D2 = 0/-1) */
    push_long(m, r, 0x000C319Eu);
    if (Ea_0C216E(m, r) < 0) return -1;
    if (r->d[2] != 0u) {
        push_long(m, r, 0x000C31A6u); if (Ea_0C2216(m, r) < 0) return -1;
        wr32(m, a4 + 0x0052u, 0u);                         /* 0x0C31A6 clr.l $52(a4) */
        push_long(m, r, 0x000C31AEu); if (Ea_0C38F0(m, r) < 0) return -1;
        goto L_dispatch;                                   /* 0x0C31AE */
    }

    /* 0x0C31BA jsr $c20d6 ; 0x0C31C0 beq.b $c31da (D2 = 0/-1) */
    push_long(m, r, 0x000C31C0u);
    if (Ea_0C20D6(m, r) < 0) return -1;
    if (r->d[2] == 0u)
        goto L_C31DA;
    push_long(m, r, 0x000C31C8u); if (Ea_0C2204(m, r) < 0) return -1;
    wr32(m, a4 + 0x0052u, 0u);                             /* 0x0C31C8 clr.l $52(a4) */
    push_long(m, r, 0x000C31D0u); if (Ea_0C38F0(m, r) < 0) return -1;
    /* 0x0C31D0 falls through into the same jmp (a0) */

L_dispatch:
    /* 0x0C31AE / 0x0C31D0 movea.l ([$72,a4],$4),a0 ; jmp (a0): the pose record
     * pointer's +4 handler. 0x0C30FE / 0x0C34BC re-enter a body, 0x0C382A and
     * 0x0C3880 are the script handlers; any other target is untranslated. */
    a0 = rd32(m, rd32(m, a4 + 0x0072u) + 4u);
    r->a[0] = a0;
    r->pc = ret;
    if (a0 == 0x000C30FEu)
        return Ea_0C30FE(m, r);
    if (a0 == 0x000C34BCu)
        return Ea_0C34BC(m, r);
    if (a0 == 0x000C382Au)
        return Ea_0C382A(m, r);
    if (a0 == 0x000C3880u)
        return Ea_0C3880(m, r);
    return -1;

L_C31DA:
    push_long(m, r, 0x000C31E0u); if (Ea_0C2416(m, r) < 0) return -1;
    push_long(m, r, 0x000C31E6u); if (Ea_0C2706(m, r) < 0) return -1;
    /* 0x0C31E6 jmp $c24d4.l : tail jump into the floor-contact sound */
    if (Ea_0C24D4(m, r) < 0)
        return -1;
    r->pc = ret;
    return 0;

L_C2AD8:
    /* 0x0C310E bne.w / 0x0C3128 bra.w $c2ad8 : tail jump into the big shared
     * step, which keeps our return address on the stack for its own rts. */
    if (Ea_0C2AD8(m, r) < 0)
        return -1;
    r->pc = ret;
    return 0;
}
