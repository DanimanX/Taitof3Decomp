/* ROM 0x0121A6: execute fighter throw/slam sequence with anim script loop, opponent repositioning, defender task respawn, and exit to 0x005D4A. */
#include "kk_auto.h"

/* ROM 0x007C68: add D0.w to the word at A3+0xEA. */
static int sKk_007C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;
    uint16_t val = (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]);  /* 0x007C68 add.w d0, $ea(a3) */

    wr16(m, addr, val);
    r->a[7] += 4u;                                                 /* 0x007C6C rts */
    return 0;
}

/* ROM 0x000C34: replace matching task and initialize its stack in the first free slot. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);
    uint32_t slot;

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    push_long(m, r, r->a[6]);                                      /* 0x000C3E move.l a6, -(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x000C46 move.l d1, -(a7) */
    for (slot = 0x00408162u; slot < 0x0040E162u; slot += 0x200u) { /* 0x000C40..0x000C70 */
        if (rd16(m, slot) == 0u) {
            uint32_t stack = slot + 0x1BCu;                        /* 0x000C84 */
            push_word(m, r, (uint16_t)r->d[0]);                    /* 0x000C78 */
            push_long(m, r, r->a[0]);                              /* 0x000C7E */
            wr16(m, slot, 0xFF01u);                                /* 0x000C80 */
            wr32(m, slot + 2u, stack);                             /* 0x000C88 */
            wr16(m, slot + 6u, id);                                /* 0x000C8A */
            wr32(m, slot + 8u, 0u);                                /* 0x000C8C */
            wr16(m, slot + 14u, 0xFFFFu);                          /* 0x000C8E */
            for (unsigned i = 0; i < 15u; ++i) {                   /* 0x000C98..0x000C9E */
                wr32(m, stack + 4u * i, 0u);
            }
            wr32(m, stack + 52u, 0x00410000u);                     /* 0x000CA2 */
            wr32(m, stack + 60u, rd32(m, 0x00000FF6u + (int16_t)id * 4)); /* 0x000C92, 0x000CAA */
            wr32(m, stack + 64u, rd32(m, sp + 6u));                /* 0x000CAC */
            r->a[0] = rd32(m, r->a[7]);                            /* 0x000CB0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));    /* 0x000CB2 */
            break;
        }
    }
    r->d[1] = rd32(m, sp - 8u);                                    /* 0x000C72 / 0x000CB4 */
    r->a[6] = rd32(m, sp - 4u);                                    /* 0x000C74 / 0x000CB6 */
    r->a[7] = sp + 4u;                                             /* 0x000C76 / 0x000CB8 */
    return 0;
}

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t resume)
{
    push_long(m, r, r->d[0]);                                      /* 0x0121C2 / 0x0122A8 / 0x012316 */
    r->d[0] = set_word(r->d[0], id);                               /* 0x0121C6 / 0x0122AC / 0x01231A */
    push_long(m, r, resume);                                       /* 0x0121CA / 0x0122B0 / 0x01231E */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0121D0 / 0x0122B6 / 0x012324 */
    r->a[7] += 4u;
    return 0;
}

int Kk_0121A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];

    wr16(m, a2 + 0x5Au, 0x0063u);                                  /* 0x0121A6 move.w #$63, $5a(a2) */
    push_long(m, r, 0x000121B0u);                                  /* 0x0121AC jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x0121B0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x0121B4 move.w $14(a3), d0 */
    push_long(m, r, 0x000121BEu);                                  /* 0x0121B8 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0121BE movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if (play_sound(m, r, 0x0039u, 0x000121D0u) < 0) {              /* 0x0121C2..0x0121D0 */
        return -1;
    }

    wr8(m, a3 + 0u, rd8(m, a3 + 0u) | 0x04u);                      /* 0x0121D4 bset.b #$2, $0(a3) */
    wr8(m, a3 + 0u, rd8(m, a3 + 0u) | 0x01u);                      /* 0x0121DA bset.b #$0, $0(a3) */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 0x04u);                      /* 0x0121E0 bset.b #$2, $2(a2) */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & (uint8_t)~0x04u);            /* 0x0121E6 bclr.b #$2, $3(a2) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x0121EC move.l $4(a2), $4(a3) */
    wr16(m, a2 + 8u, (uint16_t)(rd16(m, a2 + 8u) + 8u));           /* 0x0121F2 addq.w #$8, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x0121F6 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0121FA clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x0121FE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x012202 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x012206 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01220A move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x012210 move.w #$a, $10(a3) */
    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* 0x012216 move.w $c(a2), $c(a3) */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x01221C clr.w $1e(a2) */
    r->d[7] = 0u;                                                  /* 0x012220 moveq #$0, d7 */

    while (rd8(m, r->a[4] + 6u) != 2u) {                           /* 0x012222..0x012228 cmpi.b #$2, $6(a4) ; beq.w $122e0 */
        if ((uint16_t)r->d[7] == 0u) {                             /* 0x01222C..0x01222E tst.w d7 ; bne.w $122a0 */
            if (rd8(m, r->a[4] + 6u) == 1u) {                      /* 0x012232..0x012238 cmpi.b #$1, $6(a4) ; bne.b $12284 */
                uint16_t d0w;
                wr16(m, a3 + 0x1Au, 0x0034u);                      /* 0x01223A move.w #$34, $1a(a3) */
                d0w = rd16(m, r->a[1] + 4u);                       /* 0x012240 move.w $4(a1), d0 */
                if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {          /* 0x012244..0x01224A btst.b #$0, $c(a2) ; bne.b $1224e */
                    d0w = (uint16_t)(-(int16_t)d0w);               /* 0x01224C neg.w d0 */
                }
                d0w = (uint16_t)(d0w + rd16(m, a2 + 4u));          /* 0x01224E add.w $4(a2), d0 */
                wr16(m, a3 + 4u, d0w);                             /* 0x012252 move.w d0, $4(a3) */
                d0w = (uint16_t)(rd16(m, a2 + 8u) + rd16(m, r->a[1] + 6u)); /* 0x012256..0x01225A */
                wr16(m, a3 + 8u, d0w);                             /* 0x01225E move.w d0, $8(a3) */
                r->d[0] = set_word(r->d[0], 0x000Au);              /* 0x012262 move.w #$a, d0 */
                push_long(m, r, 0x0001226Au);                      /* 0x012266 jsr $7c68.w */
                if (sKk_007C68(m, r) < 0) {
                    return -1;
                }
                r->d[0] = set_word(r->d[0], 0x0014u);              /* 0x01226A move.w #$14, d0 */
                push_long(m, r, 0x00012272u);                      /* 0x01226E jsr $7c6e.w */
                if (Kk_007C6E(m, r) < 0) {
                    return -1;
                }
                push_long(m, r, a3);                               /* 0x012272 move.l a3, -(a7) */
                push_word(m, r, rd16(m, a3 + 0x14u));              /* 0x012274 move.w $14(a3), -(a7) */
                push_long(m, r, 0x0001227Cu);                      /* 0x012278 jsr $c34.w */
                if (sKk_000C34(m, r) < 0) {
                    return -1;
                }
                r->a[7] += 6u;                                     /* 0x01227C addq.l #$6, a7 */
                r->d[7] = 0xFFFFFFFFu;                             /* 0x01227E moveq #$ff, d7 */
                wr8(m, a5 + 0x3C25u, 0xFFu);                       /* 0x012280 st.b $3c25(a5) */
            }
            {
                uint16_t d0w = rd16(m, r->a[4]);                   /* 0x012284 move.w $0(a4), d0 */
                r->d[0] = set_word(r->d[0], d0w);
                if (d0w == rd16(m, a2 + 0x62u)) {                  /* 0x012288..0x01228C cmp.w $62(a2), d0 ; bne.b $12292 */
                    r->a[1] += 0x0Cu;                              /* 0x01228E lea.l $c(a1), a1 (no capture reaches it yet, not counted) */
                }
                wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 8u));        /* 0x012292 move.w $8(a1), $1c(a2) */
                r->a[0] = rd32(m, a2 + 0xAAu);                     /* 0x012298 movea.l $aa(a2), a0 */
                push_long(m, r, 0x000122A0u);                      /* 0x01229C jsr $75f8.w */
                if (Kk_0075F8(m, r) < 0) {
                    return -1;
                }
            }
        }
        if (rd16(m, a2 + 0x62u) == 0x000Bu) {                      /* 0x0122A0..0x0122A6 cmpi.w #$b, $62(a2) ; bne.b $122ba */
            if (play_sound(m, r, 0x00B2u, 0x000122B6u) < 0) {      /* 0x0122A8..0x0122B6 (no capture reaches it yet, not counted) */
                return -1;
            }
        }
        push_long(m, r, r->a[3]);                                  /* 0x0122BA movem.l a1/a3, -(a7) */
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000122C2u);                              /* 0x0122BE jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        r->a[1] = rd32(m, r->a[7]);                                /* 0x0122C2 movem.l (a7)+, a1/a3 */
        r->a[3] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        if ((uint16_t)r->d[7] == 0xFFFFu) {                        /* 0x0122C6..0x0122CA cmpi.w #$ffff, d7 ; bne.w $12222 */
            r->d[7] = 0xFFFFFFFEu;                                 /* 0x0122CE moveq #$fe, d7 */
            wr8(m, a2 + 2u, rd8(m, a2 + 2u) & (uint8_t)~0x04u);    /* 0x0122D0 bclr.b #$2, $2(a2) */
            wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));              /* 0x0122D6 move.w $bc(a2), $1c(a2) */
        }
    }

    wr32(m, a2 + 0x3Cu, 0x000A0000u);                              /* 0x0122E0 move.l #$a0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFF8000u);                              /* 0x0122E8 move.l #$ffff8000, $40(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x0122F0 clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0x00A2u);                                  /* 0x0122F4 move.w #$a2, $6a(a2) */

    while (rd16(m, a2 + 0x54u) == 0u && rd32(m, a2 + 8u) != 0u) {  /* 0x0122FA..0x012304 (no capture reaches it yet, not counted) */
        if (rd8(m, r->a[4] + 6u) != 0u && (rd16(m, a2 + 0x62u) & 7u) == 0u) { /* 0x012306..0x012314 */
            if (play_sound(m, r, 0x00B2u, 0x00012324u) < 0) {      /* 0x012316..0x012324 */
                return -1;
            }
        }
        push_long(m, r, 0x0001232Cu);                              /* 0x012328 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
    }

    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x01232E move.w $20(a2), $1e(a2) */
    r->pc = 0x00005D4Au;                                           /* 0x012334 jmp $5d4a.w */
    return 0;
}
