/* ROM 0x033504: if D7 bits 16..17 are set, roll Kk_02AE04 and exit to 0x030FBC on miss; otherwise check range/state via Kk_02AC20 and Kk_0334D6. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_033504(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033520u: goto L_033520;
    case 0x03352Au: goto L_03352A;
    case 0x033538u: goto L_033538;
    case 0x03354Cu: goto L_03354C;
    case 0x033556u: goto L_033556;
    case 0x033570u: goto L_033570;
    default: goto L_033504;
    }

L_033504:
    if ((r->d[7] & 0x10000u) != 0u) goto L_033538;                     /* 0x033504 btst.b #$10, d7; 0x033508 bne.w $33538 */
    if ((r->d[7] & 0x20000u) != 0u) goto L_033538;                     /* 0x03350C btst.b #$11, d7; 0x033510 bne.w $33538 */
    r->d[0] = 0x6000B0u;                                               /* 0x033514 move.l #$6000b0, d0 */
    push_long(m, r, 0x033520u);                                        /* 0x03351A jsr $2ac20.l */
    return leave(r, 0x02AC20u);
L_033520:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x033520 beq.w $30ff6 */
    push_long(m, r, 0x03352Au);                                        /* 0x033524 jsr $334d6.l */
    return leave(r, 0x0334D6u);
L_03352A:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FF6u);                /* 0x03352A beq.w $30ff6 */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x03352E move.w #$2e, d0 */
    push_long(m, r, 0x033538u);                                        /* 0x033532 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_033538:
    push_long(m, r, 0x03353Eu);                                        /* 0x033538 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x030FBCu);           /* 0x03353E beq.w $30fbc */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x033542 move.w #$5, d0 */
    push_long(m, r, 0x03354Cu);                                        /* 0x033546 jsr $2aa22.l */
    return leave(r, 0x02AA22u);
L_03354C:
    if ((r->sr & 4u) != 0u) return leave(r, 0x030FBCu);                /* 0x03354C beq.w $30fbc */
L_033550:
    push_long(m, r, 0x033556u);                                        /* 0x033550 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_033556:
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x50) {                       /* 0x033556 cmpi.w #$50, $8(a2); 0x03355C bge.b $33566 */
        if ((int32_t)r->d[7] >= 0) return leave(r, 0x030FBCu);         /* 0x03355E tst.l d7; 0x033560 bpl.w $30fbc */
        goto L_033550;                                                 /* 0x033564 bra.b $33550 */
    }
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x033566 move.w #$2c, d0 */
    push_long(m, r, 0x033570u);                                        /* 0x03356A jsr $2a9e0.l */
    return leave(r, 0x02A9E0u);
L_033570:
    return leave(r, 0x030FBCu);                                        /* 0x033570 bra.w $30fbc */
}
