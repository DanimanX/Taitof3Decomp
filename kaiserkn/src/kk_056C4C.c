/* ROM 0x056C4C: if A5+0x6364 is non-zero, update sound command parameters via 0x097068. */
#include "kk_auto.h"

int Kk_056C4C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cmd = rd16(m, r->a[5] + 0x6364u);                     /* 0x056C4C tst.w $6364(a5) */

    if (cmd != 0u) {                                               /* 0x056C50 beq.b $56c6a */
        push_word(m, r, 0x0000u);                                  /* 0x056C52 move.w #0,-(a7) */
        push_word(m, r, 0x0068u);                                  /* 0x056C56 move.w #$68,-(a7) */
        push_word(m, r, 0x0030u);                                  /* 0x056C5A move.w #$30,-(a7) */
        push_word(m, r, cmd);                                      /* 0x056C5E move.w $6364(a5),-(a7) */
        push_long(m, r, 0x00056C68u);                              /* 0x056C62 jsr $97068.l */
        if (Kk_097068(m, r) < 0) return -1;
        r->a[7] += 8u;                                             /* 0x056C68 addq.l #8,a7 */
    }

    r->a[7] += 4u;                                                 /* 0x056C6A rts */
    return 0;
}
