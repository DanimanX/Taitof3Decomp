/* ROM 0x00A9F2: 1P continue-countdown task body; sets 1P pointers (A2=139E(A5), A3=138A(A5), A4=138E(A5), D2=0x140), clears 13C9(A5), runs countdown and draws 0x003E3C/0x00AB0C graphics, yielding each frame via jsr $A86. */
#include "kk_auto.h"

int Kk_00A9F2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0000A9F2u:
        goto L_00A9F2;
    case 0x0000AAC8u:
        return Kk_00AA68(m, r); /* the countdown of both players */
    default:
        return -1;
    }

L_00A9F2:
    /* 0x00A9F2  move.w #$140, d2 */
    r->d[2] = set_word(r->d[2], 0x0140u);
    /* 0x00A9F6  lea.l $139e(a5), a2 */
    r->a[2] = r->a[5] + 0x139Eu;
    /* 0x00A9FA  lea.l $138a(a5), a3 */
    r->a[3] = r->a[5] + 0x138Au;
    /* 0x00A9FE  lea.l $138e(a5), a4 */
    r->a[4] = r->a[5] + 0x138Eu;
    /* 0x00AA02  sf.b $13c9(a5) */
    wr8(m, r->a[5] + 0x13C9u, 0u);
    /* 0x00AA06  bra.b $aa1c */

    /* 0x00AA1C  move.w #$e0, d3 */
    r->d[3] = set_word(r->d[3], 0x00E0u);
    /* 0x00AA20  tst.b (a2) ; 0x00AA22  beq.w $ac06 */
    if (rd8(m, r->a[2]) == 0u) {
        r->pc = 0x00AC06u;
        return Kk_00AA68(m, r);
    }
    /* 0x00AA26  tst.b -$7ef4(a5) ; 0x00AA2A  beq.w $ab86 */
    if (rd8(m, r->a[5] - 0x7EF4u) == 0u) {
        r->pc = 0x00AB86u;
        return Kk_00AA68(m, r);
    }
    /* 0x00AA2E  st.b $13cf(a5) */
    wr8(m, r->a[5] + 0x13CFu, 0xFFu);
    /* 0x00AA32  moveq #$9, d6 */
    r->d[6] = 9u;
    /* 0x00AA34  move.w #$3c, d7 */
    r->d[7] = set_word(r->d[7], 0x003Cu);

    r->pc = 0x00AA38u;
    return Kk_00AA68(m, r);
}
