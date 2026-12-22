/* ROM 0x06E824: clear a byte field at A0+0xF2 if a global flag at 0x1FFFFE equals 1 */
#include "kk_auto.h"

int Kk_06E824(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];

    /* 0x06E824  cmpi.w #$1, $1FFFFE.l */
    /* 0x06E82C  beq.b $6E836 (not taken here: the region word is 3 in this set) */
    if (rd16(m, 0x001FFFFEu) == 1u) {
        /* 0x06E836  rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x06E82E  move.l $F2(A0), D0 */
    r->d[0] = rd32(m, a0 + 0x00F2u);

    /* 0x06E832  move.b #$0, D0 — clears low byte only */
    r->d[0] = (r->d[0] & 0xFFFFFF00u);

    /* 0x06E836  rts */
    r->a[7] = sp + 4u;
    return 0;
}
