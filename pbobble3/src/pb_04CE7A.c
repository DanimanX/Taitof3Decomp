/* ROM 0x04CE7A: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x12D770 holds ROM data, not code): accumulate A5+0x2F1E into A5+0x2F1A and push frame/position args to call 0x12D770. */
#include "pb_auto.h"

int Pb_04CE7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t d0;

    r->a[7] = save_sp;                              /* 0x04CE7A movem.l d0, -(a7) */
    wr32(m, save_sp, r->d[0]);

    d0 = rd32(m, a5 + 0x2F1Eu);                     /* 0x04CE7E move.l $2f1e(a5), d0 */
    r->d[0] = d0;
    wr32(m, a5 + 0x2F1Au, rd32(m, a5 + 0x2F1Au) + d0); /* 0x04CE82 add.l d0, $2f1a(a5) */

    push_long(m, r, 0x00000000u);                   /* 0x04CE86 move.l #$0, -(a7) */
    push_long(m, r, rd32(m, a5 + 0x2F1Eu));         /* 0x04CE8C move.l $2f1e(a5), -(a7) */
    push_long(m, r, rd32(m, a5 + 0x2F1Au));         /* 0x04CE90 move.l $2f1a(a5), -(a7) */
    push_word(m, r, rd16(m, a5 + 0x2F14u));         /* 0x04CE94 move.w $2f14(a5), -(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x04CE98 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04CE9C move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a5 + 0x2F22u));         /* 0x04CEA0 move.w $2f22(a5), -(a7) */
    push_long(m, r, 0x0004CEAAu);                   /* 0x04CEA4 jsr $12d770.l (ROM data, not code) */
    r->pc = 0x0012D770u;
    return 0;

    r->a[7] += 0x14u;                               /* 0x04CEAA lea.l $14(a7), a7 */
    r->d[0] = rd32(m, save_sp);                     /* 0x04CEAE movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                              /* 0x04CEB2 rts */
    return 0;
}
