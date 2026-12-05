/* ROM 0x0B6638: stage-1 task loop head. The task yields one frame (Line-A
 * $A010), services the 72 items / HUD / 0x0B2E60 (0x0AB9D8), and then - only
 * while the mode byte A5-0x326B is 2 and the timer A5+0x6DBA is below 0x23A -
 * looks for a nonzero byte in the two 20-byte player input records based at
 * A5-0x7918 (index D7*0x14): a set mask writes 0xFFFF (pending music command)
 * to A5+0x20C8 and runs the music service 0x045B5C, except when A5+0x21C is
 * set and the mode byte is not 2 (then nothing happens). With no input mask at
 * all the word A5+0x6DBA is decremented: a borrowing decrement falls through
 * to the rts at 0x0B6674, otherwise the task re-yields at 0x0B6638 (the head
 * of this routine, so the loop is modelled here).
 *
 * 0B6638 move.w #$1,-(a7) ; 0B663C dc.w $a010 (yield) ; 0B663E nop ;
 * 0B6640 addq.l #$2,a7 ; 0B6642 jsr 0x0AB9D8 ;
 * 0B6648 cmpi.b #$2,-$326B(a5) ; bne 0B666E ;
 * 0B6650 cmpi.w #$23A,$6DBA(a5) ; bge 0B666E ; 0B6658 move.w #$1,D7 ;
 * 0B665C move.w D7,D1 ; mulu.w #$14,D1 ; 0B6662 move.b $86E8(a5,D1.w),D1 ;
 * 0B6668 bne 0B6676 ; 0B666A dbra D7,0B665C ; 0B666E subq.w #$1,$6DBA(a5) ;
 * bcc 0B6638 ; 0B6674 rts ; 0B6676 tst.b $21C(a5) ; beq 0B6684 ;
 * cmpi.b #$2,-$326B(a5) ; bne 0B6690 ; 0B6684 move.w #$FFFF,$20C8(a5) ;
 * jsr 0x045B5C ; 0B6690 rts.
 *
 * 0x0B6640 (the addq after the yield) is the accepted entry Bb_0B6640
 * (src/bb_0B6640.c); this file repeats its body so that the `bcc 0x0B6638`
 * re-yield has a target inside the routine.
 *
 * Capture: a pair taken at 0x0B6638 itself crosses the $A010 frame (and would
 * carry a whole frame of the other tasks' writes), so the recorded capture
 * injects the call at 0x0B6642 - the instruction after `addq.l #2,a7`, where
 * SP equals the routine's entry SP (the one-word push and the addq cancel) -
 * and closes at the return address. Two pokes select the two exits:
 * F3_INJECT=0B6642 F3_INJECT_AT=01B6E0 F3_NOIRQ=1 F3_POKE16=40EDBA=0000
 * F3_POKE8=4006E8=00,4006FC=00 (no input -> counter borrow -> 0x0B6674) and
 * F3_POKE8=4006FC=01 (input found -> 0x0B6690), state P_play2500. */
#include "bb_auto.h"

int Bb_0B6638(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d7, t;
    uint8_t b;

head:
    push_word(m, r, 1u);                        /* 0x0B6638 move.w #$1,-(a7) */
    /* 0x0B663C dc.w $a010 -> 0x0E9716: task yield for one frame; nothing
     * observable happens before the trap. */
    r->a[7] += 2u;                              /* 0x0B6640 addq.l #$2,a7 (0x0B663E nop) */

    push_long(m, r, 0x000B6648u);               /* 0x0B6642 jsr $ab9d8.l */
    if (Bb_0AB9D8(m, r) < 0)
        return -1;

    /* A5-0x326B is 2 and A5+0x6DBA is 0 in every capture: the two early
     * exits to 0x0B666E (mode != 2, timer >= 0x23A) are no capture reaches
     * them yet, not counted. */
    if (rd8(m, a5 - 0x326Bu) != 2u)             /* 0x0B6648 cmpi.b #2 ; 0x0B664E bne */
        goto counter;
    if ((int16_t)rd16(m, a5 + 0x6DBAu) >= 0x023A) /* 0x0B6650 cmpi.w #$23a ; 0x0B6656 bge */
        goto counter;

    d7 = 1u;                                    /* 0x0B6658 move.w #$1,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    for (;;) {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d7; /* 0x0B665C move.w d7,d1 */
        r->d[1] = (uint32_t)(uint16_t)((r->d[1] & 0xFFFFu) * 0x14u); /* 0x0B665E mulu.w #$14,d1 */
        /* 0x0B6662 move.b $86e8(a5,d1.w),d1: d16 0x86E8 sign-extends to
         * -0x7918, the 20-byte input record of player D7 */
        b = rd8(m, (uint32_t)((int32_t)a5 - 0x7918 +
                             (int32_t)(int16_t)(r->d[1] & 0xFFFFu)));
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        if (b != 0u)                            /* 0x0B6668 bne 0x0B6676 */
            goto input;
        d7 = (uint16_t)(d7 - 1u);               /* 0x0B666A dbra d7,0x0B665C */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu)
            break;
    }

counter:
    t = rd16(m, a5 + 0x6DBAu);                  /* 0x0B666E subq.w #$1,$6dba(a5) */
    wr16(m, a5 + 0x6DBAu, (uint16_t)(t - 1u));
    if (t != 0u)                                /* 0x0B6672 bcc 0x0B6638 */
        goto head;                              /* (no capture reaches this re-yield, */
                                                /* not counted: it spans another frame) */
    r->a[7] += 4u;                              /* 0x0B6674 rts */
    return 0;

input:
    if (rd8(m, a5 + 0x021Cu) != 0u) {           /* 0x0B6676 tst.b $21c(a5) ; 0x0B667A beq */
        if (rd8(m, a5 - 0x326Bu) != 2u) {       /* 0x0B667C-0x0B6682 cmpi.b #2 ; bne */
            /* 0x0B6690 (no capture reaches this branch yet, not counted): the
             * mode byte can only flip under an interrupt, which is masked */
            r->a[7] += 4u;
            return 0;
        }
    }
    wr16(m, a5 + 0x20C8u, 0xFFFFu);             /* 0x0B6684 move.w #$FFFF,$20c8(a5) */
    push_long(m, r, 0x000B6690u);               /* 0x0B668A jsr $045b5c.l */
    if (Bb_045B5C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0B6690 rts */
    return 0;
}
