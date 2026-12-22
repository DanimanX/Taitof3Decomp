/* ROM 0x02BEC2: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02BEC2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002BED2u: goto L_02BED2;
    case 0x0002BEF2u: goto L_02BEF2;
    default: goto L_02BEC2;
    }

L_02BEC2:
    push_long(m, r, 0x0002BEC8u);                                        /* 0x02BEC2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002C01Au);           /* 0x02BEC8 beq.w $2c01a */
L_02BECC:
    push_long(m, r, 0x0002BED2u);                                        /* 0x02BECC jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02BED2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002AE64u);             /* 0x02BED2 tst.l d6; 0x02BED4 bpl.w $2ae64 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x16) return leave(r, 0x0002AE64u); /* 0x02BED8 cmpi.w #$16, $62(a3); 0x02BEDE bgt.w $2ae64 */
    if ((uint16_t)r->d[2] > 0x9Au) goto L_02BECC;                      /* 0x02BEE2 cmpi.w #$9a, d2; 0x02BEE6 bhi.b $2becc */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x02BEE8 move.w #$3d, d0 */
    push_long(m, r, 0x0002BEF2u);                                        /* 0x02BEEC jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02BEF2:
    return leave(r, 0x0002AE64u);                                        /* 0x02BEF2 bra.w $2ae64 */
}
