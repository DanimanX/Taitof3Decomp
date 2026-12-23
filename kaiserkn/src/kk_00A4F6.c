/* ROM 0x00A536: also translated in this file (lines with its addresses) */
/* ROM 0x00A4F6, 0x00A536: unreferenced task-body fragment next to the service-switch check 0x00A43E
 * (no jsr/jmp/pointer to 0x00A4F6 exists in the ROM). It uses the word at (A7) as scratch (its
 * caller would have reserved it, as 0x00A48A does with subq.l #2,a7), samples D7 = $138B(A5):port
 * 0x4A0002|0xF0 (0x00A558), then for up to 0xB5 frames (jsr $A86) matches every change of D7
 * against the input-code table 0x00A56A (0x00A582 when $1399(A5) == 1). A wrong input (or the
 * time-out) ends in trap #10 / reset / jmp $f2.l (0x00A530..0x00A534); a complete code clears
 * $13CB(A5), sets $1398(A5) = 1 and starts the debug menu (0x0515C0).
 * 0x00A536 is Ghidra's separate entry for the operand of the jmp $f2.l at 0x00A534.
 *
 * Segment captures (TRAMOS, injected because nothing reaches the fragment):
 * seg.py cap 00A4F6 00A4F6 N=6 MAXF=60 STATES=P_play2500 EXIT=000A86 F3_INJECT=00A4F6
 *     F3_INJECT_AT=000276 F3_INJECT_ABORT=1 F3_PORTS=1 F3_NOIRQ=1
 * seg.py cap 00A4F6 00A4FC N=4 MAXF=60 STATES=P_play2500 EXIT=000A86 F3_INJECT=00A4FC
 *     F3_INJECT_AT=000276 F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE8=411399=01
 * seg.py cap 00A4F6 00A518 N=10 MAXF=80 STATES=P_play2500 EXIT=000A86,00A530,00A556 F3_INJECT=00A518
 *     F3_INJECT_AT=000276 F3_INJECT_ABORT=1 F3_PORTS=1 F3_NOIRQ=1 F3_POKE8=41138B=FF,4080F2=FF,4080F3=FF
 *     "F3_INJECT_REGS=A0=A56A|A57E|A56C|A56A|A56A,D0=B4|B4|B4|B4|0,SP=4080F8|4080F8|4080F8|4080F0|4080F0"
 */
#include "kk_auto.h"

/* ROM 0x00A558: D7.w = ($138B(A5) << 8) | (port 0x4A0002 | 0xF0). */
static void read_code_a558(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = rd16(m, r->a[5] + 0x138Au);                          /* 0x00A558 move.w $138a(a5),d7 */
    w = (uint16_t)(w << 8);                                           /* 0x00A55C asl.w #8,d7 */
    w = (uint16_t)(w | rd8(m, 0x4A0002u));                            /* 0x00A55E or.b $4a0002.l,d7 */
    w = (uint16_t)(w | 0xF0u);                                        /* 0x00A564 ori.b #$f0,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
    r->a[7] += 4u;                                                    /* 0x00A568 rts */
}

int Kk_00A4F6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00A4F6u: goto L_A4F6;
    case 0x00A4FCu: goto L_A4FC;
    case 0x00A518u: goto L_A518;
    case 0x00A550u: goto L_A550;
    case 0x00A530u: goto L_A530;
    default: return -1;
    }

L_A4F6:
    push_long(m, r, 0x00A4FAu);                                       /* 0x00A4F6 jsr $a558(pc) */
    read_code_a558(m, r);
    wr16(m, r->a[7], (uint16_t)r->d[7]);                              /* 0x00A4FA move.w d7,(a7) */
L_A4FC:
    r->a[0] = 0x0000A56Au;                                            /* 0x00A4FC lea $a56a(pc),a0 */
    if (rd8(m, r->a[5] + 0x1399u) == 1u)                              /* 0x00A500 cmpi.b #$1,$1399(a5) ; 0x00A506 bne.b $a50c */
        r->a[0] = 0x0000A582u;                                        /* 0x00A508 lea $a582(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x00B4u;                      /* 0x00A50C move.w #$b4,d0 */
    for (;;) {
        push_word(m, r, 1u);                                          /* 0x00A510 move.w #$1,-(a7) */
        push_long(m, r, 0x00A518u);                                   /* 0x00A514 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
L_A518:
        r->a[7] += 2u;                                                /* 0x00A518 addq.l #2,a7 */
        push_long(m, r, 0x00A51Eu);                                   /* 0x00A51A jsr $a558(pc) */
        read_code_a558(m, r);
        if ((uint16_t)r->d[7] != rd16(m, r->a[7])) {                  /* 0x00A51E cmp.w (a7),d7 ; 0x00A520 beq.b $a52c */
            wr16(m, r->a[7], (uint16_t)r->d[7]);                      /* 0x00A522 move.w d7,(a7) */
            uint16_t want = rd16(m, r->a[0]);                         /* 0x00A524 cmp.w (a0)+,d7 */
            r->a[0] += 2u;
            if ((uint16_t)r->d[7] != want)                            /* 0x00A526 bne.b $a530 */
                break;
            if (rd16(m, r->a[0]) == 0u)                               /* 0x00A528 tst.w (a0) ; 0x00A52A beq.b $a53a */
                goto L_A53A;
        }
        uint16_t c = (uint16_t)(r->d[0] - 1u);                        /* 0x00A52C dbra d0,$a510 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | c;
        if (c == 0xFFFFu)
            break;
    }
    r->pc = 0x00A530u;                                                /* no code came: exit */
    return 0;

L_A530:
    /* TRAP #10: format 0 frame on the supervisor stack, which is empty in user mode (reset SSP 0x417FFC); its handler
     * 0x0000EC only replaces the stacked SR, so the RTE stays in supervisor mode and `reset` is allowed */
    r->a[7] = rd32(m, 0x000000u) - 8u;                                /* 0x00A530 trap #$a */
    wr32(m, r->a[7] + 2u, 0x00A532u);
    wr16(m, r->a[7] + 6u, 0x00A8u);
    if (Kk_0000EC(m, r) < 0) return -1;
    r->sr = rd16(m, r->a[7]);
    r->a[7] += 8u;
    /* `reset` only pulses the RESET line of the external devices: no RAM or register changes */
    r->pc = 0x0000F2u;                                                /* 0x00A532 reset ; 0x00A534 jmp $f2.l (cold boot) */
    return 0;

L_A53A:
    push_long(m, r, 0x00A540u);                                       /* 0x00A53A jsr $2640.l */
    if (Kk_002640(m, r) < 0) return -1;
    wr8(m, r->a[5] + 0x13CBu, 0u);                                    /* 0x00A540 sf $13cb(a5) */
    wr8(m, r->a[5] + 0x1398u, 1u);                                    /* 0x00A544 move.b #$1,$1398(a5) */
    push_long(m, r, 0x00A550u);                                       /* 0x00A54A jsr $515c0.l */
    r->pc = 0u;
    if (Kk_0515C0(m, r) < 0) return -1;
    if (r->pc == 0x000A86u)                                           /* the debug menu task yields in 0x051A14 */
        return 0;
L_A550:                                                               /* the debug menu came back */
    push_long(m, r, 0x00A554u);                                       /* 0x00A550 jsr $2640.w */
    if (Kk_002640(m, r) < 0) return -1;
    r->a[7] += 2u;                                                    /* 0x00A554 addq.l #2,a7 */
    r->pc = rd32(m, r->a[7]);                                         /* 0x00A556 rts */
    r->a[7] += 4u;
    return 0;
}
