/* ROM 0x090E2E: load two RLE tilemap blocks via Pb_0053A0 into GFX RAM at 0x613000 and 0x613500. */
#include "pb_auto.h"

int Pb_090E2E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00613000u);                   /* 0x090E2E pea.l $613000.l */
    push_long(m, r, 0x000255D0u);                   /* 0x090E34 move.l #$255d0, -(a7) */
    push_long(m, r, 0x00090E40u);                   /* 0x090E3A jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x090E40 lea.l $10(a7), a7 */

    push_word(m, r, 0u);                            /* 0x090E44 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E46 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x090E48 clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x090E4A move.w #$24, -(a7) */
    push_long(m, r, 0x00613500u);                   /* 0x090E4E pea.l $613500.l */
    push_long(m, r, 0x00025644u);                   /* 0x090E54 move.l #$25644, -(a7) */
    push_long(m, r, 0x00090E60u);                   /* 0x090E5A jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x090E60 lea.l $10(a7), a7 */

    r->a[7] += 4u;                                  /* 0x090E64 rts */
    return 0;
}
