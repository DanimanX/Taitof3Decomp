/* ROM 0x007150: command check of one character (table 0x006A56): with low energy the special 0x42, then by the punch buttons 0x3D.., 0x43 or 0x38.., by the kick
 * buttons (0x007228) 0x2E..: motions and charges in the input history. Sets the action A2+0x58 and bit 5 of A2+1. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }
int Kk_00798C(const f3mem_t *m, f3regs_t *r);

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x007408: punch buttons (bits 4-6) that changed between the two last frames */
static int sub_007408(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0x66u))); /* 0x007408 move.b $66(a2), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[2] + 0x67u))); /* 0x00740C move.b $67(a2), d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] >> 4));   /* 0x007410 lsr.b #$4, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)((uint8_t)r->d[1] >> 4));   /* 0x007412 lsr.b #$4, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x007414 andi.w #$7, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 7u));           /* 0x007418 andi.w #$7, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ r->d[1]));      /* 0x00741C eor.w d1, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00741E rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x007434: strength 1-3 of the button mask D7 (table 0x007440) */
static int sub_007434(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + r->d[7]));      /* 0x007434 add.w d7, d7 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x007440u + (uint32_t)(int32_t)(int16_t)r->d[7])); /* 0x007436 move.w $7440(pc, d7.w), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] & 0xFFu));        /* 0x00743A andi.w #$ff, d7 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00743E rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x007864: charge command with the bits of "down" (D1 = 1) and "up" (D2 = 0): shared part 0x007882 */
static int sub_007864(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = 1u;                                                    /* 0x007864 moveq #$1, d1 */
    r->d[2] = 0u;                                                    /* 0x007866 moveq #$0, d2 */
    goto L_007882;                                                   /* 0x007868 bra.b $7882 */
L_007882:
    if ((rd8(m, r->a[2] + 2u) & 0x80u) != 0u) goto L_0078BC;         /* 0x007882 btst.b #$7, $2(a2) ; 0x007888 bne.b $78bc */
    r->d[4] = set_word(r->d[4], 7u);                                 /* 0x00788A move.w #$7, d4 */
    r->a[0] = rd32(m, r->a[2] + 0x70u);                              /* 0x00788E movea.l $70(a2), a0 */
L_007892:
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[0])));         /* 0x007892 move.b (a0), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)~r->d[3]);                  /* 0x007894 not.b d3 */
    if (((r->d[3] >> (r->d[2] & 31u)) & 1u) != 0u) goto L_0078A2;    /* 0x007896 btst.l d2, d3 ; 0x007898 bne.b $78a2 */
    r->a[0] += 1u;                                                   /* 0x00789A addq.w #$1, a0 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));           /* 0x00789C dbra d4, $7892 */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_007892;
    goto L_0078BC;                                                   /* 0x0078A0 bra.b $78bc */
L_0078A2:
    r->a[0] += 10u;                                                  /* 0x0078A2 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xAu));         /* 0x0078A6 subi.w #$a, d0 */
L_0078AA:
    r->d[3] = set_byte(r->d[3], (uint8_t)(rd8(m, r->a[0])));         /* 0x0078AA move.b (a0), d3 */
    r->d[3] = set_byte(r->d[3], (uint8_t)~r->d[3]);                  /* 0x0078AC not.b d3 */
    if (((r->d[3] >> (r->d[1] & 31u)) & 1u) == 0u) goto L_0078BC;    /* 0x0078AE btst.l d1, d3 ; 0x0078B0 beq.b $78bc */
    r->a[0] += 1u;                                                   /* 0x0078B2 addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x0078B4 dbra d0, $78aa */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0078AA;
    r->d[0] = 1u;                                                    /* 0x0078B8 moveq #$1, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0078BA rts */
    r->a[7] += 4u;
    return 0;
L_0078BC:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x0078BC moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0078BE rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_007150(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_00717C;     /* 0x007150 cmpi.w #$22, $60(a2) ; 0x007156 bgt.b $717c */
    CALL(Kk_00747E, 0x00747Eu, 0x00715Cu);                           /* 0x007158 jsr $747e(pc) */
    if ((uint16_t)r->d[0] == 0u) goto L_00717C;                      /* 0x00715C beq.b $717c */
    r->a[0] = 0x006B47u;                                             /* 0x00715E lea.l $6b47(pc), a0 */
    r->a[1] = 0x006B4Fu;                                             /* 0x007162 lea.l $6b4f(pc), a1 */
    CALL(Kk_007904, 0x007904u, 0x00716Au);                           /* 0x007166 jsr $7904(pc) */
    if ((int16_t)r->d[0] < 0) goto L_00717C;                         /* 0x00716A tst.w d0 ; 0x00716C bmi.b $717c */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x00716E bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x42u);                                 /* 0x007174 move.w #$42, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00717A rts */
    r->a[7] += 4u;
    return 0;
L_00717C:
    CALL(sub_007408, 0x007408u, 0x007180u);                           /* 0x00717C jsr $7408(pc) */
    if ((uint16_t)r->d[0] == 0u) goto L_007228;                      /* 0x007180 beq.w $7228 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                  /* 0x007184 move.w d0, d7 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x006B9Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x007186 move.w $6b9c(tab, d7.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x00718C andi.w #$ff, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0071B0;                      /* 0x007190 beq.b $71b0 */
    CALL(sub_007864, 0x007864u, 0x007196u);                           /* 0x007192 jsr $7864(pc) */
    if ((int16_t)r->d[0] < 0) goto L_0071B0;                         /* 0x007196 tst.w d0 ; 0x007198 bmi.b $71b0 */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x00719A bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x3Du);                                 /* 0x0071A0 move.w #$3d, $58(a2) */
    CALL(sub_007434, 0x007434u, 0x0071AAu);                           /* 0x0071A6 jsr $7434(pc) */
    wr16(m, r->a[2] + 0x58u, rd16(m, r->a[2] + 0x58u) + (uint16_t)r->d[7]); /* 0x0071AA add.w d7, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0071AE rts */
    r->a[7] += 4u;
    return 0;
L_0071B0:
    r->a[0] = 0x006ABAu;                                             /* 0x0071B0 lea.l $6aba(pc), a0 */
    r->a[1] = 0x006ABFu;                                             /* 0x0071B4 lea.l $6abf(pc), a1 */
    CALL(Kk_00798C, 0x00798Cu, 0x0071BCu);                           /* 0x0071B8 jsr $798c(pc) */
    if ((int16_t)r->d[0] < 0) goto L_0071CE;                         /* 0x0071BC tst.w d0 ; 0x0071BE bmi.b $71ce */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x0071C0 bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x43u);                                 /* 0x0071C6 move.w #$43, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0071CC rts */
    r->a[7] += 4u;
    return 0;
L_0071CE:
    r->d[0] = set_word(r->d[0], rd16(m, 0x006B7Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x0071CE move.w $6b7c(tab, d7.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x0071D4 andi.w #$ff, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0071F8;                      /* 0x0071D8 beq.b $71f8 */
    CALL(Kk_00786A, 0x00786Au, 0x0071DEu);                           /* 0x0071DA jsr $786a(pc) */
    if ((int16_t)r->d[0] < 0) goto L_0071F8;                         /* 0x0071DE tst.w d0 ; 0x0071E0 bmi.b $71f8 */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x0071E2 bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x38u);                                 /* 0x0071E8 move.w #$38, $58(a2) */
    CALL(sub_007434, 0x007434u, 0x0071F2u);                           /* 0x0071EE jsr $7434(pc) */
    wr16(m, r->a[2] + 0x58u, rd16(m, r->a[2] + 0x58u) + (uint16_t)r->d[7]); /* 0x0071F2 add.w d7, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0071F6 rts */
    r->a[7] += 4u;
    return 0;
L_0071F8:
    r->d[0] = set_word(r->d[0], rd16(m, 0x006B6Cu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x0071F8 move.w $6b6c(tab, d7.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x0071FE andi.w #$ff, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_006A6E;                      /* 0x007202 beq.w $6a6e */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[7]);                  /* 0x007206 move.w d7, d1 */
    CALL(Kk_0078C0, 0x0078C0u, 0x00720Cu);                           /* 0x007208 jsr $78c0(pc) */
    if ((int16_t)r->d[0] < 0) goto L_006A6E;                         /* 0x00720C tst.w d0 ; 0x00720E bmi.w $6a6e */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x007212 bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x33u);                                 /* 0x007218 move.w #$33, $58(a2) */
    CALL(sub_007434, 0x007434u, 0x007222u);                           /* 0x00721E jsr $7434(pc) */
    wr16(m, r->a[2] + 0x58u, rd16(m, r->a[2] + 0x58u) + (uint16_t)r->d[7]); /* 0x007222 add.w d7, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007226 rts */
    r->a[7] += 4u;
    return 0;
L_007228:
    CALL(Kk_007420, 0x007420u, 0x00722Cu);                           /* 0x007228 jsr $7420(pc) */
    if ((uint16_t)r->d[0] == 0u) goto L_006A6E;                      /* 0x00722C beq.w $6a6e */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                  /* 0x007230 move.w d0, d7 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x006BACu + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u)); /* 0x007232 move.w $6bac(tab, d7.w * 2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x007238 andi.w #$ff, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_006A6E;                      /* 0x00723C beq.w $6a6e */
    CALL(Kk_00786A, 0x00786Au, 0x007244u);                           /* 0x007240 jsr $786a(pc) */
    if ((int16_t)r->d[0] < 0) goto L_006A6E;                         /* 0x007244 tst.w d0 ; 0x007246 bmi.w $6a6e */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x00724A bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x2Eu);                                 /* 0x007250 move.w #$2e, $58(a2) */
    CALL(sub_007434, 0x007434u, 0x00725Au);                           /* 0x007256 jsr $7434(pc) */
    wr16(m, r->a[2] + 0x58u, rd16(m, r->a[2] + 0x58u) + (uint16_t)r->d[7]); /* 0x00725A add.w d7, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00725E rts */
    r->a[7] += 4u;
    return 0;
L_006A6E:
    r->pc = rd32(m, r->a[7]);                                        /* 0x006A6E rts */
    r->a[7] += 4u;
    return 0;
}
