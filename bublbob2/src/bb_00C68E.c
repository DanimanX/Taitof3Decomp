/* ROM 0x00C68E: play-time task continuation after the Line-A 0xA010 yield at
 * 0x00C68A — tick the play-time counter A5+0x198 (when it is still >= 0 after
 * the decrement, 0x00C936 refreshes the seconds/minutes tiles; a non-zero D3
 * from it rescans the display through 0x00C430), then tick the countdown
 * A5+0x19A: at 0x14 it queues 0x01C7AE through Line-A 0xA011 and sets
 * A5+0x201, and when it has gone negative it waits ten frames with Line-A
 * 0xA010 at 0x00C6D2 (where the capture's post state is taken); otherwise it
 * returns to 0x00C430. */
#include "bb_auto.h"

int Bb_00C68E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;

    r->a[7] += 2u;                             /* 0x00C68E addq.l #$2,a7 */
    w = (uint16_t)(rd16(m, a5 + 0x0198u) - 1u); /* 0x00C690 subq.w #$1,$198(a5) */
    wr16(m, a5 + 0x0198u, w);
    if ((w & 0x8000u) == 0u) {                 /* 0x00C694 bmi 0x00C6A0 */
        push_long(m, r, 0x0000C69Au);          /* 0x00C696 bsr $c936 */
        if (Bb_00C936(m, r) < 0)
            return -1;
        if (r->d[3] != 0u)                     /* 0x00C69A tst.l d3 ; bne 0x00C430 */
            return -1;                         /* 0x00C430 is outside this routine */
    }
    w = (uint16_t)(rd16(m, a5 + 0x019Au) - 1u); /* 0x00C6A0 subq.w #$1,$19a(a5) */
    wr16(m, a5 + 0x019Au, w);
    if (w == 0x0014u) {                        /* 0x00C6A4 cmpi.w #$14,$19a(a5) */
        /* 0x00C6AC push 0xc ; push 1 ; 0x00C6B4 pea $1c7ae ; 0x00C6BA $a011
         * (Line-A queue, not translated) ; 0x00C6C0 move.b #$1,$201(a5).
         * No capture reaches this path. */
        return -1;
    }
    if ((w & 0x8000u) == 0u)                   /* 0x00C6C6 tst.w $19a(a5) ; bpl 0x00C430 */
        return -1;
    /* 0x00C6CE move.w #$a,-(a7) ; 0x00C6D2 $a010: ten-frame wait; the
     * capture's post state is taken at the trap. */
    push_word(m, r, 0x000Au);
    r->pc = 0x0000C6D2u;
    return 0;
}
