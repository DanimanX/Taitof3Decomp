/* ROM 0x04F66A: queue 4 consecutive palette fade-in-from-white slots (A0+0x40*i, palette D1.w+i) via unrelocated kernel entry 003064. */
#include "pb_auto.h"

/* Push (0x10, D2.w, D1.w, A0, ret_pc) and exit to unrelocated kernel entry 003064. */
static int call_003064(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    push_word(m, r, 0x0010u);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, ret_pc);
    r->pc = 0x00003064u;
    return 0;
}

int Pb_04F66A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0004F67Au: goto L_04F67A;
    case 0x0004F694u: goto L_04F694;
    case 0x0004F6AEu: goto L_04F6AE;
    case 0x0004F6C8u: goto L_04F6C8;
    default: break;
    }

    return call_003064(m, r, 0x0004F67Au);           /* 0x04F66A..0x04F674 */

L_04F67A:
    r->a[7] += 0x0Au;                               /* 0x04F67A lea.l $a(a7), a7 */
    r->a[0] += 0x40u;                               /* 0x04F67E adda.w #$40, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* 0x04F682 addq.w #$1, d1 */
    return call_003064(m, r, 0x0004F694u);           /* 0x04F684..0x04F68E */

L_04F694:
    r->a[7] += 0x0Au;                               /* 0x04F694 lea.l $a(a7), a7 */
    r->a[0] += 0x40u;                               /* 0x04F698 adda.w #$40, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* 0x04F69C addq.w #$1, d1 */
    return call_003064(m, r, 0x0004F6AEu);           /* 0x04F69E..0x04F6A8 */

L_04F6AE:
    r->a[7] += 0x0Au;                               /* 0x04F6AE lea.l $a(a7), a7 */
    r->a[0] += 0x40u;                               /* 0x04F6B2 adda.w #$40, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u)); /* 0x04F6B6 addq.w #$1, d1 */
    return call_003064(m, r, 0x0004F6C8u);           /* 0x04F6B8..0x04F6C2 */

L_04F6C8:
    r->a[7] += 0x0Au;                               /* 0x04F6C8 lea.l $a(a7), a7 */
    r->pc = rd32(m, r->a[7]);                       /* 0x04F6CC rts */
    r->a[7] += 4u;
    return 0;
}
