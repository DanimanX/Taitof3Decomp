/* ROM 0x055C64: task yielding each frame until A5-0x7ED4 >= 0xE0, then calling 0x054D9A and exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_055C64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x055C64u: goto L_055C64;
    case 0x055C6Cu: goto L_055C6C;
    default: return -1;
    }

L_055C64:
    /* 0x055C64 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x055C68 jsr $a86.w */
    push_long(m, r, 0x00055C6Cu);
    r->pc = 0x000A86u;
    return 0;

L_055C6C:
    /* 0x055C6C addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x055C6E cmpi.w #$e0, -$7ed4(a5) ; 0x055C74 blt.w $55c64 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) < 0x00E0) {
        goto L_055C64;
    }
    /* 0x055C78 jsr $54d9a(pc) */
    push_long(m, r, 0x00055C7Cu);
    if (Kk_054D9A(m, r) != 0) return -1;
    /* 0x055C7C jsr $cfe.w */
    push_long(m, r, 0x00055C80u);
    r->pc = 0x000CFEu;
    return 0;
}
