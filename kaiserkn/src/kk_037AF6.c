/* ROM 0x037AF6: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from difficulty table 0x037B5A and exit to 0x0367D6. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037AF6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037B4Au: goto L_037B4A;
    case 0x037B18u: goto L_037B18;
    case 0x037B38u: goto L_037B38;
    case 0x037B46u: goto L_037B46;
    default: goto L_037AF6;
    }

L_037AF6:
    push_long(m, r, 0x037AFCu);                                        /* 0x037AF6 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_037B4A;                        /* 0x037AFC beq.b $37b4a */
    if (rd16(m, r->a[3] + 0x5Cu) == 5u) return leave(r, 0x0376BEu);    /* 0x037AFE cmpi.w #$5, $5c(a3); 0x037B04 beq.w $376be */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037B08 clr.w $58(a2) */
    push_long(m, r, 0x037B12u);                                        /* 0x037B0C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x037B18u);                                        /* 0x037B12 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_037B18:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0367D6u);     /* 0x037B18 btst.b #$1d, d6; 0x037B1C beq.w $367d6 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) < 0x14) goto L_037AF6;       /* 0x037B20 cmpi.w #$14, $62(a3); 0x037B26 blt.b $37af6 */
    push_long(m, r, 0x037B2Cu);                                        /* 0x037B28 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_037B3C;                           /* 0x037B2C bmi.b $37b3c */
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x037B2E move.w #$3c, d0 */
    push_long(m, r, 0x037B38u);                                        /* 0x037B32 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_037B38:
    return leave(r, 0x0367D6u);                                        /* 0x037B38 bra.w $367d6 */
L_037B3C:
    r->d[0] = set_word(r->d[0], 0x35u);                                /* 0x037B3C move.w #$35, d0 */
    push_long(m, r, 0x037B46u);                                        /* 0x037B40 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_037B46:
    return leave(r, 0x0367D6u);                                        /* 0x037B46 bra.w $367d6 */
L_037B4A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x037B4A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x037B4E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x037B5Au + (uint32_t)(int16_t)r->d[0])); /* 0x037B50 move.w $37b5a(pc, d0.w), $11e(a2) */
    return leave(r, 0x0367D6u);                                        /* 0x037B56 bra.w $367d6 */
}
