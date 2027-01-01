/* ROM 0x04DEC8: queue 2 palette fade-in-from-white slots (unrelocated kernel entry 0x003064) and set palette/script state. */
#include "pb_auto.h"

static int call_003064(const f3mem_t *m, f3regs_t *r, uint16_t w0, uint16_t w1,
                       uint16_t w2, uint32_t ptr, uint32_t ret_pc)
{
    push_word(m, r, w0);
    push_word(m, r, w1);
    push_word(m, r, w2);
    push_long(m, r, ptr);
    push_long(m, r, ret_pc);
    r->pc = 0x00003064u;
    return 0;
}

int Pb_04DEC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004DEE0u: goto L_04DEE0;
    case 0x0004DEFCu: goto L_04DEFC;
    case 0x0004DF04u: goto L_04DF04;
    default: break;
    }

    return call_003064(m, r, 0x0010u, 0x0005u, 0x0020u, 0x0012ABF0u, 0x0004DEE0u); /* 0x04DEC8..0x04DEDA */

L_04DEE0:
    r->a[7] += 0x0Au;                               /* 0x04DEE0 lea.l $a(a7), a7 */
    return call_003064(m, r, 0x0010u, 0x0005u, 0x0021u, 0x0012AC30u, 0x0004DEFCu); /* 0x04DEE4..0x04DEF6 */

L_04DEFC:
    r->a[7] += 0x0Au;                               /* 0x04DEFC lea.l $a(a7), a7 */
    r->d[7] = set_word(r->d[7], 0x0003u);           /* 0x04DF00 move.w #$3, d7 */

L_04DF04:
    wr16(m, a5 + 0x2F5Cu, 0x014Du);                 /* 0x04DF04 move.w #$14d, $2f5c(a5) */
    if ((r->d[7] & 2u) != 0u) {                     /* 0x04DF0A..0x04DF0E btst.b #$1, d7 ; beq.b $4df16 */
        wr16(m, a5 + 0x2F5Cu, 0x01A2u);             /* 0x04DF10 move.w #$1a2, $2f5c(a5) */
    }
    wr32(m, a5 - 0x044Eu, 0x0012F8B0u);             /* 0x04DF16 move.l #$12f8b0, -$44e(a5) */
    r->pc = rd32(m, r->a[7]);                       /* 0x04DF1E rts */
    r->a[7] += 4u;
    return 0;
}
