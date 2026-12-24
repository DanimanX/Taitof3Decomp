/* ROM 0x069482: step HUD sprite slot 3 (D0=0x30098, D1=-1), clear A5+0x6782, and step slot 2 (D0=0x20097, D1=0) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_069482(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 8u;                                    /* 0x069482 movem.l d0-d1,-(a7) */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);

    r->d[0] = 0x00030098u;                                         /* 0x069486 move.l #$30098,d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x06948C move.w #$ffff,d1 */
    push_long(m, r, 0x00069496u);                                  /* 0x069490 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    wr16(m, a5 + 0x6782u, 0u);                                     /* 0x069496 move.w #$0,$6782(a5) */
    r->d[1] = set_word(r->d[1], 0u);                               /* 0x06949C move.w #$0,d1 */
    r->d[0] = 0x00020097u;                                         /* 0x0694A0 move.l #$20097,d0 */
    push_long(m, r, 0x000694ACu);                                  /* 0x0694A6 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x0694AC movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u + 4u;                                        /* 0x0694B0 rts */
    return 0;
}
