/* ROM 0x021A38: projectile task entry; initialize projectile state from (A7)+, pick animation table via 0x04F858, and step via 0x0220B6 (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_021A38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a3, d1;
    uint16_t d0w;

    switch (r->pc) {
    case 0x00021A38u:
        goto L_021A38;
    default:
        return -1;
    }

L_021A38:
    /* 0x021A38  movea.l (a7)+, a2 */
    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    /* 0x021A3A  movea.l $2c(a2), a3 */
    a3 = rd32(m, a2 + 0x2Cu);
    r->a[3] = a3;
    /* 0x021A3E  move.w $56(a2), d0 */
    d0w = rd16(m, a2 + 0x56u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x021A42  move.l $fb80(pc, d0.w * 4), $34(a2)  (base = 0x0215C4) */
    wr32(m, a2 + 0x34u, rd32(m, 0x000215C4u + (uint32_t)(int32_t)(int16_t)d0w * 4u));
    /* 0x021A4A  clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x021A4E  move.w #$3af, $16(a2) */
    wr16(m, a2 + 0x16u, 0x03AFu);
    /* 0x021A54  clr.w $e(a2) */
    wr16(m, a2 + 0x0Eu, 0u);
    /* 0x021A58  addq.w #$4, $12(a2) */
    wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 4u));
    /* 0x021A5C  move.l #$300000, d1 */
    d1 = 0x00300000u;
    r->d[1] = d1;
    /* 0x021A62  move.w #$44, $8(a2) */
    wr16(m, a2 + 0x08u, 0x0044u);
    /* 0x021A68  clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x021A6C  clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x021A70  clr.w $58(a2) */
    wr16(m, a2 + 0x58u, 0u);
    /* 0x021A74  move.w #$10, $1c(a2) */
    wr16(m, a2 + 0x1Cu, 0x0010u);
    /* 0x021A7A  clr.w $54(a2) */
    wr16(m, a2 + 0x54u, 0u);
    /* 0x021A7E  clr.w $6a(a2) */
    wr16(m, a2 + 0x6Au, 0u);
    /* 0x021A82  moveq #$ff, d7 */
    r->d[7] = 0xFFFFFFFFu;
    /* 0x021A84  btst.b #$0, $c(a2) ; 0x021A8A  beq.b $21a92 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {
        /* 0x021A8C  neg.l $34(a2) */
        wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));
        /* 0x021A90  neg.l d1 */
        d1 = 0u - d1;
        r->d[1] = d1;
    }
    /* 0x021A92  move.w $4(a2), d0 */
    d0w = rd16(m, a2 + 0x04u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x021A96  add.l d1, $4(a2) */
    wr32(m, a2 + 0x04u, rd32(m, a2 + 0x04u) + d1);
    /* 0x021A9A  jsr $4f858.l */
    push_long(m, r, 0x00021AA0u);
    if (Kk_04F858(m, r) != 0)
        return -1;

    /* 0x021AA0  beq.b $21ac0 ; 0x021AA2  cmpi.w #$1, d0 ; 0x021AA6  bne.b $21ac0 */
    if ((r->d[0] & 0xFFFFu) == 1u) {
        /* 0x021AA8..0x021ABE (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x021AC0  lea.l $22564(pc), a4 */
    r->a[4] = 0x00022564u;
    /* 0x021AC4  cmpi.w #$3, $56(a2) ; 0x021ACA  blt.b $21ad0 */
    if ((int16_t)rd16(m, a2 + 0x56u) >= 3) {
        /* 0x021ACC  lea.l $226bc(pc), a4 */
        r->a[4] = 0x000226BCu;
    }

    /* 0x021AD0  tst.w $54(a2) ; 0x021AD4  bne.b $21adc */
    if (rd16(m, a2 + 0x54u) != 0u) {
        /* 0x021ADC (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x021AD6  jsr $220b6(pc) */
    push_long(m, r, 0x00021ADAu);
    r->pc = 0x000220B6u;
    return Kk_0220B6(m, r);
}
