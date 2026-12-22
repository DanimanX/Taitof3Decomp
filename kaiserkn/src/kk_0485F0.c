/* ROM 0x0485F0: wall of the stage that breaks (object A2, record A4), object handler: 0x0485F0 swings it after a hit, 0x0486E0 breaks it (next handler 0x0486D8), then draws it (0x048626) */
#include "kk_auto.h"

/* ROM 0x048532: throw the 11 pieces of a broken wall */
static int sKk_048532(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[1] = 0x000483FEu;                                             /* 0x048532 lea.l $483fe(pc), a1 */
    r->a[3] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x048536 movea.w d0, a3 */
    r->d[5] = r->d[1];                                                 /* 0x048538 move.l d1, d5 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                    /* 0x04853A move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x00A0u)); /* 0x04853C..0x048540 subi.w #$a0, d0 ; bmi.b $48548 */
    if ((int16_t)r->d[0] < 0) goto L_048548;
    r->a[1] = 0x00048498u;                                             /* 0x048542 lea.l $48498(pc), a1 */
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x048546 swap d5 */
L_048548:
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[2]);                    /* 0x048548 move.w d2, d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + rd16(m, a5 + 0x616Au))); /* 0x04854A add.w $616a(a5), d6 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);                       /* 0x04854E swap d6 */
    r->d[6] = set_word(r->d[6], 0u);                                   /* 0x048550 clr.w d6 */
    r->d[4] = 0u;                                                      /* 0x048552 moveq #$0, d4 */
    r->d[7] = 7u;                                                      /* 0x048554 moveq #$7, d7 */
    push_long(m, r, 0x0004855Au);                                      /* 0x048556 jsr $4855e(pc) */
    if (Kk_04855E(m, r) < 0) return -1;
    r->d[5] = (r->d[5] >> 16) | (r->d[5] << 16);                       /* 0x04855A swap d5 */
    r->d[7] = 2u;                                                      /* 0x04855C moveq #$2, d7 */
L_04855E:
    r->d[0] = rd32(m, r->a[1]); r->a[1] += 4u;                         /* 0x04855E movem.l (a1)+, d0-d2 */
    r->d[1] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[2] = rd32(m, r->a[1]); r->a[1] += 4u;
    r->d[3] = r->d[5];                                                 /* 0x048562 move.l d5, d3 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1]));                     /* 0x048564 move.w (a1)+, d3 */
    r->a[1] += 2u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->a[3])); /* 0x048566 add.w a3, d3 */
    r->d[2] += r->d[6];                                                /* 0x048568 add.l d6, d2 */
    push_long(m, r, 0x0004856Eu);                                      /* 0x04856A jsr $4d1ce(pc) */
    r->pc = 0x0004D1CEu;
    if (Kk_04D1CE(m, r) < 0) return -1;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x04856E dbra d7, $4855e */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_04855E;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x048572 rts  */
    return 0;
}
/* ROM 0x096D0A: sound command (word in the stack), only when the sound is on: 0x096D1A */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x096D18 rts  */
    return 0;
}

int Kk_0485F0(const f3mem_t *m, f3regs_t *r)
{

    r->a[4] = rd32(m, r->a[2] - 0x8u);                                 /* 0x0485F0 movea.l -$8(a2), a4 */
    if (rd8(m, r->a[2]) == 0u) goto L_048616;                          /* 0x0485F4..0x0485F6 tst.b (a2) ; beq.b $48616 */
    if (rd8(m, r->a[2] + 0x1u) == 0u) goto L_0486E0;                   /* 0x0485F8..0x0485FC tst.b $1(a2) ; beq.w $486e0 */
    push_word(m, r, 0x01EDu);                                          /* 0x048600 move.w #$1ed, -(a7) */
    push_long(m, r, 0x0004860Au);                                      /* 0x048604 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x04860A addq.l #$2, a7 */
    wr8(m, r->a[2], 0u);                                               /* 0x04860C sf.b (a2) */
    wr16(m, r->a[2] + 0x4u, 0x0006u);                                  /* 0x04860E move.w #$6, $4(a2) */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_048626(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x048614 bra.b $48626 */
L_048616:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x4u));              /* 0x048616..0x04861A move.w $4(a2), d0 ; beq.b $48626 */
    if ((uint16_t)r->d[0] == 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_048626(m, r) < 0) return -1; r->pc = ret; return 0; }
    if ((int16_t)r->d[0] >= 0) goto L_048620;                          /* 0x04861C bpl.b $48620 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0001u)); /* 0x04861E addq.w #$1, d0 */
L_048620:
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x048620 neg.w d0 */
    wr16(m, r->a[2] + 0x4u, (uint16_t)r->d[0]);                        /* 0x048622 move.w d0, $4(a2) */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_048626(m, r) < 0) return -1; r->pc = ret; return 0; } /* goes on at 0x048626 */
L_0486E0:
    wr32(m, r->a[2] - 0xCu, 0x000486D8u);                              /* 0x0486E0 move.l #$486d8, -$c(a2) */
    wr16(m, r->a[2] + 0x2u, 0x0001u);                                  /* 0x0486E8 move.w #$1, $2(a2) */
    push_long(m, r, 0x000486F2u);                                      /* 0x0486EE jsr $483b8(pc) */
    r->pc = 0x000483B8u;
    if (Kk_0483B8(m, r) < 0) return -1;
    push_long(m, r, 0x000486F6u);                                      /* 0x0486F2 jsr $48626(pc) */
    if (Kk_048626(m, r) < 0) return -1;
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0008u)); /* 0x0486F6 addq.w #$8, d2 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x14u));             /* 0x0486F8 move.w $14(a4), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0xCu));              /* 0x0486FC move.w $c(a4), d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x048700 swap d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x10u));             /* 0x048702 move.w $10(a4), d1 */
    { const uint32_t ret = rd32(m, r->a[7]); if (sKk_048532(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x048706 bra.w $48532 */
}
