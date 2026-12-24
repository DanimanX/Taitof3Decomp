/* ROM 0x063960: advance and draw UI sprite animation slot 12 (D0=0x800C002B) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063960(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800C002Bu;                                         /* 0x063960 move.l #$800c002b,d0 */
    push_long(m, r, 0x0006396Cu);                                  /* 0x063966 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x06396C rts */
    return 0;
}
