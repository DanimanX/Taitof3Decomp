/* ROM 0x062882: step sprite animation slot 0 via 0x05FB8A (D0=0x12, D4=0, caller D1). */
#include "kk_auto.h"

int Kk_062882(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;                                    /* 0x062882 movem.l d0/d4,-(a7) */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[4]);

    r->d[0] = 0x00000012u;                                         /* 0x062886 moveq #$12,d0 */
    r->d[4] = 0u;                                                  /* 0x062888 moveq #$0,d4 */

    push_long(m, r, 0x00062890u);                                  /* 0x06288A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x062890 movem.l (a7)+,d0/d4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[4] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    r->a[7] += 4u;                                                 /* 0x062894 rts */
    return 0;
}
