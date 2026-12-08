/* ROM 0x049E88: tick the countdown at (A3)+1 and queue one animation frame:
 * pick a size word from the table at 0x49F26 (indices <= 0x11 directly, above
 * that (n&1)+0x12), a sprite pointer from the long table at 0x49F1A indexed by
 * D7, advance the frame counter at (A3)+2 mod 10 and jump into the queue
 * routine 0x2D184 (list A5-0x1496) or 0x2DD84 (list A5+0x982), chosen by (A3). */
#include "gl_auto.h"

int Gl_049E88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint16_t w;
    uint8_t b;

    /* 0x049E88 tst.b $1(a3) ; bmi.b $49e86 (rts) */
    if ((int8_t)rd8(m, a3 + 1u) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    /* 0x049E8E tst.b -$34ef(a5) ; beq.b $49e80 */
    if (rd8(m, a5 - 0x34EFu) == 0) {
        goto l_49e80;
    }
    /* 0x049E94 tst.b -$5ce4(a5) ; bne.b $49e80 */
    if (rd8(m, a5 - 0x5CE4u) != 0) {
        goto l_49e80;
    }
    /* 0x049E9A subq.b #$1, $1(a3) ; 0x049E9E bmi.b $49e86 */
    b = (uint8_t)(rd8(m, a3 + 1u) - 1u);
    wr8(m, a3 + 1u, b);
    if ((int8_t)b < 0) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x049EA0 moveq #$c, d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x049EA2 moveq #$0, d5 ; 0x049EA4 move.b $1(a3), d5 */
    r->d[5] = (uint32_t)(uint8_t)rd8(m, a3 + 1u);
    /* 0x049EA8 cmpi.w #$11, d5 ; bls.b $49eb6 */
    if (r->d[5] > 0x11u) {
        /* 0x049EAE andi.w #$1, d5 ; 0x049EB2 addi.w #$12, d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 1u) + 0x12u);
    }
    /* 0x049EB6 move.w $6e(a16,d5.w*2), d5  (table at 0x49F26) */
    w = rd16(m, 0x0049F26u + (uint32_t)((int16_t)r->d[5] & 0xFFFF) * 2u);
    r->d[5] = set_word(r->d[5], w);
    /* 0x049EBC movea.l $5c(a16,d7.w*4), a0  (table at 0x49F1A) */
    r->a[0] = rd32(m, 0x0049F1Au
                      + (uint32_t)((int16_t)(r->d[7] & 0xFFFFu)) * 4u);

    /* 0x049EC2 addq.w #$1, $2(a3) ; 0x049EC6 cmpi.w #$a, $2(a3) ; bcs.b $49ed2 */
    w = (uint16_t)(rd16(m, a3 + 2u) + 1u);
    wr16(m, a3 + 2u, w);
    if (w >= 0x000Au) {
        /* 0x049ECE clr.w $2(a3) */
        wr16(m, a3 + 2u, 0u);
    }

    /* 0x049ED2 tst.b (a3) ; bne.b $49ef8 */
    if (rd8(m, a3) == 0) {
        /* 0x049ED6 movem.l d0-d1, -(a7) */
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        /* 0x049EDA jsr $2d184.l */
        push_long(m, r, 0x00049EE0u);
        Gl_02D184(m, r);
        /* 0x049EE0 movem.l (a7)+, d0-d1 */
        r->d[0] = rd32(m, r->a[7]);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        /* 0x049EE4 moveq #$c, d3 */
        r->d[3] = 0x0000000Cu;
        /* 0x049EE6 move.w $2(a3), d5 ; 0x049EEA lsr.w #$1, d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a3 + 2u) >> 1));
        /* 0x049EEC lea.l $c0bf6.l, a0 */
        r->a[0] = 0x000C0BF6u;
        /* 0x049EF2 jmp $2d184.l (tail call: the callee's rts pops our caller's PC) */
        return Gl_02D184(m, r);
    }

    /* 0x049EF8 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x049EFC jsr $2dd84.l */
    push_long(m, r, 0x00049F02u);
    Gl_02DD84(m, r);
    /* 0x049F02 movem.l (a7)+, d0-d1 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    /* 0x049F06 moveq #$c, d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x049F08 move.w $2(a3), d5 ; 0x049F0C lsr.w #$1, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a3 + 2u) >> 1));
    /* 0x049F0E lea.l $c0bf6.l, a0 */
    r->a[0] = 0x000C0BF6u;
    /* 0x049F14 jmp $2dd84.l (tail call) */
    return Gl_02DD84(m, r);

l_49e80:
    /* 0x049E80 move.w #$ffff, $1(a3) */
    wr16(m, a3 + 1u, 0xFFFFu);
    /* 0x049E86 rts */
    r->a[7] += 4u;
    return 0;
}
