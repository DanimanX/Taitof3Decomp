/* ROM 0x058792: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls Pb_05882C which jumps to ROM data at 0x12BD1E): look up sprite index from A5+0x306E via Pb_058818, then invoke Pb_05882C with A5+0x3068/0x306A and A5+0x305A. */
#include "pb_auto.h"

int Pb_058792(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    int rc;

    r->a[7] = save_sp;                              /* 0x058792 movem.l d0-d3/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);

    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x058796 move.w d0, d3 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x3068u)); /* 0x058798 move.w $3068(a5), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x306Au)); /* 0x05879C move.w $306a(a5), d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x306Eu)); /* 0x0587A0 move.w $306e(a5), d0 */
    push_long(m, r, 0x000587A8u);                   /* 0x0587A4 bsr.w $58818 */
    if ((rc = Pb_058818(m, r)) < 0) {
        return rc;
    }

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x0587A8 move.w d0, d4 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x306Eu)); /* 0x0587AA move.w $306e(a5), d0 */
    r->a[0] = a5 + 0x305Au;                         /* 0x0587AE lea.l $305a(a5), a0 */
    push_long(m, r, 0x000587B6u);                   /* 0x0587B2 bsr.w $5882c */
    if ((rc = Pb_05882C(m, r)) < 0) {
        return rc;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0587B6 movem.l (a7)+, d0-d3/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x0587BA rts */
    return 0;
}
