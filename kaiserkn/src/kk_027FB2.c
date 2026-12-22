/* ROM 0x027FB2: task setting up a 0x20-byte frame (offset -0x1C=-0x40, callback -0x18=0x028034) and calling Kk_027FDE each frame until A5+0x40ED==1, then exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_027FB2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00027FB2u: break;
    case 0x00027FCCu: goto L_027FCC;
    default: return -1;
    }

    push_long(m, r, r->a[6]);                                      /* 0x027FB2 link.w a6, #$ffe0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x20u;
    wr16(m, r->a[6] - 0x1Cu, 0xFFC0u);                             /* 0x027FB6 move.w #$ffc0, -$1c(a6) */
    wr32(m, r->a[6] - 0x18u, 0x00028034u);                         /* 0x027FBC move.l #$28034, -$18(a6) */

L_027FC4:
    push_word(m, r, 0x0001u);                                      /* 0x027FC4 move.w #$1, -(a7) */
    push_long(m, r, 0x00027FCCu);                                  /* 0x027FC8 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027FCC:
    r->a[7] += 2u;                                                 /* 0x027FCC addq.l #$2, a7 */
    push_long(m, r, 0x00027FD2u);                                  /* 0x027FCE jsr $27fde(pc) */
    if (Kk_027FDE(m, r) < 0) {
        return -1;
    }
    if (rd8(m, r->a[5] + 0x40EDu) != 1u) {                         /* 0x027FD2..0x027FD8 cmpi.b #$1, $40ed(a5) ; bne.b $27fc4 */
        goto L_027FC4;
    }
    push_long(m, r, 0x00027FDEu);                    /* 0x027FDA jsr $cfe.w (task ends) */
    r->pc = 0x00000CFEu;
    return 0;
}
