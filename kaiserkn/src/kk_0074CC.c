/* ROM 0x0074CC: second half of 0x0074BE: D0 = -1 when the opponent A3 can be hit now, else 0. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_0074CC(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = set_byte(r->d[4], (uint8_t)(r->d[4] | 0u));            /* 0x0074CC ori.b #$0, d4 */
    if ((uint8_t)r->d[4] == 0u) goto L_0074D8;                       /* 0x0074D0 beq.b $74d8 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_0074EA;               /* 0x0074D2 tst.w $1a(a3) ; 0x0074D6 bne.b $74ea */
L_0074D8:
    if ((rd8(m, r->a[3]) & 4u) != 0u) goto L_0074EA;                 /* 0x0074D8 btst.b #$2, $0(a3) ; 0x0074DE bne.b $74ea */
    if (rd16(m, r->a[3] + 0xA6u) != 0u) goto L_0074EA;               /* 0x0074E0 tst.w $a6(a3) ; 0x0074E4 bne.b $74ea */
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x0074E6 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0074E8 rts */
    r->a[7] += 4u;
    return 0;
L_0074EA:
    r->d[0] = 0u;                                                    /* 0x0074EA moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0074EC rts */
    r->a[7] += 4u;
    return 0;
}
