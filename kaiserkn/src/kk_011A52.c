/* ROM 0x011A52: update A2[0x1C] from A1[8] or A1[0xA] based on signed horizontal offset (A5[0x615E]+0xA0 - A2[4]) and facing bit 0 of A2[0xC]. */
#include "kk_auto.h"

int Kk_011A52(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x011A52 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x011A56 addi.w #$a0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x011A5A sub.w $4(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_011A74;              /* 0x011A5E..0x011A62 cmpi.w #$40, d0 ; bgt.b $11a74 */
    if ((int16_t)(uint16_t)r->d[0] >= -0x40) goto L_011A8A;            /* 0x011A64..0x011A68 cmpi.w #$ffc0, d0 ; bge.b $11a8a */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_011A7C;             /* 0x011A6A..0x011A70 btst.b #$0, $c(a2) ; bne.b $11a7c */
    goto L_011A84;                                                     /* 0x011A72 bra.b $11a84 */
L_011A74:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_011A84;             /* 0x011A74..0x011A7A btst.b #$0, $c(a2) ; bne.b $11a84 */
L_011A7C:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x011A7C move.w $8(a1), $1c(a2) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x011A82 rts */
    r->a[7] += 4u;
    return 0;
L_011A84:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x011A84 move.w $a(a1), $1c(a2) */
L_011A8A:
    r->pc = rd32(m, r->a[7]);                                          /* 0x011A8A rts */
    r->a[7] += 4u;
    return 0;
}
