/* ROM 0x005E12: slide A5-0x62C scroll offset by +0x10 per frame for 14 frames (D0 = 13..0), yielding via trap #$5 each step. */
#include "pb_auto.h"

int Pb_005E12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    switch (r->pc) {
    case 0x00005E12u: goto L_005E12;
    case 0x00005E1Eu: goto L_005E1E;
    default: return -1;
    }

L_005E12:
    r->d[0] = set_word(r->d[0], 0x000Du);           /* 0x005E12 move.w #$d, d0 */

L_005E16:
    wr16(m, a5 - 0x062Cu, (uint16_t)(rd16(m, a5 - 0x062Cu) + 0x0010u)); /* 0x005E16 addi.w #$10, -$62c(a5) */
    r->pc = 0x00005E1Cu;                            /* 0x005E1C trap #$5 */
    return 0;

L_005E1E:
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);       /* 0x005E1E dbra d0, $5e16 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0xFFFFu) {
        goto L_005E16;
    }
    r->pc = 0x00005E22u;                            /* 0x005E22 rts */
    return 0;
}
