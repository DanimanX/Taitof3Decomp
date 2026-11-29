/* ROM 0x153F0A: shared per-frame body of the object handlers at 0x153D7A /
 * 0x153DE0 / 0x153EC0 (they push D0/D1/A0, do their own work and branch or
 * fall through here). It pops that frame, clears the object's +0x10 flag and
 * the +0x96 word, kicks its +0x64 long by +-0x500 along the +0xBA side flag,
 * restarts the state at 0x153A10 when the +0x56 timer ran out, publishes the
 * inverted +0xBA side into A5+0x3795, runs the hit scan 0x0A66EC with
 * (X, Y-2, +0xCC), clears +0x10 of the record A4+4 points at, runs the sprite
 * refresh 0x14F316 and tail-jumps into the sprite-block/write epilogue
 * 0x003AAC, whose rts returns to the handler's own caller.
 *
 *   153F0A  tst.w #$14                 (4-byte filler: flags only)
 *   153F0E  movem.l (a7)+,d0-d1/a0     (mask 0x0103: D0, D1, A0)
 *   153F12  move.w #$0,$10(a0) ; move.w #$0,$96(a4)
 *   153F1E  tst.w $ba(a4) ; beq 153F30
 *   153F26  subi.l #$500,$64(a4) ; bra 153F38 ; 153F30 addi.l #$500,$64(a4)
 *   153F38  tst.w $56(a4) ; bgt.w 153F6A
 *   153F40  move.l #$0,$64(a4) ; move.l #$153a10,$1c(a4)
 *   153F50  lea $34(a4),a0 ; move.l a0,$20(a4) ; clr.w $44(a4)
 *   153F5C  jsr $a6954 ; move.l #$0,$4(a4)
 *   153F6A  lea $3794(a5),a2 ; move.w $ba(a4),d0 ; eori.w #$ffff,d0
 *   153F76  move.w d0,$1(a2)           (A5+0x3795, unaligned)
 *   153F7A  move.w $46(a4),d0 ; move.w $4a(a4),d1 ; subq.w #$2,d1
 *   153F84  move.w $cc(a4),d4 ; jsr $a66ec
 *   153F8E  movea.l $4(a4),a0 ; tst.l a0 ; beq 153F9E ; move.w #$0,$10(a0)
 *   153F9E  jsr $14f316
 *   153FA4  jmp $3aac.l
 *
 * Entry model (same as the accepted 0x153EC0): control arrives by branch, so
 * (SP) = the caller's saved D0, (SP+4) = D1, (SP+8) = A0 and the return
 * address the final rts consumes sits at (SP+12). After the movem SP = entry
 * SP + 12; each jsr pushes and its callee pops its own return address, and the
 * 0x003AAC epilogue ends with the rts, so the routine leaves SP = entry SP+16
 * and PC = the return address read from (SP+12).
 *
 * Nothing in this path (or in its callees) traps, so it runs inside one call;
 * the segment capture only supplies the real caller frame. */
#include "ea_auto.h"

int Ea_153F0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a0, a2, ret;
    uint16_t d0, d1, d4;

    /* 0x153F0A tst.w #$14: flags only (the movem below ignores them).
     * 0x153F0E movem.l (a7)+,d0-d1/a0: mask 0x0103, ascending order. */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    a0 = r->a[0];
    ret = rd32(m, sp + 12u);                    /* the rts at 0x003A78 pops it */

    wr16(m, a0 + 0x10u, 0u);                    /* 0x153F12 */
    wr16(m, a4 + 0x96u, 0u);                    /* 0x153F18 */

    /* 0x153F1E tst.w $ba(a4) ; beq.w 153F30 ; 0x153F26 subi.l / 0x153F30
     * addi.l: the side flag picks which way the +0x64 long is kicked. */
    if ((int16_t)rd16(m, a4 + 0xBAu) != 0)
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) - 0x00000500u);
    else
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x00000500u);

    /* 0x153F38 tst.w $56(a4) ; bgt.w 153F6A: signed, so the state restarts
     * only when the +0x56 timer is <= 0. */
    if ((int16_t)rd16(m, a4 + 0x56u) <= 0) {
        wr32(m, a4 + 0x64u, 0u);                /* 0x153F40 move.l #$0,$64(a4) */
        wr32(m, a4 + 0x1Cu, 0x00153A10u);       /* 0x153F48 */
        a0 = a4 + 0x34u;                        /* 0x153F50 lea.l $34(a4),a0 */
        r->a[0] = a0;
        wr32(m, a4 + 0x20u, a0);                /* 0x153F54 move.l a0,$20(a4) */
        wr16(m, a4 + 0x44u, 0u);                /* 0x153F58 clr.w $44(a4) */
        push_long(m, r, 0x153F62u);             /* 0x153F5C jsr $a6954 */
        if (Ea_0A6954(m, r) < 0)
            return -1;
        wr32(m, a4 + 0x04u, 0u);                /* 0x153F62 */
    }

    /* 0x153F6A lea.l $3794(a5),a2 ; 0x153F6E move.w $ba(a4),d0 ;
     * 0x153F72 eori.w #$ffff,d0 ; 0x153F76 move.w d0,$1(a2): the inverted
     * side flag goes to the unaligned word at A5+0x3795. */
    a2 = a5 + 0x3794u;
    r->a[2] = a2;
    d0 = (uint16_t)((uint16_t)rd16(m, a4 + 0xBAu) ^ 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;     /* eori.w keeps the high half */
    wr16(m, a2 + 1u, d0);

    /* 0x153F7A move.w $46(a4),d0 ; 0x153F7E move.w $4a(a4),d1 ;
     * 0x153F82 subq.w #$2,d1 ; 0x153F84 move.w $cc(a4),d4. */
    d0 = (uint16_t)rd16(m, a4 + 0x46u);
    d1 = (uint16_t)((uint16_t)rd16(m, a4 + 0x4Au) - 2u);
    d4 = (uint16_t)rd16(m, a4 + 0xCCu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    push_long(m, r, 0x153F8Eu);                 /* 0x153F88 jsr $a66ec */
    if (Ea_0A66EC(m, r) < 0)
        return -1;

    /* 0x153F8E movea.l $4(a4),a0 ; 0x153F92 tst.l a0 ; 0x153F94 beq.w ;
     * 0x153F98 move.w #$0,$10(a0). */
    a0 = rd32(m, a4 + 0x04u);
    r->a[0] = a0;
    if (a0 != 0u)
        wr16(m, a0 + 0x10u, 0u);

    push_long(m, r, 0x153FA4u);                 /* 0x153F9E jsr $14f316 */
    if (Ea_14F316(m, r) < 0)
        return -1;

    /* 0x153FA4 jmp $3aac.l: real tail jump, nothing pushed; 0x003AAC ends in
     * the 0x3A72 tail whose rts pops the handler's return address. */
    if (Ea_003AAC(m, r) < 0)
        return -1;
    r->pc = ret;
    return 0;
}
