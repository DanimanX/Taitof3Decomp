/* ROM 0x00AF04: branch to 0x00AF3A, push frame wait count 1, and yield to 0x000A86. */
#include "kk_auto.h"

int Kk_00AF04(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0000AF04u:
        goto L_00AF04;
    default:
        return -1;
    }

L_00AF04:
    push_word(m, r, 0x0001u);                      /* 0x00AF04 bra.b $af3a ; 0x00AF3A move.w #$1, -(a7) */
    push_long(m, r, 0x0000AF42u);                  /* 0x00AF3E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
