/* ROM 0x04CAAA: UNVERIFIED (dead code in unver_ok.tsv; 0x01197A holds non-pointer data 03020000... and 0x12E4AE holds ROM data): set D3.w=12, D4=0, A0=0x01197A and call Pb_04CAC4. */
#include "pb_auto.h"

int Pb_04CAAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int rc;

    r->a[7] = save_sp;                              /* 0x04CAAA movem.l d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[4]);
    wr32(m, save_sp + 4u, r->a[0]);

    r->d[3] = set_word(r->d[3], 0x000Cu);           /* 0x04CAAE move.w #$c, d3 */
    r->d[4] = 0u;                                   /* 0x04CAB2 moveq #$0, d4 */
    r->a[0] = 0x0001197Au;                          /* 0x04CAB4 lea.l $1197a.l, a0 */

    push_long(m, r, 0x0004CABEu);                   /* 0x04CABA bsr.w $4cac4 */
    if ((rc = Pb_04CAC4(m, r)) < 0) return rc;

    r->d[4] = rd32(m, save_sp + 0u);                /* 0x04CABE movem.l (a7)+, d4/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x04CAC2 rts */
    return 0;
}
