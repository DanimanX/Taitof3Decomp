/* ROM 0x02F952: task segment; call 0x02ED28 (which keeps the return address in A4), set A2+0x58 = 0x40 and yield 1 frame via 0x02A8A2 */
#include "kk_auto.h"

int Kk_02F952(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x02F956u) {                      /* 0x02F956 bra.w $2e88c: 0x02ED28 comes back here with its jmp (a4) */
        r->pc = 0x02E88Cu;
        return 0;
    }
    if (r->pc != 0x02F952u) return -1;

    push_long(m, r, 0x02F956u);                    /* 0x02F952 jsr $2ed28(pc) */
    r->a[4] = rd32(m, r->a[7]);                    /* 0x02ED28 movem.l (a7)+,a4 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x58u, 0x0040u);             /* 0x02ED2C move.w #$40,$58(a2) */
    r->d[1] = 7u;                                  /* 0x02ED32 moveq #8 ; 0x02ED34 subq.w #1 */
    push_long(m, r, 0x02ED3Eu);                    /* 0x02ED38 jsr $2a8a2 */
    push_word(m, r, 1u);                           /* 0x02A8A2 move.w #1,-(a7) */
    push_long(m, r, 0x02A8AAu);                    /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
