/* ROM 0x015B12: check charge inputs via 0x007864 and Kk_00786A, else play sounds 0xAE and 0x29, pick move 0x27 (0x015E86 if dist > 0x58) or 0x1D (0x015E06 if dist <= 0x58), and exit to 0x0153A4. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t d, uint8_t v) { return (d & 0xFFFFFF00u) | v; }

/* ROM 0x007864: check down-up charge input in fighter A2 input history buffer (A2+0x70). */
static int sKk_007864(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 1u;                                                  /* 0x007864 moveq #$1,d1 */
    r->d[2] = 0u;                                                  /* 0x007866 moveq #$0,d2 */
    if ((rd8(m, r->a[2] + 2u) & 0x80u) != 0u) goto no;             /* 0x007882..0x007888 btst.b #$7,$2(a2) ; bne.b $78bc */
    r->d[4] = set_word(r->d[4], 7u);                               /* 0x00788A move.w #$7,d4 */
    r->a[0] = rd32(m, r->a[2] + 0x70u);                            /* 0x00788E movea.l $70(a2),a0 */
    for (;;) {
        r->d[3] = set_byte(r->d[3], (uint8_t)~rd8(m, r->a[0]));    /* 0x007892..0x007894 move.b (a0),d3 ; not.b d3 */
        if ((r->d[3] & 1u) != 0u) break;                           /* 0x007896..0x007898 btst.l d2,d3 ; bne.b $78a2 */
        r->a[0] += 1u;                                             /* 0x00789A addq.w #$1,a0 */
        r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));     /* 0x00789C dbra d4,$7892 */
        if ((uint16_t)r->d[4] == 0xFFFFu) goto no;                 /* 0x0078A0 bra.b $78bc */
    }
    r->a[0] += 0x0Au;                                              /* 0x0078A2 adda.w #$a,a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x0Au));      /* 0x0078A6 subi.w #$a,d0 */
    do {
        r->d[3] = set_byte(r->d[3], (uint8_t)~rd8(m, r->a[0]));    /* 0x0078AA..0x0078AC move.b (a0),d3 ; not.b d3 */
        if ((r->d[3] & 2u) == 0u) goto no;                         /* 0x0078AE..0x0078B0 btst.l d1,d3 ; beq.b $78bc */
        r->a[0] += 1u;                                             /* 0x0078B2 addq.w #$1,a0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));     /* 0x0078B4 dbra d0,$78aa */
    } while ((uint16_t)r->d[0] != 0xFFFFu);
    r->d[0] = 1u;                                                  /* 0x0078B8 moveq #$1,d0 */
    r->a[7] += 4u;                                                 /* 0x0078BA rts */
    return 0;
no:
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x0078BC moveq #$ff,d0 */
    r->a[7] += 4u;                                                 /* 0x0078BE rts */
    return 0;
}

/* ROM 0x015E06: run airborne/ascending attack loop for anim A2+0x5A with Y velocity D7, exiting to 0x0153A4. */
static int sKk_015E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    const int resume = r->pc == 0x015E42u || r->pc == 0x015E7Cu;
    if (r->pc == 0x015E7Cu) goto update;                            /* 0x015E7C bra.b $15e42 */
    if (resume) goto update;
    push_long(m, r, 0x00015E0Au);                                  /* 0x015E06 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 8u, 1u);                                          /* 0x015E0A move.w #$1,$8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x015E10 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x015E14 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                  /* 0x015E18 move.l d7,$3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                              /* 0x015E1C move.l #$ffffc000,$40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x015E24 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x015E2A move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x015E30 move.w #$30,$a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x015E36 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x015E3A clr.w $54(a2) */

    push_long(m, r, 0x00015E42u);                                  /* 0x015E3E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    for (;;) {
    update:
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x015E42..0x015E46 tst.w $5e(a2) ; bne.b $15e7e */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x015E7E clr.w $5e(a2) */
            r->pc = 0x0153A4u;
            return 0;                                              /* 0x015E82 bra.w $153a4 (dispatcher, stack untouched) */
        }
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x015E48..0x015E4C tst.l $8(a2) ; bgt.b $15e78 */
            r->a[4] += 0x10u;                                          /* 0x015E4E */
            wr16(m, a2 + 0x62u, 0u);                                   /* 0x015E52 */
            wr32(m, a2 + 0x34u, 0u);                                   /* 0x015E56 */
            wr32(m, a2 + 0x3Cu, 0u);                                   /* 0x015E5A */
            wr32(m, a2 + 0x40u, 0u);                                   /* 0x015E5E */
            wr16(m, a2 + 0xA8u, 0u);                                   /* 0x015E62 */
            push_long(m, r, r->d[0]);                                  /* 0x015E66 */
            r->d[0] = set_word(r->d[0], 0x0096u);                      /* 0x015E6A */
            push_long(m, r, 0x00015E74u);                              /* 0x015E6E */
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                                /* 0x015E74 */
            r->a[7] += 4u;
        }
        push_long(m, r, 0x00015E7Cu);                              /* 0x015E78 jsr $66de.w */
        if (resume) { r->pc = 0x0066DEu; return 0; }
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* the task waits inside 0x0066DE */
    }
}

/* ROM 0x015E86: run lunging dash attack loop for anim A2+0x5A, exiting to 0x0153A4. */
static int sKk_015E86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x015F04u) goto resume;

    push_long(m, r, 0x00015E8Au);                                  /* 0x015E86 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0x00030000u);                              /* 0x015E8A move.l #$30000,$34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                              /* 0x015E92 move.l #$ffffe000,$38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x015E9A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x015E9E clr.l $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x015EA2 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x015EA8 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x015EAE move.w #$30,$a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x015EB4 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x015EB8 clr.w $54(a2) */

    push_long(m, r, 0x00015EC0u);                                  /* 0x015EBC jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x015EC0..0x015EC6 btst.b #$0,$c(a2) ; beq.b $15ed0 */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x015EC8 neg.l $34(a2) */
        wr32(m, a2 + 0x38u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x38u))); /* 0x015ECC neg.l $38(a2) */
    }

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x015ED0..0x015ED4 tst.w $5e(a2) ; bne.b $15f06 */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x015F06 clr.w $5e(a2) */
            { r->pc = 0x0153A4u; return 0; }                                              /* 0x015F0A bra.w $153a4 (dispatcher, stack untouched) */
        }
        if (rd32(m, a2 + 0x34u) != 0u && rd8(m, r->a[4] + 6u) != 0u) { /* 0x015ED6..0x015EE0 */
            wr16(m, a2 + 0xA8u, 0u);                               /* 0x015EE2 clr.w $a8(a2) */
            wr32(m, a2 + 0x34u, 0u);                               /* 0x015EE6 clr.l $34(a2) */
            wr32(m, a2 + 0x38u, 0u);                               /* 0x015EEA clr.l $38(a2) */
            push_long(m, r, r->d[0]);                              /* 0x015EEE movem.l d0,-(a7) */
            r->d[0] = set_word(r->d[0], 0x0096u);                  /* 0x015EF2 move.w #$96,d0 */
            push_long(m, r, 0x00015EFCu);                          /* 0x015EF6 jsr $7c16.l */
            if (Kk_007C16(m, r) < 0) {
                return -1;
            }
            r->d[0] = rd32(m, r->a[7]);                            /* 0x015EFC movem.l (a7)+,d0 */
            r->a[7] += 4u;
        }
        push_long(m, r, 0x00015F04u);                              /* 0x015F00 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* the task waits inside 0x0066DE */
resume:;                                                           /* 0x015F04 bra.b $15ed0 */
    }
}

int Kk_015B12(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x015E42u || r->pc == 0x015E7Cu) return sKk_015E06(m, r);
    if (r->pc == 0x015F04u) return sKk_015E86(m, r);
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x0046u);                          /* 0x015B12 move.w #$46,d0 */
    push_long(m, r, 0x00015B1Au);                                  /* 0x015B16 jsr $7864.w */
    if (sKk_007864(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015B1A..0x015B1C tst.w d0 ; bpl.w $16992 */
        r->pc = 0x016992u;                                         /* another routine (stack untouched) */
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0064u);                          /* 0x015B20 move.w #$64,d0 */
    push_long(m, r, 0x00015B28u);                                  /* 0x015B24 jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015B28..0x015B2A tst.w d0 ; bpl.w $167ee */
        r->pc = 0x0167EEu;                                         /* another routine (stack untouched) */
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x015B2E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x015B32 move.w #$ae,d0 */
    push_long(m, r, 0x00015B3Cu);                                  /* 0x015B36 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015B3C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x015B40 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0029u);                          /* 0x015B44 move.w #$29,d0 */
    push_long(m, r, 0x00015B4Eu);                                  /* 0x015B48 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015B4E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015B56u);                                  /* 0x015B52 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00015B5Au);                                  /* 0x015B56 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0058) {                     /* 0x015B5A..0x015B5E cmpi.w #$58,d0 ; ble.b $15b6a */
        wr16(m, a2 + 0x5Au, 0x0027u);                              /* 0x015B60 move.w #$27,$5a(a2) */
        return sKk_015E86(m, r);                                   /* 0x015B66 bra.w $15e86 */
    }

    wr16(m, a2 + 0x5Au, 0x001Du);                                  /* 0x015B6A move.w #$1d,$5a(a2) */
    r->d[7] = 0x00030000u;                                         /* 0x015B70 move.l #$30000,d7 */
    return sKk_015E06(m, r);                                       /* 0x015B76 bra.w $15e06 */
}
