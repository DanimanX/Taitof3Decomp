/* ROM 0x03B49A: AI reaction handler of character 13 (action table 0x03A9BE): two waits, then by the opponent's state A3+0x1A and
 * the flags D6: 0x03B4BC, 0x03B52A (bit 26), 0x03B55E (bit 31) or the attack 0x03A668.
 * Every call ends the run: return address pushed, r->pc = callee; the handler goes on at that return address. */
#include "kk_auto.h"

int Kk_03B49A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03B49Eu: goto L_03B49E;
    case 0x03B4A2u: goto L_03B4A2;
    default: break;
    }
    push_long(m, r, 0x03B49Eu);                                        /* 0x03B49A jsr $3a684(pc) */
    r->pc = 0x03A684u;
    return 0;
L_03B49E:
    push_long(m, r, 0x03B4A2u);                                        /* 0x03B49E jsr $3a694(pc) */
    r->pc = 0x03A694u;
    return 0;
L_03B4A2:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) {                              /* 0x03B4A2 tst.w $1a(a3) */
        r->pc = 0x03B4BCu;                                             /* 0x03B4A6 bne.b $3b4bc */
        return 0;
    }
    if ((r->d[6] & 0x04000000u) != 0u) {                               /* 0x03B4A8 btst.l #$1a, d6 */
        r->pc = 0x03B52Au;                                             /* 0x03B4AC bne.w $3b52a */
        return 0;
    }
    if ((r->d[6] & 0x80000000u) != 0u) {                               /* 0x03B4B0 btst.l #$1f, d6 */
        r->pc = 0x03B55Eu;                                             /* 0x03B4B4 bne.w $3b55e */
        return 0;
    }
    r->pc = 0x03A668u;                                                 /* 0x03B4B8 bra.w $3a668 */
    return 0;
}
