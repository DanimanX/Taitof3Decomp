/* ROM 0x0542A2: D0.b = 0 when the highest bit (3..0) set in D1 is also set in D0, else 1; 0 when D1 has none of them. */
#include "kk_auto.h"

int Kk_0542A2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0542B0u: goto L_0542B0;
    default: goto L_0542A2;
    }
L_0542A2:
    r->d[2] = set_word(r->d[2], 0x0003u);                              /* 0x0542A2 move.w #$3, d2 */
L_0542A6:
    if (((r->d[1] >> (r->d[2] & 31u)) & 1u) == 0u) goto L_0542B0;      /* 0x0542A6 btst.l d2, d1 ; 0x0542A8 beq.b $542b0 */
    if (((r->d[0] >> (r->d[2] & 31u)) & 1u) != 0u) goto L_0542B4;      /* 0x0542AA btst.l d2, d0 ; 0x0542AC bne.b $542b4 */
    goto L_0542BA;                                                     /* 0x0542AE bra.b $542ba */
L_0542B0:
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));             /* 0x0542B0 dbra d2, $542a6 */
    if ((uint16_t)r->d[2] != 0xFFFFu) goto L_0542A6;
L_0542B4:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00u;                         /* 0x0542B4 move.b #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0542B8 rts */
    r->a[7] += 4u;
    return 0;
L_0542BA:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x01u;                         /* 0x0542BA move.b #$1, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0542BE rts */
    r->a[7] += 4u;
    return 0;
}
