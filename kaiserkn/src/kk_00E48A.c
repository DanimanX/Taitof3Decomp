/* ROM 0x00E48A, 0x00E53E: fighter state handler (A2 = fighter, A4 = its animation script): drawn to the opponent's x, then lifted while swinging on a sine (A2+0xC4 = angle), then action 0x29.
 * ROM 0x00E53E: Ghidra's separate entry inside this routine.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x000DCE: cosine of the angle D0.b, from the sine table 0x000DF6 */
static int sub_000DCE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] + 0xC0u));         /* 0x000DCE addi.b #$c0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x000DD2 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x000DF6u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x000DD6 move.w $df6(tab, d0.w * 2), d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x000DDC rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00E48A(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00E508u && r->pc != 0x00E59Cu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {
    case 0x00E546u: goto L_00E546;
    case 0x00E540u: goto L_00E540;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00E508u: goto L_00E508;
    case 0x00E59Cu: goto L_00E59C;
    default: break;
    }
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00E48A bclr.b #$7, $3(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00E4AA;       /* 0x00E490 tst.w $60(a2) ; 0x00E494 bpl.b $e4aa */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00E496 st.b $139a(a5) */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x00E49A move.w #$1e, $64(a2) */
    wr16(m, rd32(m, r->a[2] + 0x6Cu) + 0x64u, 0x1Eu);                /* 0x00E4A0 move.w #$1e, ([$6c, a2], $64) */
L_00E4AA:
    CALL(Kk_007C74, 0x007C74u, 0x00E4AEu);                           /* 0x00E4AA jsr $7c74.w */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                    /* 0x00E4AE clr.w $1e(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00E4B2 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00E4B6 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00E4BA clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00E4BE clr.l $40(a2) */
    r->a[3] = r->a[4];                                               /* 0x00E4C2 movea.l a4, a3 */
    r->d[7] = rd32(m, rd32(m, r->a[2] + 0x6Cu) + 4u);                /* 0x00E4C4 move.l ([$6c, a2], $4), d7 */
    r->d[0] = r->d[7];                                               /* 0x00E4CC move.l d7, d0 */
    r->d[0] -= rd32(m, r->a[2] + 4u);                                /* 0x00E4CE sub.l $4(a2), d0 */
    if (r->d[0] == 0u) goto L_00E4E8;                                /* 0x00E4D2 beq.b $e4e8 */
    if ((int32_t)r->d[0] < 0) goto L_00E4E0;                         /* 0x00E4D4 bmi.b $e4e0 */
    wr32(m, r->a[2] + 0x34u, 0x50000u);                              /* 0x00E4D6 move.l #$50000, $34(a2) */
    goto L_00E4E8;                                                   /* 0x00E4DE bra.b $e4e8 */
L_00E4E0:
    wr32(m, r->a[2] + 0x34u, 0xFFFB0000u);                           /* 0x00E4E0 move.l #$fffb0000, $34(a2) */
L_00E4E8:
    if ((int32_t)rd32(m, r->a[2] + 0x34u) < 0) goto L_00E4F8;        /* 0x00E4E8 tst.l $34(a2) ; 0x00E4EC bmi.b $e4f8 */
    r->d[0] = r->d[7];                                               /* 0x00E4EE move.l d7, d0 */
    r->d[0] -= rd32(m, r->a[2] + 4u);                                /* 0x00E4F0 sub.l $4(a2), d0 */
    if ((int32_t)(r->d[0] + rd32(m, r->a[2] + 4u)) <= (int32_t)rd32(m, r->a[2] + 4u)) goto L_00E50E; /* 0x00E4F4 ble.b $e50e */
    goto L_00E500;                                                   /* 0x00E4F6 bra.b $e500 */
L_00E4F8:
    r->d[0] = r->d[7];                                               /* 0x00E4F8 move.l d7, d0 */
    r->d[0] -= rd32(m, r->a[2] + 4u);                                /* 0x00E4FA sub.l $4(a2), d0 */
    if ((int32_t)r->d[0] >= 0) goto L_00E50E;                        /* 0x00E4FE bpl.b $e50e */
L_00E500:
    push_long(m, r, r->a[3]);                                        /* 0x00E500 movem.l a3, -(a7) */
    CALL(Kk_0066DE, 0x0066DEu, 0x00E508u);                           /* 0x00E504 jsr $66de.w */
L_00E508:
    r->a[3] = rd32(m, r->a[7]);                                      /* 0x00E508 movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_00E4E8;                                                   /* 0x00E50C bra.b $e4e8 */
L_00E50E:
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x00E50E clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00E512 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x30000u);                              /* 0x00E516 move.l #$30000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x00E51E clr.l $40(a2) */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[2] + 4u));              /* 0x00E522 move.w $4(a2), d6 */
    r->d[7] = set_word(r->d[7], 0x1Eu);                              /* 0x00E526 move.w #$1e, d7 */
    wr16(m, r->a[2] + 0xC4u, 0x40u);                                 /* 0x00E52A move.w #$40, $c4(a2) */
    wr32(m, r->a[5] + 0x615Au, 0x10u);                               /* 0x00E530 move.l #$10, $615a(a5) */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_00E546;          /* 0x00E538 btst.b #$0, $c(a2) ; 0x00E53E beq.b $e546 */
L_00E540:
    wr16(m, r->a[2] + 0xC4u, 0xC0u);                                 /* 0x00E540 move.w #$c0, $c4(a2) */
L_00E546:
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_00E554;          /* 0x00E546 btst.b #$0, $c(a2) ; 0x00E54C beq.b $e554 */
    wr16(m, r->a[2] + 0xC4u, rd16(m, r->a[2] + 0xC4u) + 8u);         /* 0x00E54E addq.w #$8, $c4(a2) */
    goto L_00E558;                                                   /* 0x00E552 bra.b $e558 */
L_00E554:
    wr16(m, r->a[2] + 0xC4u, rd16(m, r->a[2] + 0xC4u) - 8u);         /* 0x00E554 subq.w #$8, $c4(a2) */
L_00E558:
    wr16(m, r->a[2] + 0xC4u, rd16(m, r->a[2] + 0xC4u) & 0xFFu);      /* 0x00E558 andi.w #$ff, $c4(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0xC4u));           /* 0x00E55E move.w $c4(a2), d0 */
    CALL(sub_000DCE, 0x000DCEu, 0x00E566u);                           /* 0x00E562 jsr $dce.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 8));  /* 0x00E566 asr.w #$8, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 2));  /* 0x00E568 asr.w #$2, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x00E56A move.w d0, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[6]));      /* 0x00E56C add.w d6, d0 */
    wr16(m, r->a[2] + 4u, (uint16_t)r->d[0]);                        /* 0x00E56E move.w d0, $4(a2) */
    if ((int16_t)rd16(m, r->a[2] + 8u) < 0x90) goto L_00E57E;        /* 0x00E572 cmpi.w #$90, $8(a2) ; 0x00E578 blt.b $e57e */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x00E57A clr.l $3c(a2) */
L_00E57E:
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_00E58C;          /* 0x00E57E btst.b #$0, $c(a2) ; 0x00E584 beq.b $e58c */
    if ((int16_t)r->d[1] < 0) goto L_00E590;                         /* 0x00E586 tst.w d1 ; 0x00E588 bmi.b $e590 */
    goto L_00E594;                                                   /* 0x00E58A bra.b $e594 */
L_00E58C:
    if ((int16_t)r->d[1] >= 0) goto L_00E594;                        /* 0x00E58C tst.w d1 ; 0x00E58E bpl.b $e594 */
L_00E590:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x00E590 subq.w #$1, d7 */
    if ((int16_t)r->d[7] < 0) goto L_00E5A2;                         /* 0x00E592 bmi.b $e5a2 */
L_00E594:
    push_long(m, r, r->a[3]);                                        /* 0x00E594 movem.l d6/a3, -(a7) */
    push_long(m, r, r->d[6]);
    CALL(Kk_0066DE, 0x0066DEu, 0x00E59Cu);                           /* 0x00E598 jsr $66de.w */
L_00E59C:
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x00E59C movem.l (a7)+, d6/a3 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    goto L_00E546;                                                   /* 0x00E5A0 bra.b $e546 */
L_00E5A2:
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00E5A2 move.w $20(a2), $1e(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) < 0) goto L_00E5BE;        /* 0x00E5A8 tst.w $60(a2) ; 0x00E5AC bmi.b $e5be */
    CALL(Kk_00E66C, 0x00E66Cu, 0x00E5B2u);                           /* 0x00E5AE jsr $e66c(pc) */
    r->d[0] = set_word(r->d[0], 0x29u);                              /* 0x00E5B2 move.w #$29, d0 */
    wr16(m, r->a[2] + 0x1Au, (uint16_t)r->d[0]);                     /* 0x00E5B6 move.w d0, $1a(a2) */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00E5BA bra.w $cd80 */
L_00E5BE:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x40u);              /* 0x00E5BE bset.b #$6, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x29u);                              /* 0x00E5C4 move.w #$29, d0 */
    wr16(m, r->a[2] + 0x1Au, (uint16_t)r->d[0]);                     /* 0x00E5C8 move.w d0, $1a(a2) */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00E5CC bra.w $cd80 */
}
