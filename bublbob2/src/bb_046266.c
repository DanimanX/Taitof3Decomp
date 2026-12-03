/* ROM 0x046266: clear the active flag byte of all 16 button-code watcher slots
 * at A5+0x2203 (stride 8). */
#include "bb_auto.h"

int Bb_046266(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d7 = r->d[7], sv_a4 = r->a[4];
    uint32_t a4 = r->a[5] + 0x2203u;
    int i;

    r->a[7] = sp - 8u;                         /* 0x046266 movem.l d7/a4,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d7);
    wr32(m, r->a[7] + 4u, sv_a4);

    for (i = 0; i < 16; i++) {                 /* 0x04626E..0x046278 */
        wr8(m, a4, 0u);                        /* 0x046272 clr.b (a4) */
        a4 += 8u;                              /* 0x046274 */
    }

    r->d[7] = sv_d7;                           /* 0x04627C movem.l (a7)+,d7/a4 */
    r->a[4] = sv_a4;
    r->a[7] = sp + 4u;                         /* 0x046280 rts */
    return 0;
}
