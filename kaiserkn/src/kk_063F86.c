/* ROM 0x063F86: step animation slot 1. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_063F86(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0001004Fu;                                       /* 0x063F86 move.l #$1004f, d0 */
    r->d[4] = 1u;                                                /* 0x063F8C moveq #$1, d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x02u;                   /* 0x063F8E move.b #$2, d1 */
    push_long(m, r, 0x00063F98u);                                /* 0x063F92 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;           /* 0x063F98 rts  */
}
