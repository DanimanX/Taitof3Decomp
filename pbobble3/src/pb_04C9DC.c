/* ROM 0x04C9DC: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x12C336): index 2D pointer table from A0 by D1.w/D0.w (or 3/-1 if A5+0x2F6A != 0), call Pb_04C8BC, move D2.w to D0.w, and call 0x12C336. */
#include "pb_auto.h"

int Pb_04C9DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    int rc;

    r->a[7] = save_sp;                              /* 0x04C9DC movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    if (rd8(m, a5 + 0x2F6Au) != 0u) {               /* 0x04C9E0..0x04C9E4 tst.b $2f6a(a5) ; beq.b $4c9ea */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x04C9E6 moveq #$ff, d0 */
        r->d[1] = 3u;                               /* 0x04C9E8 moveq #$3, d1 */
    }

    a0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[1] * 4)); /* 0x04C9EA movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x04C9EE movea.l (a0, d0.w * 4), a0 */
    r->a[0] = a0;

    push_long(m, r, 0x0004C9F6u);                   /* 0x04C9F2 bsr.w $4c8bc */
    rc = Pb_04C8BC(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x04C9F6 move.w d2, d0 */

    push_long(m, r, 0x0004C9FEu);                   /* 0x04C9F8 jsr $12c336.l */
    r->pc = 0x0012C336u;                            /* 0x12C336 holds ROM data table (0007 0006 0226 04e0...) */
    return 0;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04C9FE movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x04CA02 rts */
    return 0;
}
