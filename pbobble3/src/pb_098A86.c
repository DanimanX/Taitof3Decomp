/* ROM 0x098A86: wait for flag A5+0x30CF or D7 countdown, then either set A5-0x3F6=0 / advance to 0x098AA2 or snap A5+0x30D2=0xD0 / A5-0x3F6=1 / D7=0x3B / advance to 0x098AD0. */
#include "pb_auto.h"

int Pb_098A86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x30CFu) != 0u) {               /* 0x098A86..0x098A8A tst.b $30cf(a5) ; bne.w $98ab6 */
        wr16(m, a5 + 0x30D2u, 0x00D0u);             /* 0x098AB6 move.w #$d0, $30d2(a5) */
        wr16(m, a5 - 0x03F6u, 0x0001u);             /* 0x098ABC move.w #$1, -$3f6(a5) */
        r->d[7] = set_word(r->d[7], 0x003Bu);       /* 0x098AC2 move.w #$3b, d7 */
        wr32(m, a5 - 0x03DAu, 0x00098AD0u);         /* 0x098AC6 move.l #$98ad0, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x098ACE rts */
        return 0;
    }

    {
        uint16_t d7w = (uint16_t)(r->d[7] - 1u);    /* 0x098A8E dbra d7, $98a7c */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            wr32(m, a5 - 0x03DAu, 0x00098A86u);     /* 0x098A7C move.l #$98a86, -$3da(a5) */
            r->a[7] += 4u;                          /* 0x098A84 rts */
            return 0;
        }
    }

    wr16(m, a5 - 0x03F6u, 0x0000u);                 /* 0x098A92 move.w #$0, -$3f6(a5) */
    wr32(m, a5 - 0x03DAu, 0x00098AA2u);             /* 0x098A98 move.l #$98aa2, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098AA0 rts */
    return 0;
}
