/* ROM 0x00032E: load initial palette tables from ROM 0x0A2000 (0x7C0 entries) and 0x0A2F80 (0x820 entries) to palette RAM via Kk_002E84. */
#include "kk_auto.h"

int Kk_00032E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;                                   /* 0x00032E movem.l d3/a3-a4,-(a7) */
    int rc;

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[3]);
    wr32(m, sp + 4u, r->a[3]);
    wr32(m, sp + 8u, r->a[4]);

    r->a[3] = 0x000A2000u;                                         /* 0x000332 lea.l $a2000.l,a3 */
    r->a[4] = 0x00440000u;                                         /* 0x000338 lea.l $440000.l,a4 */
    r->d[3] = set_word(r->d[3], 0x07BFu);                          /* 0x00033E move.w #$7bf,d3 */
    push_long(m, r, 0x00000346u);                                  /* 0x000342 jsr $2e84(pc) */
    rc = Kk_002E84(m, r);
    if (rc < 0) {
        return rc;
    }

    r->a[3] = 0x000A2F80u;                                         /* 0x000346 lea.l $a2f80.l,a3 */
    r->a[4] = 0x00444000u;                                         /* 0x00034C lea.l $444000.l,a4 */
    r->d[3] = set_word(r->d[3], 0x081Fu);                          /* 0x000352 move.w #$81f,d3 */
    push_long(m, r, 0x0000035Au);                                  /* 0x000356 jsr $2e84(pc) */
    rc = Kk_002E84(m, r);
    if (rc < 0) {
        return rc;
    }

    sp = r->a[7];                                                  /* 0x00035A movem.l (a7)+,d3/a3-a4 */
    r->d[3] = rd32(m, sp + 0u);
    r->a[3] = rd32(m, sp + 4u);
    r->a[4] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u + 4u;                                       /* 0x00035E rts */
    return 0;
}
