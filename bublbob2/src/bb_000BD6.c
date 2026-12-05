/* ROM 0x000BD6: start/credit step: queue the palette refresh 0x046590, then
 * ask 0x0015D0 whether a game can start (D0.b = 0xFF when it can). Only the
 * "yes" branch is captured: it sets up the frame of task slot 5 through
 * Line-A 0xA041 (0x0E974C copies the long of A5-0x7FE4[5] into A6-8) and the
 * capture closes at the trap (0x000C04), with SP back at
 * the entry value because the pushed word replaces the 2 bytes dropped at
 * 0x000BD6. The D0 != 0xFF branch (0x000BEC dc.w $a042) is not reached by
 * any capture. */
#include "bb_auto.h"

int Bb_000BD6(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x000BD6 addq.l #$2,a7 */
    push_long(m, r, 0x00000BDEu);               /* 0x000BD8 jsr $46590.l */
    if (Bb_046590(m, r) < 0)
        return -1;
    push_long(m, r, 0x00000BE2u);               /* 0x000BDE jsr $15d0(pc) */
    if (Bb_0015D0(m, r) < 0)
        return -1;
    if ((uint8_t)r->d[0] == 0xFFu) {            /* 0x000BE2 cmpi.b #$ff,d0 ; 0x000BE6 beq.s */
        push_word(m, r, 5u);                    /* 0x000C00 move.w #$5,-(a7) */
        return 0;                               /* 0x000C04 dc.w $a041: capture exit */
    }
    push_word(m, r, 5u);                        /* 0x000BE8 move.w #$5,-(a7) */
    /* 0x000BEC dc.w $a042 (no capture reaches it yet, not counted) */
    return -1;
}
