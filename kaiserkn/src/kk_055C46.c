/* ROM 0x055C46: task yielding each frame until A5-0x7ED4 < 0xD0, then calling 0x054D40 and exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_055C46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x055C46u: goto L_055C46;
    case 0x055C4Eu: goto L_055C4E;
    default: return -1;
    }

L_055C46:
    /* 0x055C46 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x055C4A jsr $a86.w */
    push_long(m, r, 0x00055C4Eu);
    r->pc = 0x000A86u;
    return 0;

L_055C4E:
    /* 0x055C4E addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x055C50 cmpi.w #$d0, -$7ed4(a5) ; 0x055C56 bge.w $55c46 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) >= 0x00D0) {
        goto L_055C46;
    }
    /* 0x055C5A jsr $54d40.l */
    push_long(m, r, 0x00055C60u);
    if (Kk_054D40(m, r) != 0) return -1;
    /* 0x055C60 jsr $cfe.w */
    push_long(m, r, 0x00055C64u);
    r->pc = 0x000CFEu;
    return 0;
}
