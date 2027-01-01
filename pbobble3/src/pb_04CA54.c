/* ROM 0x04CA54: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x12C30A holds ROM data table 01f9 0430..., not code): select palette-cycle descriptor from 2D table (A0, D1.w*4, D0.w*4), init via Pb_04C8BC, and call 0x12C30A. */
#include "pb_auto.h"

int Pb_04CA54(const f3mem_t *m, f3regs_t *r)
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
    }

    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4)); /* 0x04CA62 movea.l (a0, d1.w * 4), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x04CA66 movea.l (a0, d0.w * 4), a0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0004CA6Eu);                   /* 0x04CA6A bsr.w $4c8bc */
    if ((rc = Pb_04C8BC(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x04CA6E move.w d2, d0 */
    push_long(m, r, 0x0004CA76u);                   /* 0x04CA70 jsr $12c30a.l (ROM data table 01f9 0430..., not code) */
    r->pc = 0x0012C30Au;
    return 0;

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04CA76 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x04CA7A rts */
    return 0;
}
