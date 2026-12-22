/* DATA 0x0565EA-0x056605: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056616-0x056631: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056642-0x056663: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056674-0x056695: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0566B0-0x0566D9: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0566EA-0x056713: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056724-0x056745: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address) */
/* DATA 0x0563B4-0x0563BB: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0563CA-0x0563DB: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0563FE-0x056405: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056414-0x056425: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056448-0x05644F: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x05645E-0x05646B: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x05648E-0x056495: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0564A4-0x0564B3: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0564D6-0x0564DD: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0564EC-0x0564FD: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056520-0x056527: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056536-0x056547: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x05656A-0x056571: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x056580-0x05658D: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0565B0-0x0565B7: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address)
 * DATA 0x0565C6-0x0565D5: string printed by the jsr $22b2 before it (0x0022B2 reads it at its return address) */
/* ROM 0x0567A6: coin / start lines of the players (region 2 shows the number of coins), task bodies: 0x056748 / 0x056814 player 1, 0x05686A / 0x05690E player 2; 0x05637C / 0x05638A D6 = digit of the coins left, back to (A0); 0x056398.. print the line */
#include "kk_auto.h"

/* ROM 0x0022B2: print the string that follows the call (letters in the low byte, colors in the high byte of D6), from right to left before A0 */
static int sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                    /* 0x0022B2 movea.l (a7), a1 */
    for (;;) {
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a1);                /* 0x0022B4 move.b (a1)+, d6 */
        a1 += 1u;
        if ((uint8_t)r->d[6] == 0u) break;                             /* 0x0022B6 beq.b $22bc */
        r->a[0] -= 2u;                                                 /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->a[1] = r->d[6];                                                 /* 0x0022BC exg.l d6, a1 */
    a1 = (a1 + 1u) & ~1u;                                              /* 0x0022BE addq.l #$1, d6 ; 0x0022C0 bclr.b #$0, d6 */
    wr32(m, r->a[7], a1);                                              /* 0x0022C4 move.l d6, (a7) */
    r->d[6] = r->a[1]; r->a[1] = a1;                                   /* 0x0022C6 exg.l d6, a1 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0022C8 rts */
    return 0;
}

/* ROM 0x0565DC: clear the price line of player 1 */
static int sKk_0565DC(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0565DC move.w #$9100, d6 */
    r->a[0] = 0x0061C4C2u;                                             /* 0x0565E0 lea.l $61c4c2.l, a0 */
    push_long(m, r, 0x000565EAu);                                      /* 0x0565E6 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056606 rts  */
    return 0;
}

/* ROM 0x056608: clear the price line of player 2 */
static int sKk_056608(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056608 move.w #$9100, d6 */
    r->a[0] = 0x0061C3C2u;                                             /* 0x05660C lea.l $61c3c2.l, a0 */
    push_long(m, r, 0x00056616u);                                      /* 0x056612 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056632 rts  */
    return 0;
}

/* ROM 0x056634: print PRESS START BUTTON for player 1 */
static int sKk_056634(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056634 move.w #$9100, d6 */
    r->a[0] = 0x0061C4C6u;                                             /* 0x056638 lea.l $61c4c6.l, a0 */
    push_long(m, r, 0x00056642u);                                      /* 0x05663E jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056664 rts  */
    return 0;
}

/* ROM 0x056666: print PRESS START BUTTON for player 2 */
static int sKk_056666(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056666 move.w #$9100, d6 */
    r->a[0] = 0x0061C3C6u;                                             /* 0x05666A lea.l $61c3c6.l, a0 */
    push_long(m, r, 0x00056674u);                                      /* 0x056670 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056696 rts  */
    return 0;
}

/* ROM 0x0566A2: clear the start line of player 1 */
static int sKk_0566A2(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0566A2 move.w #$9100, d6 */
    r->a[0] = 0x0061C4C6u;                                             /* 0x0566A6 lea.l $61c4c6.l, a0 */
    push_long(m, r, 0x000566B0u);                                      /* 0x0566AC jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0566DA rts  */
    return 0;
}

/* ROM 0x0566DC: clear the start line of player 2 */
static int sKk_0566DC(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0566DC move.w #$9100, d6 */
    r->a[0] = 0x0061C3C6u;                                             /* 0x0566E0 lea.l $61c3c6.l, a0 */
    push_long(m, r, 0x000566EAu);                                      /* 0x0566E6 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056714 rts  */
    return 0;
}

/* ROM 0x056716: print the 2 player game line */
static int sKk_056716(const f3mem_t *m, f3regs_t *r)
{

    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056716 move.w #$9100, d6 */
    r->a[0] = 0x0061C4C0u;                                             /* 0x05671A lea.l $61c4c0.l, a0 */
    push_long(m, r, 0x00056724u);                                      /* 0x056720 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x056746 rts  */
    return 0;
}

/* ROM 0x056698: clear both start lines */
static int sKk_056698(const f3mem_t *m, f3regs_t *r)
{

    push_long(m, r, 0x0005669Cu);                                      /* 0x056698 jsr $566a2(pc) */
    if (sKk_0566A2(m, r) < 0) return -1;
    push_long(m, r, 0x000566A0u);                                      /* 0x05669C jsr $566dc(pc) */
    if (sKk_0566DC(m, r) < 0) return -1;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0566A0 rts  */
    return 0;
}

int Kk_0567A6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005637Cu: goto L_05637C;
    case 0x0005638Au: goto L_05638A;
    case 0x00056398u: goto L_056398;
    case 0x000563E2u: goto L_0563E2;
    case 0x0005642Cu: goto L_05642C;
    case 0x00056472u: goto L_056472;
    case 0x000564BAu: goto L_0564BA;
    case 0x00056504u: goto L_056504;
    case 0x0005654Eu: goto L_05654E;
    case 0x00056594u: goto L_056594;
    case 0x00056748u: goto L_056748;
    case 0x00056754u: goto L_056754;
    case 0x00056764u: goto L_056764;
    case 0x0005677Cu: goto L_05677C;
    case 0x0005678Cu: goto L_05678C;
    case 0x000567A6u: goto L_0567A6;
    case 0x000567AAu: goto L_0567AA;
    case 0x000567C8u: goto L_0567C8;
    case 0x000567FAu: goto L_0567FA;
    case 0x00056814u: goto L_056814;
    case 0x00056820u: goto L_056820;
    case 0x00056828u: goto L_056828;
    case 0x00056840u: goto L_056840;
    case 0x00056850u: goto L_056850;
    case 0x0005686Au: goto L_05686A;
    case 0x0005687Eu: goto L_05687E;
    case 0x0005688Eu: goto L_05688E;
    case 0x000568A6u: goto L_0568A6;
    case 0x000568B6u: goto L_0568B6;
    case 0x000568D0u: goto L_0568D0;
    case 0x000568D4u: goto L_0568D4;
    case 0x000568F4u: goto L_0568F4;
    case 0x0005690Eu: goto L_05690E;
    case 0x00056922u: goto L_056922;
    case 0x0005692Au: goto L_05692A;
    case 0x00056942u: goto L_056942;
    case 0x00056952u: goto L_056952;
    default: return -1;
    }

L_05637C:
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x1E84u));                /* 0x05637C move.w -$1e84(a5), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, a5 - 0x1E68u))); /* 0x056380 sub.w -$1e68(a5), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0030u)); /* 0x056384 addi.w #$30, d6 */
    r->pc = r->a[0];                                                   /* 0x056388 jmp (a0) */
    return 0;
L_05638A:
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x1E4Cu));                /* 0x05638A move.w -$1e4c(a5), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - rd16(m, a5 - 0x1E68u))); /* 0x05638E sub.w -$1e68(a5), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0030u)); /* 0x056392 addi.w #$30, d6 */
    r->pc = r->a[0];                                                   /* 0x056396 jmp (a0) */
    return 0;
L_056398:
    push_long(m, r, r->a[0]);                                          /* 0x056398 movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C4B2u;                                             /* 0x05639C movea.l #$61c4b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x0563A2 move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0563A4 move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x0563A8 add.w d6, (a0) */
    r->a[0] = 0x0061C4C2u;                                             /* 0x0563AA lea.l $61c4c2.l, a0 */
    push_long(m, r, 0x000563B4u);                                      /* 0x0563B0 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0563BC move.w #$9100, d6 */
    r->a[0] = 0x0061C4B2u;                                             /* 0x0563C0 lea.l $61c4b2.l, a0 */
    push_long(m, r, 0x000563CAu);                                      /* 0x0563C6 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0563DC movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x0563E0 jmp (a0) */
    return 0;
L_0563E2:
    push_long(m, r, r->a[0]);                                          /* 0x0563E2 movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C4B2u;                                             /* 0x0563E6 movea.l #$61c4b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x0563EC move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0563EE move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x0563F2 add.w d6, (a0) */
    r->a[0] = 0x0061C4C2u;                                             /* 0x0563F4 lea.l $61c4c2.l, a0 */
    push_long(m, r, 0x000563FEu);                                      /* 0x0563FA jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056406 move.w #$9100, d6 */
    r->a[0] = 0x0061C4B2u;                                             /* 0x05640A lea.l $61c4b2.l, a0 */
    push_long(m, r, 0x00056414u);                                      /* 0x056410 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x056426 movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x05642A jmp (a0) */
    return 0;
L_05642C:
    push_long(m, r, r->a[0]);                                          /* 0x05642C movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C4B2u;                                             /* 0x056430 movea.l #$61c4b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x056436 move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056438 move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x05643C add.w d6, (a0) */
    r->a[0] = 0x0061C4C2u;                                             /* 0x05643E lea.l $61c4c2.l, a0 */
    push_long(m, r, 0x00056448u);                                      /* 0x056444 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056450 move.w #$9100, d6 */
    r->a[0] = 0x0061C4B2u;                                             /* 0x056454 lea.l $61c4b2.l, a0 */
    push_long(m, r, 0x0005645Eu);                                      /* 0x05645A jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05646C movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x056470 jmp (a0) */
    return 0;
L_056472:
    push_long(m, r, r->a[0]);                                          /* 0x056472 movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C4B2u;                                             /* 0x056476 movea.l #$61c4b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x05647C move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x05647E move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x056482 add.w d6, (a0) */
    r->a[0] = 0x0061C4C2u;                                             /* 0x056484 lea.l $61c4c2.l, a0 */
    push_long(m, r, 0x0005648Eu);                                      /* 0x05648A jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056496 move.w #$9100, d6 */
    r->a[0] = 0x0061C4B2u;                                             /* 0x05649A lea.l $61c4b2.l, a0 */
    push_long(m, r, 0x000564A4u);                                      /* 0x0564A0 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0564B4 movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x0564B8 jmp (a0) */
    return 0;
L_0564BA:
    push_long(m, r, r->a[0]);                                          /* 0x0564BA movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C3B2u;                                             /* 0x0564BE movea.l #$61c3b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x0564C4 move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0564C6 move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x0564CA add.w d6, (a0) */
    r->a[0] = 0x0061C3C2u;                                             /* 0x0564CC lea.l $61c3c2.l, a0 */
    push_long(m, r, 0x000564D6u);                                      /* 0x0564D2 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0564DE move.w #$9100, d6 */
    r->a[0] = 0x0061C3B2u;                                             /* 0x0564E2 lea.l $61c3b2.l, a0 */
    push_long(m, r, 0x000564ECu);                                      /* 0x0564E8 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0564FE movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x056502 jmp (a0) */
    return 0;
L_056504:
    push_long(m, r, r->a[0]);                                          /* 0x056504 movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C3B2u;                                             /* 0x056508 movea.l #$61c3b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x05650E move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056510 move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x056514 add.w d6, (a0) */
    r->a[0] = 0x0061C3C2u;                                             /* 0x056516 lea.l $61c3c2.l, a0 */
    push_long(m, r, 0x00056520u);                                      /* 0x05651C jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056528 move.w #$9100, d6 */
    r->a[0] = 0x0061C3B2u;                                             /* 0x05652C lea.l $61c3b2.l, a0 */
    push_long(m, r, 0x00056536u);                                      /* 0x056532 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x056548 movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x05654C jmp (a0) */
    return 0;
L_05654E:
    push_long(m, r, r->a[0]);                                          /* 0x05654E movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C3B2u;                                             /* 0x056552 movea.l #$61c3b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x056558 move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x05655A move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x05655E add.w d6, (a0) */
    r->a[0] = 0x0061C3C2u;                                             /* 0x056560 lea.l $61c3c2.l, a0 */
    push_long(m, r, 0x0005656Au);                                      /* 0x056566 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x056572 move.w #$9100, d6 */
    r->a[0] = 0x0061C3B2u;                                             /* 0x056576 lea.l $61c3b2.l, a0 */
    push_long(m, r, 0x00056580u);                                      /* 0x05657C jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05658E movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x056592 jmp (a0) */
    return 0;
L_056594:
    push_long(m, r, r->a[0]);                                          /* 0x056594 movem.l d6/a0, -(a7) */
    push_long(m, r, r->d[6]);
    r->a[0] = 0x0061C3B2u;                                             /* 0x056598 movea.l #$61c3b2, a0 */
    wr16(m, r->a[0], (uint16_t)r->d[6]);                               /* 0x05659E move.w d6, (a0) */
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0565A0 move.w #$9100, d6 */
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + (uint16_t)r->d[6])); /* 0x0565A4 add.w d6, (a0) */
    r->a[0] = 0x0061C3C2u;                                             /* 0x0565A6 lea.l $61c3c2.l, a0 */
    push_long(m, r, 0x000565B0u);                                      /* 0x0565AC jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = set_word(r->d[6], 0x9100u);                              /* 0x0565B8 move.w #$9100, d6 */
    r->a[0] = 0x0061C3B2u;                                             /* 0x0565BC lea.l $61c3b2.l, a0 */
    push_long(m, r, 0x000565C6u);                                      /* 0x0565C2 jsr $22b2.w */
    if (sKk_0022B2(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0565D6 movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = r->a[0];                                                   /* 0x0565DA jmp (a0) */
    return 0;
L_056748:
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_0567A6;                /* 0x056748..0x056750 cmpi.w #$2, $1ffffe.l ; bne.w $567a6 */
L_056754:
    r->a[0] = 0x00056764u;                                             /* 0x056754 lea.l $56764(pc), a0 */
    if (rd16(m, a5 - 0x1E4Cu) == 0u) goto L_05637C;                    /* 0x056758..0x05675C tst.w -$1e4c(a5) ; beq.w $5637c */
    goto L_05638A;                                                     /* 0x056760 bra.w $5638a */
L_056764:
    r->a[0] = 0x0005677Cu;                                             /* 0x056764 lea.l $5677c(pc), a0 */
    if ((int8_t)(uint8_t)r->d[6] <= 48) goto L_0567AA;                 /* 0x056768..0x05676C cmpi.b #$30, d6 ; ble.w $567aa */
    if ((uint8_t)r->d[6] == 0x31u) goto L_056398;                      /* 0x056770..0x056774 cmpi.b #$31, d6 ; beq.w $56398 */
    goto L_0563E2;                                                     /* 0x056778 bra.w $563e2 */
L_05677C:
    if (rd16(m, a5 - 0x1E8Cu) != 0u) goto L_0567AA;                    /* 0x05677C..0x056780 tst.w -$1e8c(a5) ; bne.w $567aa */
    push_word(m, r, 0x0001u);                                          /* 0x056784 move.w #$1, -(a7) */
    push_long(m, r, 0x0005678Cu);                                      /* 0x056788 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05678C:
    r->a[7] += 2u;                                                     /* 0x05678C addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_0567E2;           /* 0x05678E..0x056794 btst.b #$7, $6318(a5) ; bne.w $567e2 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_0567E2;           /* 0x056798..0x05679E btst.b #$5, $6316(a5) ; bne.w $567e2 */
    goto L_056754;                                                     /* 0x0567A2 bra.w $56754 */
L_0567A6:
    push_long(m, r, 0x000567AAu);                                      /* 0x0567A6 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_0567AA:
    wr8(m, a5 + 0x6318u, (uint8_t)(rd8(m, a5 + 0x6318u) | 0x1u));      /* 0x0567AA bset.b #$0, $6318(a5) */
    push_long(m, r, 0x000567B4u);                                      /* 0x0567B0 jsr $565dc(pc) */
    if (sKk_0565DC(m, r) < 0) return -1;
L_0567B4:
    if ((rd8(m, a5 + 0x6318u) & 0x2u) != 0u) goto L_0567EA;            /* 0x0567B4..0x0567BA btst.b #$1, $6318(a5) ; bne.b $567ea */
    push_long(m, r, 0x000567C0u);                                      /* 0x0567BC jsr $56634(pc) */
    if (sKk_056634(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0567C0 move.w #$1, -(a7) */
    push_long(m, r, 0x000567C8u);                                      /* 0x0567C4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0567C8:
    r->a[7] += 2u;                                                     /* 0x0567C8 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_0567E2;           /* 0x0567CA..0x0567D0 btst.b #$7, $6318(a5) ; bne.w $567e2 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_0567E2;           /* 0x0567D4..0x0567DA btst.b #$5, $6316(a5) ; bne.w $567e2 */
    goto L_0567B4;                                                     /* 0x0567DE bra.w $567b4 */
L_0567E2:
    push_long(m, r, 0x000567E6u);                                      /* 0x0567E2 jsr $56698(pc) */
    if (sKk_056698(m, r) < 0) return -1;
    push_long(m, r, 0x000567EAu);                                      /* 0x0567E6 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_0567EA:
    push_long(m, r, 0x000567EEu);                                      /* 0x0567EA jsr $56698(pc) */
    if (sKk_056698(m, r) < 0) return -1;
L_0567EE:
    push_long(m, r, 0x000567F2u);                                      /* 0x0567EE jsr $56716(pc) */
    if (sKk_056716(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0567F2 move.w #$1, -(a7) */
    push_long(m, r, 0x000567FAu);                                      /* 0x0567F6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0567FA:
    r->a[7] += 2u;                                                     /* 0x0567FA addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_0567E2;           /* 0x0567FC..0x056802 btst.b #$7, $6318(a5) ; bne.w $567e2 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_0567E2;           /* 0x056806..0x05680C btst.b #$5, $6316(a5) ; bne.w $567e2 */
    goto L_0567EE;                                                     /* 0x056810 bra.w $567ee */
L_056814:
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_0567A6;                /* 0x056814..0x05681C cmpi.w #$2, $1ffffe.l ; bne.w $567a6 */
L_056820:
    r->a[0] = 0x00056828u;                                             /* 0x056820 lea.l $56828(pc), a0 */
    goto L_05637C;                                                     /* 0x056824 bra.w $5637c */
L_056828:
    r->a[0] = 0x00056840u;                                             /* 0x056828 lea.l $56840(pc), a0 */
    if ((int8_t)(uint8_t)r->d[6] <= 48) goto L_0567AA;                 /* 0x05682C..0x056830 cmpi.b #$30, d6 ; ble.w $567aa */
    if ((uint8_t)r->d[6] == 0x31u) goto L_05642C;                      /* 0x056834..0x056838 cmpi.b #$31, d6 ; beq.w $5642c */
    goto L_056472;                                                     /* 0x05683C bra.w $56472 */
L_056840:
    if (rd16(m, a5 - 0x1E8Cu) != 0u) goto L_0567AA;                    /* 0x056840..0x056844 tst.w -$1e8c(a5) ; bne.w $567aa */
    push_word(m, r, 0x0001u);                                          /* 0x056848 move.w #$1, -(a7) */
    push_long(m, r, 0x00056850u);                                      /* 0x05684C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056850:
    r->a[7] += 2u;                                                     /* 0x056850 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_0567E2;           /* 0x056852..0x056858 btst.b #$7, $6318(a5) ; bne.w $567e2 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_0567E2;           /* 0x05685C..0x056862 btst.b #$5, $6316(a5) ; bne.w $567e2 */
    goto L_056820;                                                     /* 0x056866 bra.w $56820 */
L_05686A:
    if (rd8(m, a5 - 0x7EF5u) != 0u) goto L_0568D0;                     /* 0x05686A..0x05686E tst.b -$7ef5(a5) ; bne.w $568d0 */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_0568D0;                /* 0x056872..0x05687A cmpi.w #$2, $1ffffe.l ; bne.w $568d0 */
L_05687E:
    r->a[0] = 0x0005688Eu;                                             /* 0x05687E lea.l $5688e(pc), a0 */
    if (rd16(m, a5 - 0x1E4Cu) == 0u) goto L_05637C;                    /* 0x056882..0x056886 tst.w -$1e4c(a5) ; beq.w $5637c */
    goto L_05638A;                                                     /* 0x05688A bra.w $5638a */
L_05688E:
    r->a[0] = 0x000568A6u;                                             /* 0x05688E lea.l $568a6(pc), a0 */
    if ((int8_t)(uint8_t)r->d[6] <= 48) goto L_0568D4;                 /* 0x056892..0x056896 cmpi.b #$30, d6 ; ble.w $568d4 */
    if ((uint8_t)r->d[6] == 0x31u) goto L_0564BA;                      /* 0x05689A..0x05689E cmpi.b #$31, d6 ; beq.w $564ba */
    goto L_056504;                                                     /* 0x0568A2 bra.w $56504 */
L_0568A6:
    if (rd16(m, a5 - 0x1E8Cu) != 0u) goto L_0568D4;                    /* 0x0568A6..0x0568AA tst.w -$1e8c(a5) ; bne.w $568d4 */
    push_word(m, r, 0x0001u);                                          /* 0x0568AE move.w #$1, -(a7) */
    push_long(m, r, 0x000568B6u);                                      /* 0x0568B2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0568B6:
    r->a[7] += 2u;                                                     /* 0x0568B6 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_0567E2;           /* 0x0568B8..0x0568BE btst.b #$7, $6318(a5) ; bne.w $567e2 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_0567E2;           /* 0x0568C2..0x0568C8 btst.b #$5, $6316(a5) ; bne.w $567e2 */
    goto L_05687E;                                                     /* 0x0568CC bra.w $5687e */
L_0568D0:
    push_long(m, r, 0x000568D4u);                                      /* 0x0568D0 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_0568D4:
    wr8(m, a5 + 0x6318u, (uint8_t)(rd8(m, a5 + 0x6318u) | 0x2u));      /* 0x0568D4 bset.b #$1, $6318(a5) */
    push_long(m, r, 0x000568DEu);                                      /* 0x0568DA jsr $56608(pc) */
    if (sKk_056608(m, r) < 0) return -1;
L_0568DE:
    if ((rd8(m, a5 + 0x6318u) & 0x1u) != 0u) goto L_0567EA;            /* 0x0568DE..0x0568E4 btst.b #$0, $6318(a5) ; bne.w $567ea */
    push_long(m, r, 0x000568ECu);                                      /* 0x0568E8 jsr $56666(pc) */
    if (sKk_056666(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x0568EC move.w #$1, -(a7) */
    push_long(m, r, 0x000568F4u);                                      /* 0x0568F0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0568F4:
    r->a[7] += 2u;                                                     /* 0x0568F4 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_0567E2;           /* 0x0568F6..0x0568FC btst.b #$7, $6318(a5) ; bne.w $567e2 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_0567E2;           /* 0x056900..0x056906 btst.b #$5, $6316(a5) ; bne.w $567e2 */
    goto L_0568DE;                                                     /* 0x05690A bra.w $568de */
L_05690E:
    if (rd8(m, a5 - 0x7EF5u) != 0u) goto L_0568D0;                     /* 0x05690E..0x056912 tst.b -$7ef5(a5) ; bne.w $568d0 */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) goto L_0568D0;                /* 0x056916..0x05691E cmpi.w #$2, $1ffffe.l ; bne.w $568d0 */
L_056922:
    r->a[0] = 0x0005692Au;                                             /* 0x056922 lea.l $5692a(pc), a0 */
    goto L_05637C;                                                     /* 0x056926 bra.w $5637c */
L_05692A:
    r->a[0] = 0x00056942u;                                             /* 0x05692A lea.l $56942(pc), a0 */
    if ((int8_t)(uint8_t)r->d[6] <= 48) goto L_0568D4;                 /* 0x05692E..0x056932 cmpi.b #$30, d6 ; ble.w $568d4 */
    if ((uint8_t)r->d[6] == 0x31u) goto L_05654E;                      /* 0x056936..0x05693A cmpi.b #$31, d6 ; beq.w $5654e */
    goto L_056594;                                                     /* 0x05693E bra.w $56594 */
L_056942:
    if (rd16(m, a5 - 0x1E8Cu) != 0u) goto L_0568D4;                    /* 0x056942..0x056946 tst.w -$1e8c(a5) ; bne.w $568d4 */
    push_word(m, r, 0x0001u);                                          /* 0x05694A move.w #$1, -(a7) */
    push_long(m, r, 0x00056952u);                                      /* 0x05694E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_056952:
    r->a[7] += 2u;                                                     /* 0x056952 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6318u) & 0x80u) != 0u) goto L_0567E2;           /* 0x056954..0x05695A btst.b #$7, $6318(a5) ; bne.w $567e2 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) goto L_0567E2;           /* 0x05695E..0x056964 btst.b #$5, $6316(a5) ; bne.w $567e2 */
    goto L_056922;                                                     /* 0x056968 bra.w $56922 */
}
