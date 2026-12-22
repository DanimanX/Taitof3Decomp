/* ROM 0x0120B4: fighter move code reached by a branch (ble 0x011FD0): 0x0120B4 (sound 0xB2). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x007B64 */
static int sKk_007B64(const f3mem_t *m, f3regs_t *r)
{

    wr16(m, r->a[3] + 0x12u, 0x0010u);                                 /* 0x007B64 move.w #$10, $12(a3) */
    if (rd16(m, r->a[3] + 0x14u) == 0x0006u) goto L_007B76;            /* 0x007B6A..0x007B70 cmpi.w #$6, $14(a3) ; beq.b $7b76 */
    wr16(m, r->a[3] + 0x12u, (uint16_t)(rd16(m, r->a[3] + 0x12u) + 0x0002u)); /* 0x007B72 addq.w #$2, $12(a3) */
L_007B76:
    r->a[1] = 0x08B250u;                                               /* 0x007B76 lea.l $8b250.l, a1 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x007B7C movea.l (a1, d0.w * 4), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x007B80 move.w $56(a3), d0 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x007B84 movea.l (a1, d0.w * 4), a1 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x007B88 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0120B4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01215Cu: goto L_01215C;
    case 0x0121A0u: goto L_0121A0;
    default: goto L_0120B4;
    }
L_0120B4:
    wr16(m, a2 + 0xC4u, 0u);                                           /* 0x0120B4 clr.w $c4(a2) */
    wr16(m, a2 + 0xC6u, 0u);                                           /* 0x0120B8 clr.w $c6(a2) */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x0120BC movea.l $aa(a2), a0 */
    wr16(m, r->a[0] + 0x0Au, 0u);                                      /* 0x0120C0 clr.w $a(a0) */
    r->d[0] = set_word(r->d[0], 0x001Du);                              /* 0x0120C4 move.w #$1d, d0 */
    push_long(m, r, 0x0120CCu);                                        /* 0x0120C8 jsr $7b64.w */
    if (sKk_007B64(m, r) < 0) return -1;
    r->a[4] += 0x10u;                                                  /* 0x0120CC lea.l $10(a4), a4 */
    wr16(m, a2 + 0x08u, 0x0040u);                                      /* 0x0120D0 move.w #$40, $8(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x0120D6 move.w $4(a2), d0 */
    wr16(m, a2 + 0xC4u, (uint16_t)r->d[0]);                            /* 0x0120DA move.w d0, $c4(a2) */
    wr16(m, a2 + 0xC6u, (uint16_t)r->d[0]);                            /* 0x0120DE move.w d0, $c6(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0120E2 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, 0u);                                           /* 0x0120E6 clr.w $1e(a2) */
    wr16(m, a2 + 0x6Au, 0x00A3u);                                      /* 0x0120EA move.w #$a3, $6a(a2) */
    r->a[3] = 0x0120A4u;                                               /* 0x0120F0 lea.l $120a4(pc), a3 */
L_0120F4:
    if (rd8(m, r->a[4] + 0x06u) == 0x04u) goto L_012162;               /* 0x0120F4..0x0120FA cmpi.b #$4, $6(a4) ; beq.w $12162 */
    if (rd16(m, a2 + 0x62u) != 0x000Bu) goto L_012118;                 /* 0x0120FE..0x012104 cmpi.w #$b, $62(a2) ; bne.b $12118 */
    if (play_sound(m, r, 0xB2u, 0x012114u) < 0) return -1;             /* 0x012106..0x012114 jsr $7c16.l, sound 0xB2 */
L_012118:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x012118 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01211C adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x012120 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_012134;       /* 0x012124..0x012128 cmp.w $62(a2), d0 ; bne.b $12134 */
    r->a[3] += 0x0002u;                                                /* 0x01212A addq.w #$2, a3 */
    if ((int16_t)rd16(m, r->a[3]) >= 0) goto L_012134;                 /* 0x01212C..0x01212E tst.w (a3) ; bpl.b $12134 */
    r->a[3] = 0x0120AAu;                                               /* 0x012130 lea.l $120aa(pc), a3 (no capture reaches it yet, not counted) */
L_012134:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x012134 move.w (a3), d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_012154;                        /* 0x012136 beq.b $12154 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x012138 add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01213C move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01213E move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x012142 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Fu); r->a[0] += 2u;                          /* 0x012146 move.w #$f, (a0)+ */
    r->d[0] = set_word(r->d[0], 0x003Au);                              /* 0x01214A move.w #$3a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x01214E or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x012152 move.w d0, (a0) */
L_012154:
    push_long(m, r, r->a[3]);                                          /* 0x012154 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x01215Cu);                                        /* 0x012158 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01215C:
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01215C movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    goto L_0120F4;                                                     /* 0x012160 bra.b $120f4 */
L_012162:
    r->a[4] += 0x10u;                                                  /* 0x012162 lea.l $10(a4), a4 */
    wr32(m, r->a[5] + 0x615Au, 0x30000u);                              /* 0x012166 move.l #$30000, $615a(a5) */
    wr32(m, a2 + 0x34u, 0x10000u);                                     /* 0x01216E move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x60000u);                                     /* 0x012176 move.l #$60000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01217E move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x012186 clr.w $62(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_012196;             /* 0x01218A..0x012190 btst.b #$0, $c(a2) ; bne.b $12196 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x012192 neg.l $34(a2) */
L_012196:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_0121A2;                      /* 0x012196..0x01219A tst.l $8(a2) ; beq.b $121a2 */
    push_long(m, r, 0x0121A0u);                                        /* 0x01219C jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0121A0:
    goto L_012196;                                                     /* 0x0121A0 bra.b $12196 */
L_0121A2:
    r->pc = 0x005A70u; return 0;                                       /* 0x0121A2 jmp $5a70.w */
}
