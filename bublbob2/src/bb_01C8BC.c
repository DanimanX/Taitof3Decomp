/* ROM 0x01C8BC: resume point of a text/sprite fill task — drop the argument
 * word (adda.w #$4,a7), take the destination cursor from D0 (movea.l d0,a1)
 * and point A2 at the descriptor table 0x01C8FA, then yield one frame through
 * Line-A 0xA010. On resume it walks the table (count d7, value d6) and fills
 * 0xE0 words per entry: the count into the stream at A3 (A0, advanced) and the
 * value merged into the word read at A4 (A1, advanced; bits 7-4 := d6&0xF,
 * bits 3-0 and 8 forced to 1 by #$10F); count 0 ends the table and runs
 * 0x01C98A, which clears A5+0x344.
 * The capture ends at the 0xA010 trap 0x01C8CA (same frame), so only the
 * prefix up to the yield is measured. */
#include "bb_auto.h"

int Bb_01C8BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->d[0];       /* 0x01C8C0 movea.l d0,a1 */
    uint32_t a2 = 0x0001C8FAu;                 /* 0x01C8C2 lea $1c8fa(pc),a2 */

    r->a[7] += 4u;                             /* 0x01C8BC adda.w #$4,a7 */
    r->a[1] = a1;
    r->a[2] = a2;
    push_word(m, r, 1u);                       /* 0x01C8C6 move.w #$1,-(a7) */
    /* 0x01C8CA dc.w $a010: suspend the task for one frame (0x0E9716); the
     * capture's post state is taken at this trap. */
    r->pc = 0x0001C8CAu;                       /* post PC of the capture */

    /* 0x01C8CE addq.l #$2,a7 ; 0x01C8D0 move.w (a2)+,d7 ; 0x01C8D2 beq
     * 0x01C8F0 ; 0x01C8D4 move.w (a2)+,d6 ; 0x01C8D6 move.w #$df,d1 ;
     * 0x01C8DA movea.l a0,a3 ; 0x01C8DC movea.l a1,a4 ; 0x01C8DE move.w
     * d7,(a3)+ ; 0x01C8E0 move.w (a4),d0 ; 0x01C8E2 ori.w #$10f,d0 ;
     * 0x01C8E6 bfins d6,d0{24:4} ; 0x01C8EA dbra d1 ; 0x01C8EE bra 0x01C8C6 ;
     * 0x01C8F0 bsr.w 0x01C98A ; 0x01C8F4 clr.b $344(a5) ; 0x01C8F8 rts —
     * no capture reaches these (each table entry needs its own frame and
     * 0x01C98A is not translated), not counted.  The table at 0x01C8FA holds
     * the (count, value) word pairs 0xFFFF/0xEEEE, 0xEEEE/0xDDDD, ...
     * 0xCCCC/0xBBBB and a terminating 0. */
    (void)a0;
    return 0;
}
