/* ROM 0x01CA66: task continuation after the Line-A 0xA010 yield at 0x01CA62 —
 * D2 is the countdown of a two-frame cycle: it is decremented by two and, when
 * it borrows (D2 < 2), reset to 6 and 0x001C24 is called with the long
 * A5+0x348 plus the words D3, D4 and 1 (advancing both D3 and D4); either way
 * the word A5-0x7D60 is decremented by two, then the task pushes the
 * one-frame delay word and yields again at the $A010 at 0x01CA92 (the
 * capture's post state is taken there). */
#include "bb_auto.h"

int Bb_01CA66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3, d4;

    r->a[7] += 2u;                             /* 0x01CA66 addq.l #$2,a7 */
    if ((uint16_t)r->d[2] < 2u) {              /* 0x01CA68 subq.w #$2,d2 ; 0x01CA6A bcc 0x01CA8A */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 6u;    /* 0x01CA6C move.w #$6,d2 */
        push_long(m, r, rd32(m, a5 + 0x0348u));    /* 0x01CA70 move.l $348(a5),-(a7) */
        push_word(m, r, (uint16_t)r->d[3]);        /* 0x01CA74 move.w d3,-(a7) */
        push_word(m, r, (uint16_t)r->d[4]);        /* 0x01CA76 move.w d4,-(a7) */
        push_word(m, r, 1u);                       /* 0x01CA78 move.w #$1,-(a7) */
        push_long(m, r, 0x0001CA82u);              /* 0x01CA7C jsr $1c24.l */
        if (Bb_001C24(m, r) < 0)
            return -1;
        r->a[7] += 0x00Au;                         /* 0x01CA82 adda.w #$a,a7 */
        d3 = (uint16_t)((uint16_t)r->d[3] + 1u);   /* 0x01CA86 addq.w #$1,d3 */
        d4 = (uint16_t)((uint16_t)r->d[4] + 1u);   /* 0x01CA88 addq.w #$1,d4 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    } else {
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - 2u);
    }
    wr16(m, a5 - 0x7D60u,                      /* 0x01CA8A subq.w #$2,-$7d60(a5) */
         (uint16_t)(rd16(m, a5 - 0x7D60u) - 2u));
    /* 0x01CA8E move.w #$1,-(a7) ; 0x01CA92 $a010: yield one frame; the
     * capture's post state is taken at the trap. */
    push_word(m, r, 1u);
    r->pc = 0x0001CA92u;
    return 0;
}
