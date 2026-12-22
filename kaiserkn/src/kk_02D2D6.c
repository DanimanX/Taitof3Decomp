/* ROM 0x02D2D6: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02D2D6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002D30Eu: goto L_02D30E;   /* other entry of this span */
    case 0x0002D2E6u: goto L_02D2E6;
    case 0x0002D30Au: goto L_02D30A;
    case 0x0002D31Eu: goto L_02D31E;
    case 0x0002D342u: goto L_02D342;
    default: goto L_02D2D6;
    }

L_02D2D6:
    push_long(m, r, 0x0002D2DCu);                                        /* 0x02D2D6 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002D48Au);           /* 0x02D2DC beq.w $2d48a */
L_02D2E0:
    push_long(m, r, 0x0002D2E6u);                                        /* 0x02D2E0 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02D2E6:
    push_long(m, r, 0x0002D2EAu);                                        /* 0x02D2E6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002D48Au);              /* 0x02D2EA bmi.w $2d48a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 0xA) goto L_02D2E0;       /* 0x02D2EE cmpi.w #$a, $62(a3); 0x02D2F4 ble.b $2d2e0 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0x18) return leave(r, 0x0002C068u); /* 0x02D2F6 cmpi.w #$18, $62(a3); 0x02D2FC bgt.w $2c068 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x02D300 move.w #$33, d0 */
    push_long(m, r, 0x0002D30Au);                                        /* 0x02D304 jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D30A:
    return leave(r, 0x0002C068u);                                        /* 0x02D30A bra.w $2c068 */
L_02D30E:
    push_long(m, r, 0x0002D314u);                                        /* 0x02D30E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002D48Au);           /* 0x02D314 beq.w $2d48a */
L_02D318:
    push_long(m, r, 0x0002D31Eu);                                        /* 0x02D318 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02D31E:
    push_long(m, r, 0x0002D322u);                                        /* 0x02D31E jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x0002D48Au);              /* 0x02D322 bmi.w $2d48a */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) <= 5) goto L_02D318;         /* 0x02D326 cmpi.w #$5, $62(a3); 0x02D32C ble.b $2d318 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 0xF) return leave(r, 0x0002C068u); /* 0x02D32E cmpi.w #$f, $62(a3); 0x02D334 bgt.w $2c068 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x02D338 move.w #$33, d0 */
    push_long(m, r, 0x0002D342u);                                        /* 0x02D33C jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D342:
    return leave(r, 0x0002C068u);                                        /* 0x02D342 bra.w $2c068 */
}
