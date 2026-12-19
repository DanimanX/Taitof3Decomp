/* ROM 0x00C4B6: write D0 (low word) to hardware register $4A0000, then no-op DBRA loop */
#include "kk_auto.h"

int Kk_00C4B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t sp = r->a[7];

    /* 0x00C4B6  move.l d0,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], d0);

    /* 0x00C4B8  move.w d0,$4A0000.l */
    wr16(m, 0x004A0000u, (uint16_t)d0);

    /* 0x00C4BE  moveq #$1,d0 */
    r->d[0] = 1u;

    /* 0x00C4C0  dbra d0,$c4c0 — D0=1→0, branch taken to self; D0=0→-1, fall through */
    r->d[0] = (uint32_t)(r->d[0] - 1u);
    if ((int32_t)r->d[0] != -1) {
        r->d[0] = (uint32_t)(r->d[0] - 1u);
    }

    /* 0x00C4C4  move.l (a7)+,d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] = sp;

    /* 0x00C4C6  rts */
    r->a[7] = sp + 4u;
    return 0;
}
