/* ROM 0x04C9A2: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x12C2B6): index 2D pointer table from A0 by D1.w/D0.w (or 3/-1 if A5+0x2F6A != 0), call Pb_04C8BC, then call 0x12C2B6. */
#include "pb_auto.h"

int Pb_04C9A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    int rc;

    r->a[7] = save_sp;                              /* 0x04C9A2 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    if (rd8(m, a5 + 0x2F6Au) != 0u) {               /* 0x04C9A6..0x04C9AA tst.b $2f6a(a5) ; beq.b $4c9b0 */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x04C9AC moveq #$ff, d0 */
        r->d[1] = 3u;                               /* 0x04C9AE moveq #$3, d1 */
    }

    a0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[1] * 4)); /* 0x04C9B0 movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x04C9B4 movea.l (a0, d0.w * 4), a0 */
    r->a[0] = a0;

    push_long(m, r, 0x0004C9BCu);                   /* 0x04C9B8 bsr.w $4c8bc */
    rc = Pb_04C8BC(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x0004C9C2u);                   /* 0x04C9BC jsr $12c2b6.l */
    r->pc = 0x0012C2B6u;                            /* 0x12C2B6 holds ROM data table (0004 0001 016e 00c0...) */
    return 0;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04C9C2 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x04C9C6 rts */
    return 0;
}
