/* ROM 0x001AE6: print "MC68010 BUS FAULT" banner at 0x61C580 with attribute 5 via Pb_005688. */
#include "pb_auto.h"

int Pb_001AE6(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0005u);                       /* 0x001AE6 move.w #$5, -(a7) */
    push_long(m, r, 0x0061C580u);                   /* 0x001AEA pea.l $61c580.l */
    push_long(m, r, 0x00001DA8u);                   /* 0x001AF0 move.l #$1da8, -(a7) */
    push_long(m, r, 0x00001AFCu);                   /* 0x001AF6 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Au;                               /* 0x001AFC lea.l $a(a7), a7 */
    r->a[7] += 4u;                                  /* 0x001B00 rts */
    return 0;
}
