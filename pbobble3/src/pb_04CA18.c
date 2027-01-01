/* ROM 0x04CA18: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table at 0x12C2DE): resolve two-level pointer table at A0[D1][D0] (or [-1][3] if A5+0x2F6A != 0), init palette cycle via Pb_04C8BC, and call 0x12C2DE with D2.w in D0. */
#include "pb_auto.h"

int Pb_04CA18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    int rc;

    r->a[7] = save_sp;                              /* 0x04CA18 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, a0);

    if (rd8(m, a5 + 0x2F6Au) != 0u) {               /* 0x04CA1C..0x04CA20 tst.b $2f6a(a5) ; beq.b $4ca26 */
        d0 = 0xFFFFFFFFu;                           /* 0x04CA22 moveq #$ff, d0 */
        d1 = 3u;                                    /* 0x04CA24 moveq #$3, d1 */
    }

    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d1 * 4)); /* 0x04CA26 movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x04CA2A movea.l (a0, d0.w * 4), a0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;

    push_long(m, r, 0x0004CA32u);                   /* 0x04CA2E bsr.w $4c8bc */
    if ((rc = Pb_04C8BC(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x04CA32 move.w d2, d0 */
    push_long(m, r, 0x0004CA3Au);                   /* 0x04CA34 jsr $12c2de.l (ROM data, not code) */
    r->pc = 0x0012C2DEu;
    return 0;

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04CA3A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x04CA3E rts */
    return 0;
}
