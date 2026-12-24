/* ROM 0x032600: check projectile counter/range via Kk_032042/Kk_02ACB4/Kk_02AE04 and clear A2+0x138 before exiting to 0x030FBC (or 0x03285C). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_032600(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032636u: goto L_032636;
    case 0x03285Cu: goto L_03285C;   /* entry: handler in the weight table 0x032080 */
    case 0x03264Au: goto L_03264A;
    case 0x03287Eu: goto L_03287E;
    default: goto L_032600;
    }

L_032600:
    if ((uint16_t)r->d[2] < 0xD0u) goto L_03285C;                      /* 0x032600 cmpi.w #$d0, d2; 0x032604 bcs.w $3285c */
    push_long(m, r, 0x03260Eu);                                        /* 0x032608 jsr $32042.l */
    if (Kk_032042(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) {                                        /* 0x03260E bpl.b $32636 */
        push_long(m, r, 0x032616u);                                    /* 0x032610 jsr $2acb4.l */
        if (Kk_02ACB4(m, r) < 0) return -1;
        if ((int16_t)r->d[1] < 0) goto L_03264A;                       /* 0x032616 bmi.w $3264a */
        if ((uint16_t)r->d[0] < 0xF0u) goto L_03285C;                  /* 0x03261A cmpi.w #$f0, d0; 0x03261E bcs.w $3285c */
        if (rd16(m, r->a[3] + 0x56u) != 3u) return leave(r, 0x032880u); /* 0x032622 cmpi.w #$3, $56(a3); 0x032628 bne.w $32880 */
        push_long(m, r, 0x032632u);                                    /* 0x03262C jsr $2ae04.l */
        if (Kk_02AE04(m, r) < 0) return -1;
        if ((uint16_t)r->d[0] == 0u) return leave(r, 0x032880u);       /* 0x032632 beq.w $32880 */
    }
L_032636:
    r->a[0] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x032636 movea.l $2c(a2), a0 */
    if ((int8_t)rd8(m, r->a[0] + 1u) >= 0) {                           /* 0x03263A tst.b $1(a0); 0x03263E bmi.b $3264a */
        r->d[0] = set_word(r->d[0], 0x2Eu);                            /* 0x032640 move.w #$2e, d0 */
        push_long(m, r, 0x03264Au);                                    /* 0x032644 jsr $2a96a.l */
        r->pc = 0x02A96Au;
        if (Kk_02A96A(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
    }
L_03264A:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x03264A clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x03264E bra.w $30fbc */
L_03285C:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x03285C tst.w ([$2c, a3], $1); 0x032864 bmi.b $32872 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x030FBCu); /* 0x032866 tst.w ([$30, a3], $1); 0x03286E bpl.w $30fbc */
    }
    push_long(m, r, 0x032878u);                                        /* 0x032872 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03287Eu);                                        /* 0x032878 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03287E:
    goto L_03285C;                                                     /* 0x03287E bra.b $3285c */
}
