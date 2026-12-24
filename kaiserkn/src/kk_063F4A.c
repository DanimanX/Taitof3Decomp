/* ROM 0x063F4A: step sprite animation slot 0 via 0x05FB8A (D0=0x8000004E, D1.b=0xFF, D4=0). */
#include "kk_auto.h"

int Kk_063F4A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8000004Eu;                                         /* 0x063F4A move.l #$8000004e,d0 */
    r->d[4] = 0u;                                                  /* 0x063F50 moveq #$0,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x063F52 move.b #$ff,d1 */

    push_long(m, r, 0x00063F5Cu);                                  /* 0x063F56 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063F5C rts */
    return 0;
}
