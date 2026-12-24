/* ROM 0x063F5E: step sprite animation slot 1 via 0x05FB8A (D0=0x8001004F, D1.b=0, D4=1). */
#include "kk_auto.h"

int Kk_063F5E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8001004Fu;                                         /* 0x063F5E move.l #$8001004f,d0 */
    r->d[4] = 1u;                                                  /* 0x063F64 moveq #$1,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u);                             /* 0x063F66 move.b #$0,d1 */

    push_long(m, r, 0x00063F70u);                                  /* 0x063F6A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063F70 rts */
    return 0;
}
