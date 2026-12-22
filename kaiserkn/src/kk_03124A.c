/* ROM 0x03124A: return D0.b = 0 if fighter state A2+0x138 is 4, 8, 10, or 15, else 0xFF. */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03124A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                         /* 0x03124A move.b #$ff, d0 */
    if (rd16(m, r->a[2] + 0x138u) == 4u) goto L_031270;                /* 0x03124E cmpi.w #$4, $138(a2); 0x031254 beq.b $31270 */
    if (rd16(m, r->a[2] + 0x138u) == 8u) goto L_031270;                /* 0x031256 cmpi.w #$8, $138(a2); 0x03125C beq.b $31270 */
    if (rd16(m, r->a[2] + 0x138u) == 0xAu) goto L_031270;              /* 0x03125E cmpi.w #$a, $138(a2); 0x031264 beq.b $31270 */
    if (rd16(m, r->a[2] + 0x138u) == 0xFu) goto L_031270;              /* 0x031266 cmpi.w #$f, $138(a2); 0x03126C beq.b $31270 */
L_03126E:
    return rts(m, r);                                                  /* 0x03126E rts */
L_031270:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0u;                            /* 0x031270 move.b #$0, d0 */
    goto L_03126E;                                                     /* 0x031274 bra.b $3126e */
}
