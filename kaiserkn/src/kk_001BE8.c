/* ROM 0x001BE8: debug menu: A0 (popped return address) = item count, then per item a text and a handler; up/down choose, button 4 jumps to the handler. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x001FD2: clear D1 text lines of D0 columns that end at A0, from the bottom up */
static int sub_001FD2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[7]);                              /* 0x001FD2 move.w d7, -(a7) */
    r->d[7] = set_word(r->d[7], 0u);                                 /* 0x001FD4 clr.w d7 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001FD6 subq.w #$1, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FD8 subq.w #$1, d1 */
L_001FDA:
    push_long(m, r, r->a[0]);                                        /* 0x001FDA move.l a0, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                              /* 0x001FDC move.w d0, -(a7) */
L_001FDE:
    r->a[0] -= 2u;                                                   /* 0x001FDE move.w d7, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[7]);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001FE0 dbra d0, $1fde */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_001FDE;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));                   /* 0x001FE4 move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x001FE6 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[0] = r->a[0] - 0x80u;                                       /* 0x001FE8 lea.l -$80(a0), a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FEC dbra d1, $1fda */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_001FDA;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                   /* 0x001FF0 move.w (a7)+, d7 */
    r->a[7] += 2u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x001FF2 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x001C7E: print the texts of the menu A0 upwards */
static int sub_001C7E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[0]);                                        /* 0x001C7E move.l a0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x001C80 move.w (a0)+, d0 */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001C82 subq.w #$1, d0 */
    r->a[1] = 0x61CC48u;                                             /* 0x001C84 lea.l $61cc48.l, a1 */
L_001C8A:
    r->d[1] = set_word(r->d[1], 0x8500u);                            /* 0x001C8A move.w #$8500, d1 */
    push_long(m, r, r->a[1]);                                        /* 0x001C8E move.l a1, -(a7) */
    r->a[1] -= 2u;                                                   /* 0x001C90 move.w d1, -(a1) */
    wr16(m, r->a[1], (uint16_t)r->d[1]);
L_001C92:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0])));         /* 0x001C92 move.b (a0)+, d1 */
    r->a[0] += 1u;
    if ((uint8_t)r->d[1] == 0u) goto L_001C9A;                       /* 0x001C94 beq.b $1c9a */
    r->a[1] -= 2u;                                                   /* 0x001C96 move.w d1, -(a1) */
    wr16(m, r->a[1], (uint16_t)r->d[1]);
    goto L_001C92;                                                   /* 0x001C98 bra.b $1c92 */
L_001C9A:
    r->d[1] = r->a[0];                                               /* 0x001C9A move.l a0, d1 */
    r->d[1] += 5u;                                                   /* 0x001C9C addq.l #$5, d1 */
    r->d[1] = r->d[1] & ~0x1u;                                       /* 0x001C9E bclr.b #$0, d1 */
    r->a[0] = r->d[1];                                               /* 0x001CA2 movea.l d1, a0 */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x001CA4 movea.l (a7)+, a1 */
    r->a[7] += 4u;
    r->a[1] -= 0x80u;                                                /* 0x001CA6 suba.w #$80, a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001CAA dbra d0, $1c8a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_001C8A;
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x001CAE movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x001CB0 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x001CB2: blinking mark beside line D7, highlight its text */
static int sub_001CB2(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                  /* 0x001CB2 move.w d7, d0 */
    r->d[0] = (uint16_t)r->d[0] * 0x80u;                             /* 0x001CB4 mulu.w #$80, d0 */
    r->a[1] = 0x61CC48u;                                             /* 0x001CB8 lea.l $61cc48.l, a1 */
    r->a[1] -= r->d[0];                                              /* 0x001CBE suba.l d0, a1 */
    r->d[0] = set_word(r->d[0], 0x893Eu);                            /* 0x001CC0 move.w #$893e, d0 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 1u));           /* 0x001CC4 addq.w #$1, d5 */
    if ((r->d[5] & 8u) == 0u) goto L_001CCE;                         /* 0x001CC6 btst.b #$3, d5 ; 0x001CCA beq.b $1cce */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x001CCC clr.w d0 */
L_001CCE:
    r->a[1] -= 2u;                                                   /* 0x001CCE move.w d0, -(a1) */
    wr16(m, r->a[1], (uint16_t)r->d[0]);
L_001CD0:
    r->a[1] -= 2u;                                                   /* 0x001CD0 tst.w -(a1) */
    if (rd16(m, r->a[1]) == 0u) goto L_001CDA;                       /* 0x001CD2 beq.b $1cda */
    wr16(m, r->a[1], rd16(m, r->a[1]) | 0x200u);                     /* 0x001CD4 ori.w #$200, (a1) */
    goto L_001CD0;                                                   /* 0x001CD8 bra.b $1cd0 */
L_001CDA:
    r->pc = rd32(m, r->a[7]);                                        /* 0x001CDA rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x001CDC: D0 = joystick 1 when it changed or repeats (after 0x19 frames), else -1 */
static int sub_001CDC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[5] + 0x138Au))); /* 0x001CDC move.b $138a(a5), d0 */
    if ((uint8_t)r->d[0] == (uint8_t)r->d[6]) goto L_001CEA;         /* 0x001CE0 cmp.b d6, d0 ; 0x001CE2 beq.b $1cea */
    r->d[6] = set_byte(r->d[6], (uint8_t)r->d[0]);                   /* 0x001CE4 move.b d0, d6 */
L_001CE6:
    r->d[4] = set_word(r->d[4], 0u);                                 /* 0x001CE6 clr.w d4 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001CE8 rts */
    r->a[7] += 4u;
    return 0;
L_001CEA:
    if ((uint8_t)r->d[0] == 0xFFu) goto L_001CE6;                    /* 0x001CEA cmpi.b #$ff, d0 ; 0x001CEE beq.b $1ce6 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 1u));           /* 0x001CF0 addq.w #$1, d4 */
    if ((uint16_t)r->d[4] < 0x19u) goto L_001D00;                    /* 0x001CF2 cmpi.w #$19, d4 ; 0x001CF6 bcs.b $1d00 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);                  /* 0x001CF8 move.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 1u));           /* 0x001CFA andi.w #$1, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_001D02;                      /* 0x001CFE beq.b $1d02 */
L_001D00:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x001D00 moveq #$ff, d0 */
L_001D02:
    r->pc = rd32(m, r->a[7]);                                        /* 0x001D02 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_001BE8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x001C06u: goto L_001C06;          /* resumed after a call */
    default: break;
    }
    wr32(m, r->a[5] - 0x7EACu, 0u);                                  /* 0x001BE8 clr.l -$7eac(a5) */
    push_word(m, r, 0x1Cu);                                          /* 0x001BEC move.w #$1c, -(a7) */
    CALL(Kk_096D1A, 0x096D1Au, 0x001BF6u);                           /* 0x001BF0 jsr $96d1a.l */
    r->a[7] += 2u;                                                   /* 0x001BF6 addq.l #$2, a7 */
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x001BF8 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], 0u);                                 /* 0x001BFA clr.w d7 */
    r->d[4] = set_word(r->d[4], 0u);                                 /* 0x001BFC clr.w d4 */
L_001BFE:
    CALL(sub_001C7E, 0x001C7Eu, 0x001C02u);                           /* 0x001BFE bsr.w $1c7e.l */
L_001C02:
    push_long(m, r, 0x001C06u);                                      /* 0x001C02 jsr $1bdc(pc) */
    r->pc = 0x001BDCu;
    return 0;
L_001C06:
    push_long(m, r, r->a[0]);                                        /* 0x001C06 move.l a0, -(a7) */
    CALL(Kk_0008C0, 0x0008C0u, 0x001C0Eu);                           /* 0x001C08 jsr $8c0.l */
    r->a[0] = rd32(m, r->a[7]);                                      /* 0x001C0E movea.l (a7)+, a0 */
    r->a[7] += 4u;
    CALL(sub_001CB2, 0x001CB2u, 0x001C14u);                           /* 0x001C10 bsr.w $1cb2.l */
    CALL(sub_001CDC, 0x001CDCu, 0x001C18u);                           /* 0x001C14 bsr.w $1cdc.l */
    if ((r->d[0] & 0x10u) == 0u) goto L_001C4A;                      /* 0x001C18 btst.b #$4, d0 ; 0x001C1C beq.b $1c4a */
    if ((r->d[0] & 1u) == 0u) goto L_001C2C;                         /* 0x001C1E btst.b #$0, d0 ; 0x001C22 beq.b $1c2c */
    if ((r->d[0] & 2u) == 0u) goto L_001C3A;                         /* 0x001C24 btst.b #$1, d0 ; 0x001C28 beq.b $1c3a */
    goto L_001C02;                                                   /* 0x001C2A bra.b $1c02 */
L_001C2C:
    if ((uint16_t)r->d[7] == 0u) goto L_001C34;                      /* 0x001C2C tst.w d7 ; 0x001C2E beq.b $1c34 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x001C30 subq.w #$1, d7 */
    goto L_001BFE;                                                   /* 0x001C32 bra.b $1bfe */
L_001C34:
    r->d[7] = set_word(r->d[7], rd16(m, r->a[0]));                   /* 0x001C34 move.w (a0), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x001C36 subq.w #$1, d7 */
    goto L_001BFE;                                                   /* 0x001C38 bra.b $1bfe */
L_001C3A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x001C3A move.w (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x001C3C subq.w #$1, d0 */
    if ((uint16_t)r->d[7] >= (uint16_t)r->d[0]) goto L_001C46;       /* 0x001C3E cmp.w d0, d7 ; 0x001C40 bcc.b $1c46 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));           /* 0x001C42 addq.w #$1, d7 */
    goto L_001BFE;                                                   /* 0x001C44 bra.b $1bfe */
L_001C46:
    r->d[7] = set_word(r->d[7], 0u);                                 /* 0x001C46 clr.w d7 */
    goto L_001BFE;                                                   /* 0x001C48 bra.b $1bfe */
L_001C4A:
    r->d[0] = 0x19u;                                                 /* 0x001C4A moveq #$19, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                   /* 0x001C4C move.w (a0)+, d1 */
    r->a[0] += 2u;
    r->a[1] = r->a[0];                                               /* 0x001C4E movea.l a0, a1 */
    r->a[0] = 0x61CC48u;                                             /* 0x001C50 lea.l $61cc48.l, a0 */
    CALL(sub_001FD2, 0x001FD2u, 0x001C5Cu);                           /* 0x001C56 jsr $1fd2.l */
L_001C5C:
    r->a[1] += 1u;                                                   /* 0x001C5C tst.b (a1)+ */
    if (rd8(m, r->a[1] - 1u) != 0u) goto L_001C5C;                   /* 0x001C5E bne.b $1c5c */
    r->d[1] = r->a[1];                                               /* 0x001C60 move.l a1, d1 */
    r->d[1] += 5u;                                                   /* 0x001C62 addq.l #$5, d1 */
    r->d[1] = r->d[1] & ~0x1u;                                       /* 0x001C64 bclr.b #$0, d1 */
    r->a[1] = r->d[1];                                               /* 0x001C68 movea.l d1, a1 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x001C6A dbra d7, $1c5c */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_001C5C;
    r->a[1] = rd32(m, r->a[1] - 4u);                                 /* 0x001C6E movea.l -(a1), a1 */
    push_word(m, r, 0x1Cu);                                          /* 0x001C70 move.w #$1c, -(a7) */
    CALL(Kk_096D1A, 0x096D1Au, 0x001C7Au);                           /* 0x001C74 jsr $96d1a.l */
    r->a[7] += 2u;                                                   /* 0x001C7A addq.l #$2, a7 */
    r->pc = r->a[1];                                                 /* 0x001C7C jmp (a1) */
    return 0;
}
