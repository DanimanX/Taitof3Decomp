/* ROM 0x0A4EE0: stage-effect task body.  One pass runs the per-frame setup
 * chain 0x0A4F02 (palette upload 0x000B58, sprite list rebuild 0x004E38,
 * playfield wipes 0x006D96) and then yields on TRAP #5; the four effect
 * ticks and the TRAP #4 command run after the frame break:
 *
 *   0A4EE0  bsr.w $a4f02
 *   0A4EE4  trap  #$5        ; the task sleeps and resumes at 0x0A4EE4
 *   0A4EE6  bsr.w $a549c ; bsr.w $a5540 ; bsr.w $a56a4 ; bsr.w $a61ce
 *   0A4EF6  move.l #$3c,-(a7) ; trap #$4 ; addq.l #4,a7
 *   0A4F00  bra.b  $a4ee4
 *
 * The capture is the segment entry -> 0x0A4EE4 (the yield), so this file
 * translates the setup chain and stops at the TRAP #5; the loop after it is
 * sketched above only.  0x0A4F02, 0x006D96, 0x006CDE and 0x006D3A are static
 * helpers here; 0x000B58, 0x004E38, 0x006C0E, 0x006C66, 0x006CA2 and
 * 0x006EAE come from ea_auto.h. */
#include "ea_auto.h"

/* ROM 0x006CDE: blank the 0x614000 long block, the 0x62A400 word row and the
 * 0x628400 / 0x624400 row planes, plus four A5 latches. */
static void s_006CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1, d2;

    r->a[7] = sp - 20u;                                /* 0x006CDE movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00614000u;                                  /* 0x006CE2 lea $614000,a0 */
    d0 = set_word(r->d[0], 0x07FFu);                   /* 0x006CE8 move.w #$7ff,d0 */
    d1 = set_word(r->d[1], 0u);                        /* 0x006CEC moveq #0,d1 */
    for (;;) {                                         /* 0x006CEE move.l d1,(a0)+ ; dbra */
        wr32(m, a0, (uint32_t)d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }

    a0 = 0x0062A400u;                                  /* 0x006CF4 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006CFA move.w #$ff,d0 */
    for (;;) {                                         /* 0x006CFE move.w d1,(a0)+ ; dbra */
        wr16(m, a0, d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }

    a0 = 0x00628400u;                                  /* 0x006D04 */
    a1 = 0x00624400u;                                  /* 0x006D0A */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D10 */
    d1 = set_word(d1, 0x0080u);                        /* 0x006D14 move.w #$80,d1 */
    d2 = set_word(r->d[2], 0u);                        /* 0x006D18 move.w #$0,d2 */
    for (;;) {                                         /* 0x006D1C move.w d1,(a0)+ ; d2,(a1)+ ; dbra */
        wr16(m, a0, d1);
        a0 += 2u;
        wr16(m, a1, d2);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    wr16(m, a5 - 0x7F02u, d2);                         /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, d2);                         /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, d2);                         /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, d2);                         /* 0x006D30 */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x006D34 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                 /* 0x006D38 rts */
}

/* ROM 0x006D3A: the same wipe for the 0x616000 block and its row planes. */
static void s_006D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1, d2;

    r->a[7] = sp - 20u;                                /* 0x006D3A movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00616000u;                                  /* 0x006D3E lea $616000,a0 */
    d0 = set_word(r->d[0], 0x07FFu);                   /* 0x006D44 move.w #$7ff,d0 */
    d1 = set_word(r->d[1], 0u);                        /* 0x006D48 moveq #0,d1 */
    for (;;) {                                         /* 0x006D4A move.l d1,(a0)+ ; dbra */
        wr32(m, a0, (uint32_t)d1);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }

    a0 = 0x0062A600u;                                  /* 0x006D50 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D56 move.w #$ff,d0 */
    for (;;) {                                         /* 0x006D5A move.w d1,(a0)+ ; dbra */
        wr16(m, a0, d1);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }

    a0 = 0x00628600u;                                  /* 0x006D60 */
    a1 = 0x00624600u;                                  /* 0x006D66 */
    d0 = set_word(d0, 0x00FFu);                        /* 0x006D6C */
    d1 = set_word(d1, 0x0080u);                        /* 0x006D70 move.w #$80,d1 */
    d2 = set_word(r->d[2], 0u);                        /* 0x006D74 move.w #$0,d2 */
    for (;;) {                                         /* 0x006D78 move.w d1,(a0)+ ; d2,(a1)+ ; dbra */
        wr16(m, a0, d1);
        a0 += 2u;
        wr16(m, a1, d2);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu)
            break;
    }
    wr16(m, a5 - 0x7EFAu, d2);                         /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, d2);                         /* 0x006D84 */
    wr16(m, a5 - 0x7ED2u, d2);                         /* 0x006D88 */
    wr16(m, a5 - 0x7ECEu, d2);                         /* 0x006D8C */

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x006D90 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                 /* 0x006D94 rts */
}

/* ROM 0x006D96: run the six plane clears in order, saving nothing itself. */
static void s_006D96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x00006D9Au);                      /* 0x006D96 jsr $6c0e.w */
    Ea_006C0E(m, r);
    push_long(m, r, 0x00006D9Eu);                      /* 0x006D9A jsr $6c66.w */
    Ea_006C66(m, r);
    push_long(m, r, 0x00006DA2u);                      /* 0x006D9E jsr $6ca2.w */
    Ea_006CA2(m, r);
    push_long(m, r, 0x00006DA6u);                      /* 0x006DA2 jsr $6cde.w */
    s_006CDE(m, r);
    push_long(m, r, 0x00006DAAu);                      /* 0x006DA6 jsr $6d3a.w */
    s_006D3A(m, r);
    push_long(m, r, 0x00006DAEu);                      /* 0x006DAA jsr $6eae.w */
    Ea_006EAE(m, r);
    r->a[7] = sp + 4u;                                 /* 0x006DAE rts */
}

/* ROM 0x0A4F02: the per-frame setup chain, three jsr.l calls. */
static void s_0A4F02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x000A4F08u);                      /* 0x0A4F02 jsr $b58.l */
    Ea_000B58(m, r);
    push_long(m, r, 0x000A4F0Eu);                      /* 0x0A4F08 jsr $4e38.l */
    Ea_004E38(m, r);
    push_long(m, r, 0x000A4F14u);                      /* 0x0A4F0E jsr $6d96.l */
    s_006D96(m, r);
    r->a[7] = sp + 4u;                                 /* 0x0A4F14 rts */
}

int Ea_0A4EE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x000A4EE4u);                      /* 0x0A4EE0 bsr.w $a4f02 */
    s_0A4F02(m, r);

    /* 0x0A4EE4 trap #$5: the task yields until the next frame.  The capture
     * ends at this yield, so the effect ticks and the TRAP #4 command that
     * follow it are outside this translation. */
    r->a[7] = sp;                                      /* no rts: the stack is untouched at the yield */
    r->pc = 0x000A4EE4u;                               /* exit PC: the TRAP #5 itself, not executed here */
    return 0;
}
