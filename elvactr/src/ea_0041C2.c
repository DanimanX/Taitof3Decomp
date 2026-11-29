/* ROM 0x0041C2: play the sound id held at (A3), advance the animation cursor
 * A3 by one word, store it at A4+0x1C and, when bit 13 of A4+0x5E is set,
 * add the step at A4+0x44 to A4+0xB6. */
#include "ea_auto.h"

int Ea_0041C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3], a4 = r->a[4];
    uint16_t d0;

    push_word(m, r, rd16(m, a3));                  /* 0x0041C2 move.w (a3),-(a7) */
    push_long(m, r, 0x0041CAu);                    /* 0x0041C4 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x0041CA lea.l $2(a7),a7 */
    a3 = (a3 & 0xFFFF0000u) | (uint16_t)((uint16_t)a3 + 2u); /* 0x0041CE addq.w #$2,a3 */
    r->a[3] = a3;

    wr32(m, a4 + 0x1Cu, a3);                       /* 0x0041FE move.l a3,$1c(a4) */
    if ((rd16(m, a4 + 0x5Eu) & 0x0004u) != 0u) {   /* 0x004202 bftst $5e(a4){13:1} ; beq */
        d0 = rd16(m, a4 + 0x44u);                  /* 0x00420A move.w $44(a4),d0 */
        r->d[0] = set_word(r->d[0], d0);
        if ((int16_t)d0 > 0)                       /* 0x00420E ble */
            wr16(m, a4 + 0xB6u, (uint16_t)(rd16(m, a4 + 0xB6u) + d0)); /* 0x004210 */
    }
    r->a[7] = sp + 4u;                             /* 0x004214 rts */
    return 0;
}
