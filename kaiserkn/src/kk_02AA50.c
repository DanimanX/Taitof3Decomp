/* ROM 0x02AA50: save D0.w and D1.l, swap D0, store new D0.w to A2+0x58 via 0x02AA22, set D1=7, and yield 1 frame at 0x000A86 via 0x02A8A2. */
#include "kk_auto.h"

int Kk_02AA50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    push_word(m, r, (uint16_t)d0);                                 /* 0x02AA50 move.w d0,-(a7) */
    push_long(m, r, d1);                                           /* 0x02AA52 move.l d1,-(a7) */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02AA54 swap d0 */
    r->d[0] = d0;
    push_long(m, r, 0x0002AA5Au);                                  /* 0x02AA56 jsr $2aa22(pc) */

    /* ROM 0x02AA22: store D0.w to A2+0x58, set D1=7, and yield via 0x02A8A2. */
    wr16(m, a2 + 0x58u, (uint16_t)d0);                             /* 0x02AA22 move.w d0,$58(a2) */
    r->d[1] = 7u;                                                  /* 0x02AA26 moveq #$8,d1 ; 0x02AA28 subq.w #$1,d1 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */

    /* ROM 0x02A8A2: yield 1 frame via jsr $A86. */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
    /* 0x02AA5A..0x02AAB4 (no capture reaches it yet, not counted) */
}
