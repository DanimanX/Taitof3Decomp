/* ROM 0x02CF7C: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02CF7C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02CFA0u: goto L_02CFA0;
    case 0x0002CFB4u: goto L_02CFB4;
    case 0x0002CFC2u: goto L_02CFC2;
    default: goto L_02CF7C;
    }

L_02CF7C:
    push_long(m, r, 0x0002CF82u);                                        /* 0x02CF7C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002D48Au);           /* 0x02CF82 beq.w $2d48a */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_02CFD2;                     /* 0x02CF86 cmpi.w #$70, d2; 0x02CF8A bls.b $2cfd2 */
    if (rd16(m, r->a[3] + 0x58u) == 0x1Cu) goto L_02CFC6;              /* 0x02CF8C cmpi.w #$1c, $58(a3); 0x02CF92 beq.b $2cfc6 */
    if ((uint16_t)r->d[2] < 0x94u) goto L_02CFB8;                      /* 0x02CF94 cmpi.w #$94, d2; 0x02CF98 bcs.b $2cfb8 */
    push_long(m, r, 0x0002CF9Eu);                                        /* 0x02CF9A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_02CFB8;                           /* 0x02CF9E bmi.b $2cfb8 */
L_02CFA0:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02CFB8; /* 0x02CFA0 tst.b ([$2c, a3], $1); 0x02CFA8 bmi.b $2cfb8 */
    r->d[0] = set_word(r->d[0], 0x30u);                                /* 0x02CFAA move.w #$30, d0 */
    push_long(m, r, 0x0002CFB4u);                                        /* 0x02CFAE jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02CFB4:
    return leave(r, 0x0002C068u);                                        /* 0x02CFB4 bra.w $2c068 */
L_02CFB8:
    r->d[0] = set_word(r->d[0], 0x40u);                                /* 0x02CFB8 move.w #$40, d0 */
    push_long(m, r, 0x0002CFC2u);                                        /* 0x02CFBC jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02CFC2:
    return leave(r, 0x0002C068u);                                        /* 0x02CFC2 bra.w $2c068 */
L_02CFC6:
    push_long(m, r, 0x0002CFCAu);                                        /* 0x02CFC6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02CFCA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02CFA0;                        /* 0x02CFCE bne.b $2cfa0 */
    return leave(r, 0x0002CFF2u);                                        /* 0x02CFD0 bra.b $2cff2 */
L_02CFD2:
    push_long(m, r, 0x0002CFD6u);                                        /* 0x02CFD2 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02CFD6 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002CFF2u);           /* 0x02CFDA beq.b $2cff2 */
    if ((uint16_t)r->d[0] != 3u) return leave(r, 0x0002CF60u);           /* 0x02CFDC cmpi.w #$3, d0; 0x02CFE0 bne.w $2cf60 */
    return leave(r, 0x0002CFE4u);
}
