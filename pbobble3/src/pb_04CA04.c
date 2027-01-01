/* ROM 0x04CA04: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; helper 0x04CA18 calls ROM data table 0x12C2DE): call 0x04CA18 with table 0x0118CE in A0, preserving A0. */
#include "pb_auto.h"

/* Helper for 0x04CA18..0x04CA3E: index 2D pointer table at A0[D1.w][D0.w] (or 3/-1 if A5+0x2F6A != 0), call Pb_04C8BC, copy D2.w to D0.w, then call 0x12C2DE. */
static int sub_04CA18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    int rc;

    r->a[7] = save_sp;                              /* 0x04CA18 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    if (rd8(m, a5 + 0x2F6Au) != 0u) {               /* 0x04CA1C..0x04CA20 tst.b $2f6a(a5) ; beq.b $4ca26 */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x04CA22 moveq #$ff, d0 */
        r->d[1] = 3u;                               /* 0x04CA24 moveq #$3, d1 */
    }

    a0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[1] * 4)); /* 0x04CA26 movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x04CA2A movea.l (a0, d0.w * 4), a0 */
    r->a[0] = a0;

    push_long(m, r, 0x0004CA32u);                   /* 0x04CA2E bsr.w $4c8bc */
    rc = Pb_04C8BC(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x04CA32 move.w d2, d0 */

    push_long(m, r, 0x0004CA3Au);                   /* 0x04CA34 jsr $12c2de.l */
    r->pc = 0x0012C2DEu;                            /* 0x12C2DE holds ROM data table (0001 0002 0196 0250...) */
    return 0;

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04CA3A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x04CA3E rts */
    return 0;
}

int Pb_04CA04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int rc;

    r->a[7] = save_sp;                              /* 0x04CA04 movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    r->a[0] = 0x000118CEu;                          /* 0x04CA08 lea.l $118ce.l, a0 */
    push_long(m, r, 0x0004CA12u);                   /* 0x04CA0E bsr.w $4ca18 */
    rc = sub_04CA18(m, r);
    if (rc < 0 || r->pc == 0x0012C2DEu) {
        return rc;
    }

    r->a[0] = rd32(m, r->a[7]);                     /* 0x04CA12 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x04CA16 rts */
    return 0;
}
