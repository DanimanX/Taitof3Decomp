/* ROM 0x04CA40: UNVERIFIED (dead code in unver_ok.tsv; 0x0118CE holds non-pointer data and 0x12C30A holds ROM data): load 0x0118CE into A0 and invoke 0x04CA54. */
#include "pb_auto.h"

/* partial 0x04CA54: index 2D table A0[D1][D0] (or 3/-1 if A5+0x2F6A != 0), call Pb_04C8BC, then call ROM data 0x12C30A. */
static int sub_04CA54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    int rc;

    r->a[7] = save_sp;                              /* 0x04CA54 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, a0);

    if (rd8(m, a5 + 0x2F6Au) != 0u) {               /* 0x04CA58..0x04CA5C tst.b $2f6a(a5) ; beq.b $4ca62 */
        d0 = 0xFFFFFFFFu;                           /* 0x04CA5E moveq #$ff, d0 */
        d1 = 3u;                                    /* 0x04CA60 moveq #$3, d1 */
        r->d[0] = d0;
        r->d[1] = d1;
    }

    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d1 * 4)); /* 0x04CA62 movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x04CA66 movea.l (a0, d0.w * 4), a0 */
    r->a[0] = a0;

    push_long(m, r, 0x0004CA6Eu);                   /* 0x04CA6A bsr.w $4c8bc */
    if ((rc = Pb_04C8BC(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x04CA6E move.w d2, d0 */
    push_long(m, r, 0x0004CA76u);                   /* 0x04CA70 jsr $12c30a.l */
    r->pc = 0x0012C30Au;                            /* 0x12C30A holds ROM data table (01f9 0430 0004 0006...) */
    return 0;

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04CA76 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x04CA7A rts */
    return 0;
}

int Pb_04CA40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int rc;

    r->a[7] = save_sp;                              /* 0x04CA40 movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    r->a[0] = 0x000118CEu;                          /* 0x04CA44 lea.l $118ce.l, a0 */
    push_long(m, r, 0x0004CA4Eu);                   /* 0x04CA4A bsr.w $4ca54 */
    if ((rc = sub_04CA54(m, r)) < 0) return rc;

    r->a[0] = rd32(m, save_sp);                     /* 0x04CA4E movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                              /* 0x04CA52 rts */
    return 0;
}
