/* ROM 0x038A4C: check AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x038E7C and exit to 0x037B98. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_038A4C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038A80u: goto L_038A80;
    case 0x038A68u: goto L_038A68;
    case 0x038A7Cu: goto L_038A7C;
    case 0x038A8Au: goto L_038A8A;
    case 0x038A98u: goto L_038A98;
    default: goto L_038A4C;
    }

L_038A4C:
    push_long(m, r, 0x038A52u);                                        /* 0x038A4C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_038E6C;                        /* 0x038A52 beq.w $38e6c */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_038A8E;                     /* 0x038A56 cmpi.w #$70, d2; 0x038A5A bls.b $38a8e */
    if ((uint16_t)r->d[2] < 0x94u) goto L_038A80;                      /* 0x038A5C cmpi.w #$94, d2; 0x038A60 bcs.b $38a80 */
    push_long(m, r, 0x038A66u);                                        /* 0x038A62 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_038A80;                           /* 0x038A66 bmi.b $38a80 */
L_038A68:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_038A80; /* 0x038A68 tst.b ([$2c, a3], $1); 0x038A70 bmi.b $38a80 */
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x038A72 move.w #$3d, d0 */
    push_long(m, r, 0x038A7Cu);                                        /* 0x038A76 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_038A7C:
    return leave(r, 0x037B98u);                                        /* 0x038A7C bra.w $37b98 */
L_038A80:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x038A80 move.w #$33, d0 */
    push_long(m, r, 0x038A8Au);                                        /* 0x038A84 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_038A8A:
    return leave(r, 0x037B98u);                                        /* 0x038A8A bra.w $37b98 */
L_038A8E:
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x038A8E move.w #$2e, d0 */
    push_long(m, r, 0x038A98u);                                        /* 0x038A92 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_038A98:
    return leave(r, 0x037B98u);                                        /* 0x038A98 bra.w $37b98 */
L_038E6C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x038E6C move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x038E70 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x038E7Cu + (uint32_t)(int16_t)r->d[0])); /* 0x038E72 move.w $38e7c(pc, d0.w), $11e(a2) */
    return leave(r, 0x037B98u);                                        /* 0x038E78 bra.w $37b98 */
}
