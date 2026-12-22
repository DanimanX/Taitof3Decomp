/* ROM 0x02CA66: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02CA66(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002CA98u: goto L_02CA98;   /* other entry of this span */
    case 0x0002CA94u: goto L_02CA94;
    case 0x0002CAA8u: goto L_02CAA8;
    case 0x0002CAB6u: goto L_02CAB6;
    case 0x0002CAC8u: goto L_02CAC8;
    case 0x0002CAD4u: goto L_02CAD4;
    default: goto L_02CA66;
    }

L_02CA66:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {          /* 0x02CA66 tst.b ([$2c, a3], $1); 0x02CA6E bmi.b $2ca7c */
        if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x0002C068u); /* 0x02CA70 tst.b ([$30, a3], $1); 0x02CA78 bpl.w $2c068 */
    }
    push_long(m, r, 0x0002CA82u);                                        /* 0x02CA7C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= 0xA0) return leave(r, 0x0002C8B0u);          /* 0x02CA82 cmpi.w #$a0, d0; 0x02CA86 ble.w $2c8b0 */
    r->d[0] = set_word(r->d[0], 0x30u);                                /* 0x02CA8A move.w #$30, d0 */
    push_long(m, r, 0x0002CA94u);                                        /* 0x02CA8E jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02CA94:
    return leave(r, 0x0002C068u);                                        /* 0x02CA94 bra.w $2c068 */
L_02CA98:
    push_long(m, r, 0x0002CA9Cu);                                        /* 0x02CA98 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x02CA9C andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x02CAA0 addq.w #$4, d0 */
    push_long(m, r, 0x0002CAA8u);                                        /* 0x02CAA2 jsr $2aa22.l */
    return leave(r, 0x0002AA22u);
L_02CAA8:
    if ((int16_t)rd16(m, r->a[2] + 8u) >= 0x50) goto L_02CABE;         /* 0x02CAA8 cmpi.w #$50, $8(a2); 0x02CAAE bge.b $2cabe */
    push_long(m, r, 0x0002CAB6u);                                        /* 0x02CAB0 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CAB6:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0002C068u);             /* 0x02CAB6 tst.l d7; 0x02CAB8 bpl.w $2c068 */
    goto L_02CAA8;                                                     /* 0x02CABC bra.b $2caa8 */
L_02CABE:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x02CABE move.w #$2c, d0 */
    push_long(m, r, 0x0002CAC8u);                                        /* 0x02CAC2 jsr $2a9e0.l */
    return leave(r, 0x0002A9E0u);
L_02CAC8:
    if ((int32_t)r->d[7] >= 0) return leave(r, 0x0002C068u);             /* 0x02CAC8 tst.l d7; 0x02CACA bpl.w $2c068 */
    push_long(m, r, 0x0002CAD4u);                                        /* 0x02CACE jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CAD4:
    goto L_02CAC8;                                                     /* 0x02CAD4 bra.b $2cac8 */
}
