/* ROM 0x013100: play SFX 0xE/0xB6, advance A4 by 0x10, set launch velocities D0/D1 (negated if facing left), loop D7 frames writing sprite tile entries from 0x0131E4 to A2+0xAA+0xA and calling Kk_0066DE, exiting via 0x005A74/0x005D4A. */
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

int Kk_013100(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0131CEu: goto L_0131CE;
    default: goto L_013100;
    }
L_013100:
    if (play_sound(m, r, 0x0Eu, 0x01310Eu) < 0) return -1;             /* 0x013100..0x01310E jsr $7c16.l, sound 0x0E */
    if (play_sound(m, r, 0xB6u, 0x013120u) < 0) return -1;             /* 0x013112..0x013120 jsr $7c16.l, sound 0xB6 */
    r->a[4] += 0x10u;                                                  /* 0x013124 lea.l $10(a4), a4 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x013128 bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x08u, 0x0010u);                                      /* 0x01312E move.w #$10, $8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x013134 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x013138 move.w #$b, $10(a2) */
    wr16(m, a2 + 0xA8u, 0x0020u);                                      /* 0x01313E move.w #$20, $a8(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x013144 move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                      /* 0x01314A move.w #$8, $5c(a2) */
    r->a[3] = 0x0131E4u;                                               /* 0x013150 lea.l $131e4(pc), a3 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_013160;             /* 0x013154..0x01315A btst.b #$0, $c(a2) ; bne.b $13160 */
    r->d[0] = 0u - r->d[0];                                            /* 0x01315C neg.l d0 */
    r->d[1] = 0u - r->d[1];                                            /* 0x01315E neg.l d1 */
L_013160:
    wr32(m, a2 + 0x34u, r->d[0]);                                      /* 0x013160 move.l d0, $34(a2) */
    wr32(m, a2 + 0x38u, r->d[1]);                                      /* 0x013164 move.l d1, $38(a2) */
L_013168:
    if (rd16(m, a2 + 0x54u) != 0u) goto L_0131DC;                      /* 0x013168..0x01316C tst.w $54(a2) ; bne.b $131dc */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x01316E subq.w #$1, d7 */
    if ((int16_t)(uint16_t)r->d[7] < 0) goto L_0131D4;                 /* 0x013170 bmi.b $131d4 */
    if (rd8(m, r->a[5] + 0x6175u) != 0u) goto L_0131D4;                /* 0x013172..0x013176 tst.b $6175(a5) ; bne.b $131d4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x0Cu);            /* 0x013178 move.b $c(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x01u); /* 0x01317C andi.b #$1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x013180 move.b d0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] << 1); /* 0x013182 lsl.b #$1, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] | (uint8_t)r->d[1]); /* 0x013184 or.b d1, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 0x01u);            /* 0x013186 move.b $1(a2), d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0x03u); /* 0x01318A andi.b #$3, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] ^ (uint8_t)r->d[1]); /* 0x01318E eor.b d1, d0 */
    if ((uint8_t)r->d[0] == 0x02u) goto L_0131D4;                      /* 0x013190..0x013194 cmpi.b #$2, d0 ; beq.b $131d4 */
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x013196 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01319A adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u;      /* 0x01319E move.w (a3)+, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_0131C6;                        /* 0x0131A0 beq.b $131c6 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_0131A8;                /* 0x0131A2 bpl.b $131a8 */
    r->a[3] = rd32(m, r->a[3]);                                        /* 0x0131A4 movea.l (a3), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3])); r->a[3] += 2u;      /* 0x0131A6 move.w (a3)+, d0 */
L_0131A8:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x12B1u)); /* 0x0131A8 addi.w #$12b1, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x0131AC move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0131AE move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x0131B2 move.w #$0, (a0)+ */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x10u));                  /* 0x0131B6 move.w $10(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x0131BA subq.w #$1, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x0131BC move.w d0, (a0)+ */
    r->d[0] = 0x6u;                                                    /* 0x0131BE moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x0131C0 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x0131C4 move.w d0, (a0)+ */
L_0131C6:
    push_long(m, r, r->a[3]);                                          /* 0x0131C6 movem.l a3, -(a7) */
    push_long(m, r, 0x0131CEu);                                        /* 0x0131CA jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0131CE:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x0131CE movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_013168;                                                     /* 0x0131D2 bra.b $13168 */
L_0131D4:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0131D4..0x0131D8 clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
L_0131DC:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0131DC..0x0131E0 clr.w $5c(a2) ; jmp $5d4a.w */
    r->pc = 0x005D4Au; return 0;
}
