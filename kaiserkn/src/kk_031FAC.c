/* ROM 0x031FAC: store table pointer A0 at A2+0x134, clear A2+0x58, and enter 0x02A8A2 (which yields 1 frame at 0x000A86). */
#include "kk_auto.h"

int Kk_031FAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];

    wr32(m, a2 + 0x0134u, a0);                                       /* 0x031FAC move.l a0,$134(a2) */
    wr16(m, a2 + 0x0058u, 0u);                                       /* 0x031FB0 clr.w $58(a2) */
    push_long(m, r, 0x00031FBAu);                                    /* 0x031FB4 jsr $2a8a2.l */
    /* ROM 0x02A8A2: yield 1 frame via jsr $A86. */
    push_word(m, r, 0x0001u);                                        /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
    /* 0x031FBA..0x031FF2 (no capture reaches it yet, not counted) */
}
