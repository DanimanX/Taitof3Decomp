/* ROM 0x063952: advance and draw UI sprite animation slot 11 (D0=0x800B002A) via 0x05FB8A. */
#include "kk_auto.h"

int Kk_063952(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x800B002Au;                                         /* 0x063952 move.l #$800b002a,d0 */
    push_long(m, r, 0x0006395Eu);                                  /* 0x063958 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x06395E rts */
    return 0;
}
