/* ROM 0x00B1FC: push (0xB1DC, 0x5E) and call Kk_000C3E, then clean up stack */
#include "kk_auto.h"

int Kk_00B1FC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x00B1FC  move.l #$b1dc, -(a7) */
    push_long(m, r, 0x0000B1DCu);

    /* 0x00B202  move.w #$5e, -(a7) */
    push_word(m, r, 0x005Eu);

    /* 0x00B206  jsr $c3e.w — callee pops the return address we pushed */
    push_long(m, r, 0x00B20Au);
    Kk_000C3E(m, r);

    /* 0x00B20A  addq.l #$6, a7 — discard the two stack arguments */
    r->a[7] += 6u;

    /* 0x00B20C  rts */
    r->a[7] += 4u;
    return 0;
}
