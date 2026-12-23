/* ROM 0x00DE50: fighter state handler (A2 = fighter, A4 = its animation script): thrown down on the floor (speeds set by 0x00DE1A / 0x00DE34): dust and shake, one bounce, then action 0x1B.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x096D0A: play sound: nothing while the sound is off (gate), else 0x096D1A */
static int sub_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D0A tst.b $1398(a5) ; 0x096D0E bmi.b $96d1a */
    if ((rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D10 btst.b #$6, $3156(a5) ; 0x096D16 bne.b $96d1a */
    r->pc = rd32(m, r->a[7]);                                        /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x04D7D6: shock on the floor of kind D0 at x = D1: sound 0x1ED, then 0x04D7E2 */
static int sub_04D7D6(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x1EDu);                                         /* 0x04D7D6 move.w #$1ed, -(a7) */
    CALL(sub_096D0A, 0x096D0Au, 0x04D7E0u);                           /* 0x04D7DA jsr $96d0a.l */
    r->a[7] += 2u;                                                   /* 0x04D7E0 addq.l #$2, a7 */
    r->pc = 0x04D7E2u; return Kk_04D7E2(m, r);
}

/* 0x00E678: voice of the last hit (table 0x00E6F4) when the energy A2+0x60 is negative */
static int sub_00E678(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00E6C2;       /* 0x00E678 tst.w $60(a2) ; 0x00E67C bpl.b $e6c2 */
    r->a[0] = 0x00E6F4u;                                             /* 0x00E67E lea.l $e6f4(pc), a0 */
    r->pc = 0x00E6A0u; return Kk_00E6A0(m, r);                       /* 0x00E682 bra.b $e6a0 */
L_00E6C2:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00E6C2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00DE50(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00DE64u && r->pc != 0x00DEFCu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00DE64u: goto L_00DE64;
    case 0x00DEFCu: goto L_00DEFC;
    default: break;
    }
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00DE50 bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00DE66;              /* 0x00DE56 tst.b $3c25(a5) ; 0x00DE5A beq.b $de66 */
    push_word(m, r, 1u);                                             /* 0x00DE5C move.w #$1, -(a7) */
    push_long(m, r, 0x00DE64u);                                      /* 0x00DE60 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00DE64:
    r->a[7] += 2u;                                                   /* 0x00DE64 addq.l #$2, a7 */
L_00DE66:
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00DE96;       /* 0x00DE66 tst.w $60(a2) ; 0x00DE6A bpl.b $de96 */
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_00DE8C;              /* 0x00DE6C tst.b $139a(a5) ; 0x00DE70 bne.b $de8c */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x00DE72 move.w #$1e, $64(a2) */
    wr16(m, rd32(m, r->a[2] + 0x6Cu) + 0x64u, 0x1Eu);                /* 0x00DE78 move.w #$1e, ([$6c, a2], $64) */
    r->a[0] = rd32(m, rd32(m, r->a[2] + 0x6Cu) + 0xAAu);             /* 0x00DE82 movea.l ([$6c, a2], $aa), a0 */
    wr16(m, r->a[0], 0u);                                            /* 0x00DE8A clr.w (a0) */
L_00DE8C:
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00DE8C st.b $139a(a5) */
    wr16(m, r->a[5] + 0x13A8u, 0x200u);                              /* 0x00DE90 move.w #$200, $13a8(a5) */
L_00DE96:
    wr32(m, r->a[2] + 0x7Cu, 0u);                                    /* 0x00DE96 clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                    /* 0x00DE9A clr.l $80(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00DE9E clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00DEA2 move.w $20(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xB6u, 0u);                                    /* 0x00DEA8 clr.w $b6(a2) */
    r->d[7] = 0u;                                                    /* 0x00DEAC moveq #$0, d7 */
    if ((rd8(m, r->a[2] + 0x84u) & 1u) != 0u) goto L_00DEBE;         /* 0x00DEAE btst.b #$0, $84(a2) ; 0x00DEB4 bne.b $debe */
    wr32(m, r->a[2] + 0x34u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x34u)); /* 0x00DEB6 neg.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x38u)); /* 0x00DEBA neg.l $38(a2) */
L_00DEBE:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00DEFE;          /* 0x00DEBE tst.l $8(a2) ; 0x00DEC2 ble.b $defe */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_00DEF8;              /* 0x00DEC4 tst.b $139a(a5) ; 0x00DEC8 beq.b $def8 */
    if (rd16(m, rd32(m, r->a[2] + 0x6Cu) + 0x56u) == 8u) goto L_00DEE8; /* 0x00DECA cmpi.w #$8, ([$6c, a2], $56) ; 0x00DED4 beq.b $dee8 */
    if ((uint16_t)r->d[7] != 0u) goto L_00DEF8;                      /* 0x00DED6 tst.w d7 ; 0x00DED8 bne.b $def8 */
    if (rd16(m, r->a[2] + 0x62u) != 6u) goto L_00DEF8;               /* 0x00DEDA cmpi.w #$6, $62(a2) ; 0x00DEE0 bne.b $def8 */
    CALL(sub_00E678, 0x00E678u, 0x00DEE6u);                           /* 0x00DEE2 jsr $e678(pc) */
    goto L_00DEF8;                                                   /* 0x00DEE6 bra.b $def8 */
L_00DEE8:
    if ((uint16_t)r->d[7] == 0u) goto L_00DEF8;                      /* 0x00DEE8 tst.w d7 ; 0x00DEEA beq.b $def8 */
    if (rd16(m, r->a[2] + 0x62u) != 4u) goto L_00DEF8;               /* 0x00DEEC cmpi.w #$4, $62(a2) ; 0x00DEF2 bne.b $def8 */
    CALL(sub_00E678, 0x00E678u, 0x00DEF8u);                           /* 0x00DEF4 jsr $e678(pc) */
L_00DEF8:
    CALL(Kk_0066DE, 0x0066DEu, 0x00DEFCu);                           /* 0x00DEF8 jsr $66de.w */
L_00DEFC:
    goto L_00DEBE;                                                   /* 0x00DEFC bra.b $debe */
L_00DEFE:
    if ((uint16_t)r->d[7] != 0u) goto L_00DF5C;                      /* 0x00DEFE tst.w d7 ; 0x00DF00 bne.b $df5c */
    CALL(Kk_00E690, 0x00E690u, 0x00DF06u);                           /* 0x00DF02 jsr $e690(pc) */
    wr32(m, r->a[2] + 0x3Cu, 0x38000u);                              /* 0x00DF06 move.l #$38000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFD000u);                           /* 0x00DF0E move.l #$ffffd000, $40(a2) */
    wr16(m, r->a[5] + 0x6166u, 0x10u);                               /* 0x00DF16 move.w #$10, $6166(a5) */
    r->d[0] = 0u;                                                    /* 0x00DF1C moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 4u));              /* 0x00DF1E move.w $4(a2), d1 */
    CALL(sub_04D7D6, 0x04D7D6u, 0x00DF28u);                           /* 0x00DF22 jsr $4d7d6.l */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0x84u))); /* 0x00DF28 move.b $84(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x00DF2C andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00DF30 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x14u));           /* 0x00DF32 move.w $14(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 6u));           /* 0x00DF36 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x10u));        /* 0x00DF38 addi.w #$10, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 4u));              /* 0x00DF3C move.w $4(a2), d2 */
    r->d[3] = 0u;                                                    /* 0x00DF40 moveq #$0, d3 */
    CALL(Kk_03D3EE, 0x03D3EEu, 0x00DF48u);                           /* 0x00DF42 jsr $3d3ee.l */
    r->d[7] = 0xFFFFFFFFu;                                           /* 0x00DF48 moveq #$ff, d7 */
    wr16(m, r->a[2] + 8u, 1u);                                       /* 0x00DF4A move.w #$1, $8(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00DF50 clr.w $62(a2) */
    r->a[4] = r->a[4] + 0x10u;                                       /* 0x00DF54 lea.l $10(a4), a4 */
    goto L_00DEBE;                                                   /* 0x00DF58 bra.w $debe */
L_00DF5C:
    r->d[0] = set_word(r->d[0], 0x1Bu);                              /* 0x00DF5C move.w #$1b, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00DF60 bra.w $cd80 */
}
