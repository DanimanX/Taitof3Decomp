/* ROM 0x00AA08: task body; countdown timer and draw 0x003E3C/0x00AB0C graphics, yielding each frame via jsr $A86. */
#include "kk_auto.h"

int Kk_00AA08(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0000AA08u:
        goto L_00AA08;
    case 0x0000AAC8u:
        return Kk_00AA68(m, r); /* the countdown of both players */
    default:
        return -1;
    }

L_00AA08:
    /* 0x00AA08  move.w #$60, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0060u;
    /* 0x00AA0C  lea.l $13a0(a5), a2 */
    r->a[2] = r->a[5] + 0x13A0u;
    /* 0x00AA10  lea.l $138c(a5), a3 */
    r->a[3] = r->a[5] + 0x138Cu;
    /* 0x00AA14  lea.l $1390(a5), a4 */
    r->a[4] = r->a[5] + 0x1390u;
    /* 0x00AA18  sf.b $13ca(a5) */
    wr8(m, r->a[5] + 0x13CAu, 0u);
    /* 0x00AA1C  move.w #$e0, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00E0u;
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
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x003Cu;

    r->pc = 0x00AA38u;
    return Kk_00AA68(m, r);
}
