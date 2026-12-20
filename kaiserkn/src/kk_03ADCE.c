/* ROM 0x03ADCE: AI wait/hitstun loop; jumps to 0x03A03E if D6 bit 31 is 0, else clears A2+0x58, calls Kk_02A770, and yields 1 frame via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

int Kk_03ADCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((r->d[6] & 0x80000000u) == 0u) {                           /* 0x03ADCE..0x03ADD2 btst.b #$1f, d6 ; beq.w $3a03e */
        r->pc = 0x0003A03Eu;
        return 0;
    }

    wr16(m, a2 + 0x58u, 0x0000u);                                  /* 0x03ADD6 clr.w $58(a2) */

    push_long(m, r, 0x0003ADE0u);                                  /* 0x03ADDA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    /* 0x03ADE0 jsr $2a8a2.l ; 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w */
    push_long(m, r, 0x0003ADE6u);
    push_word(m, r, 0x0001u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x00000A86u;
    return 0;
}
