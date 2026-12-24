/* ROM 0x068882: set D4.w=8, D1.w=0xFFFF, D0=0x00070074 and call 0x05FB8A (sprite animation slot 7). */
#include "kk_auto.h"

int Kk_068882(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = set_word(r->d[4], 0x0008u);                          /* 0x068882 move.w #$8,d4 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x068886 move.w #$ffff,d1 */
    r->d[0] = 0x00070074u;                                         /* 0x06888A move.l #$70074,d0 */
    push_long(m, r, 0x00068896u);                                  /* 0x068890 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x068896 rts */
    return 0;
}
