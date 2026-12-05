/* ROM 0x01CA5A: continuation after the Line-A 0xA01F copy queued at 0x01CA56 —
 * drop the 16 argument bytes left on the stack, push the one-frame delay word
 * and suspend the task with Line-A 0xA010 (0x0E9716).  The capture ends at the
 * trap 0x01CA62 (same frame). */
#include "bb_auto.h"

int Bb_01CA5A(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                          /* 0x01CA5A adda.w #$10,a7 */
    push_word(m, r, 1u);                       /* 0x01CA5E move.w #$1,-(a7) */
    /* 0x01CA62 dc.w $a010: suspend the task for one frame; the capture's post
     * state is taken at this trap.

     * 0x01CA66 addq.l #$2,a7 ; 0x01CA68 subq.w #$2,d2 ; 0x01CA6A bcc
     * 0x01CA8A ; 0x01CA6C move.w #$6,d2 ; 0x01CA70 move.l $348(a5),-(a7) ;
     * 0x01CA74 move.w d3,-(a7) ; 0x01CA76 move.w d4,-(a7) ; 0x01CA78
     * move.w #$1,-(a7) ; 0x01CA7C jsr $1c24 ; 0x01CA82 adda.w #$a,a7 ;
     * 0x01CA86/0x01CA88 addq.w #$1,d3/d4 ; 0x01CA8A subq.w #$2,-$7d60(a5) ;
     * 0x01CA8E push 1 ; 0x01CA92 dc.w $a010 ; 0x01CA96 addq.l #$2,a7 ;
     * 0x01CA98..0x01CB02 clear d0/d6, mask d5 to 0x3fc and store the pair
     * 0x00000000/0x00000000 at $630000+d5 and every 0x400 up to $7c00, then
     * (0x01CB68..0x01CBAE, the same stores with the full-format extension
     * words $8000,$8400,...,$9c00) up to 0x01CBB8 dbra d1, 0x01CBBC push
     * 0x3c; 0x01CBC0 dc.w $a010 — no capture reaches these, not counted. */
    r->pc = 0x0001CA62u;                       /* post PC of the capture */
    return 0;
}
