/* ROM 0x0C1D6C: from the object page at A4, pick the table entry at
 * A4+0x72 (+ index-word at A4+0x82 times 16), read its +0xC flag word and
 * publish its low nibble, a "bit4 clear" 0/1 byte and the 0x40 test into the
 * record at A0 (= *(A4+0x3E)) and A4+0x96/0x98. */
#include "ea_auto.h"

int Ea_0C1D6C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0, a1, d0, d1, d2;
    uint16_t v;

    a0 = rd32(m, a4 + 0x3Eu);                       /* 0x0C1D6C movea.l $3E(a4),a0 */
    a1 = rd32(m, rd32(m, a4 + 0x72u));              /* 0x0C1D70 movea.l ([$72,a4]),a1 (memory indirect) */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x82u));    /* 0x0C1D76 move.w $82(a4),d0 */
    if ((uint16_t)d0 != 0u) {                       /* 0x0C1D7A beq */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 16); /* 0x0C1D7C muls.w #$10 */
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;       /* 0x0C1D80 adda.w d0,a1 */
    }

    d0 = rd32(m, a1 + 0x0Cu);                       /* 0x0C1D82 move.l $C(a1),d0 */
    d1 = set_word(r->d[1], (uint16_t)d0);           /* 0x0C1D86 move.w d0,d1 */
    d2 = set_word(r->d[2], (uint16_t)d0);           /* 0x0C1D88 move.w d0,d2 */
    v = (uint16_t)((uint16_t)d0 & 0x000Fu);         /* 0x0C1D8A andi.w #$F,d0 */
    d0 = (d0 & 0xFFFF0000u) | v;
    wr16(m, a0 + 0x10u, v);                         /* 0x0C1D8E move.w d0,$10(a0) */

    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x0010u); /* 0x0C1D92 andi.w #$10,d1 */
    /* 0x0C1D96 seq.b d0: 0xFF when (V.w & 0x10) == 0, then ext.w */
    d0 = (d0 & 0xFFFFFF00u) | (((uint16_t)d1 == 0u) ? 0xFFu : 0x00u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)d0; /* 0x0C1D98 ext.w */
    wr16(m, a4 + 0x96u, (uint16_t)d0);              /* 0x0C1D9A */
    wr16(m, a4 + 0x98u, 2u);                        /* 0x0C1D9E */

    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 & 0x0040u); /* 0x0C1DA4 andi.w #$40,d2 */
    if ((uint16_t)d2 != 0u)                         /* 0x0C1DA8 beq */
        wr16(m, a4 + 0x98u, 4u);                    /* 0x0C1DAA */

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                  /* 0x0C1DB0 rts */
    return 0;
}
