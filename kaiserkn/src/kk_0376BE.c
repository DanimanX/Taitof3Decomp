/* ROM 0x0376BE: AI aggressiveness check via Kk_02AE04; on miss set cooldown A2+0x11E from table 0x037B5A and exit to 0x0367D6; on hit with D2.w > 0xA0 and A3+0x5C != 5 exit to 0x0367D6 (other paths yield via 0x02A96A/0x02AA3C/0x02A8A2 -> 0x000A86). */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0376BE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0376DEu: goto L_0376DE;
    case 0x0376FAu: goto L_0376FA;
    case 0x037716u: goto L_037716;
    case 0x037738u: goto L_037738;
    case 0x037752u: goto L_037752;
    case 0x03775Eu: goto L_03775E;
    default: goto L_0376BE;
    }

L_0376BE:
    push_long(m, r, 0x0376C4u);                                        /* 0x0376BE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_037B4A;                        /* 0x0376C4 beq.w $37b4a */
    if ((uint16_t)r->d[2] <= 0x70u) goto L_0376FE;                     /* 0x0376C8 cmpi.w #$70, d2; 0x0376CC bls.b $376fe */
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x0376CE cmpi.w #$a0, d2; 0x0376D2 bhi.b $376de */
        r->d[0] = set_word(r->d[0], 6u);                               /* 0x0376D4 move.w #$6, d0 */
        push_long(m, r, 0x0376DEu);                                    /* 0x0376D8 jsr $2aa3c.l */
        return leave(r, 0x02AA3Cu);
    }
L_0376DE:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x0367D6u);    /* 0x0376DE cmpi.w #$5, $5c(a3); 0x0376E4 bne.w $367d6 */
L_0376E8:
    if (rd16(m, r->a[3] + 0x56u) == 4u) goto L_03771A;                 /* 0x0376E8 cmpi.w #$4, $56(a3); 0x0376EE beq.b $3771a */
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x0376F0 move.w #$3c, d0 */
    push_long(m, r, 0x0376FAu);                                        /* 0x0376F4 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_0376FA:
    return leave(r, 0x0367D6u);                                        /* 0x0376FA bra.w $367d6 */
L_0376FE:
    if (rd16(m, r->a[3] + 0x56u) == 4u) goto L_03771A;                 /* 0x0376FE cmpi.w #$4, $56(a3); 0x037704 beq.b $3771a */
    push_long(m, r, 0x03770Au);                                        /* 0x037706 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_0376E8;                           /* 0x03770A bmi.b $376e8 */
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x03770C move.w #$1d, d0 */
    push_long(m, r, 0x037716u);                                        /* 0x037710 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_037716:
    return leave(r, 0x0367D6u);                                        /* 0x037716 bra.w $367d6 */
L_03771A:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) return leave(r, 0x0367D6u);    /* 0x03771A cmpi.w #$5, $5c(a3); 0x037720 bne.w $367d6 */
    if ((uint16_t)r->d[2] <= 0x76u) goto L_03773A;                     /* 0x037724 cmpi.w #$76, d2; 0x037728 bls.w $3773a */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03772C move.w #$1, $58(a2) */
    push_long(m, r, 0x037738u);                                        /* 0x037732 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_037738:
    goto L_03771A;                                                     /* 0x037738 bra.b $3771a */
L_03773A:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) goto L_037754;                 /* 0x03773A cmpi.w #$5, $5c(a3); 0x037740 bne.b $37754 */
    push_long(m, r, 0x037748u);                                        /* 0x037742 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037748 clr.w $58(a2) */
    push_long(m, r, 0x037752u);                                        /* 0x03774C jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_037752:
    goto L_03773A;                                                     /* 0x037752 bra.b $3773a */
L_037754:
    r->d[0] = set_word(r->d[0], 0x3Au);                                /* 0x037754 move.w #$3a, d0 */
    push_long(m, r, 0x03775Eu);                                        /* 0x037758 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_03775E:
    return leave(r, 0x0367D6u);                                        /* 0x03775E bra.w $367d6 */
L_037B4A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x037B4A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x037B4E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x037B5Au + (uint32_t)(int16_t)r->d[0])); /* 0x037B50 move.w $37b5a(pc, d0.w), $11e(a2) */
    return leave(r, 0x0367D6u);                                        /* 0x037B56 bra.w $367d6 */
}
