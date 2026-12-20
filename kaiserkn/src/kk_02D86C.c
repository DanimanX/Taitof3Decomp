/* ROM 0x02D86C: task segment; pop return address into A4, set D0.w to 0x47 (if *(A2+0x30)+0x5A == 0) or 0x16, and call 0x02A96A -> 0x02A8A2 -> jsr $A86. */
#include "kk_auto.h"

int Kk_02D86C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ptr;
    uint16_t d0w;

    switch (r->pc) {
    case 0x02D86Cu:
        goto L_02D86C;
    default:
        return -1;
    }

L_02D86C:
    /* 0x02D86C  movem.l (a7)+, a4 */
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x02D870  tst.w ([$30,a2], $5a) ; 0x02D878  bne.b $2d886 */
    ptr = rd32(m, r->a[2] + 0x30u);
    if (rd16(m, ptr + 0x5Au) == 0u) {
        /* 0x02D87A  move.w #$47, d0 ; 0x02D87E  jsr $2a96a.l */
        d0w = 0x0047u;
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0002D884u);
    } else {
        /* 0x02D886  move.w #$16, d0 ; 0x02D88A  jsr $2a96a.l */
        d0w = 0x0016u;
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x0002D890u);
    }

    /* 0x02A96A  move.w d0, $58(a2) */
    wr16(m, r->a[2] + 0x58u, d0w);
    /* 0x02A96E  moveq #$8, d1 ; 0x02A970  subq.w #$1, d1 ; 0x02A972  bmi.w $2a500 (never taken, d1=7) */
    r->d[1] = 7u;
    /* 0x02A976  jsr $2a8a2(pc) */
    push_long(m, r, 0x0002A97Au);
    /* 0x02A8A2  move.w #$1, -(a7) ; 0x02A8A6  jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x000A86u;
    return 0;
}
