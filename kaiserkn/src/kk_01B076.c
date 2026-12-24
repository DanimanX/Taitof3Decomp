/* ROM 0x01B076: release the defender from a throw and finish the attacker animation. */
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

/* 0x007C68: add D0.w to the opponent's damage counter at A3+0xEA */
static int add_damage(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;

    wr16(m, addr, (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]));      /* 0x007C68 add.w d0, $ea(a3) */
    r->a[7] += 4u;                                                     /* 0x007C6C rts */
    return 0;
}

/* 0x000C34: replace a task: remove those with the ID at 4(SP), then start it again (falls into 0x000C3E) */
static int restart_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                            /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x000C3Cu);                                        /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x000C3C addq.l #$2, a7 */
    return Kk_000C3E(m, r);
}

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_01B076(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01AF7Cu: goto L_01AF7C;                                     /* from the start of the throw in Kk_01AE40 / Kk_01AE8A */
    case 0x01B0A2u: goto L_01B0A2;                                     /* from Kk_01AF94 */
    case 0x01B102u: goto L_01B102;
    case 0x01B128u: goto L_01B128;
    case 0x01B1BAu: goto L_01B1BA;
    default: goto L_01B076;
    }
L_01AF7C:
    if (rd16(m, a2 + 0x5Eu) == 0u) {
        r->pc = 0x01AF94u;                                             /* not an rts there: 0x01AFA2 takes a long off the stack */
        if (Kk_01AF94(m, r) < 0) return -1;
        if (r->pc == 0x01B0A2u) goto L_01B0A2;
        if (r->pc == 0x01B102u) goto L_01B102;
        return 0;
    } /* 0x01AF7C..0x01AF80 tst.w $5e(a2) ; beq.b $1af94 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01AF82 bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01AF88 clr.w $5e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x01AF8C..0x01AF90 clr.w $a8(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01B076:
    wr16(m, r->a[3] + 0x08u, (uint16_t)r->d[0]);                       /* 0x01B076 move.w d0, $8(a3) */
    r->d[0] = set_word(r->d[0], 0x0032u);                              /* 0x01B07A move.w #$32, d0 */
    push_long(m, r, 0x01B082u);                                        /* 0x01B07E jsr $7c68.w */
    if (add_damage(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x003Cu);                              /* 0x01B082 move.w #$3c, d0 */
    push_long(m, r, 0x01B08Au);                                        /* 0x01B086 jsr $7c6e.w */
    if (Kk_007C6E(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01B08A move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                         /* 0x01B08C move.w $14(a3), -(a7) */
    push_long(m, r, 0x01B094u);                                        /* 0x01B090 jsr $c34.w */
    if (restart_task(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01B094 addq.l #$6, a7 */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x01B096 move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01B09C moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                  /* 0x01B09E st.b $3c25(a5) */
L_01B0A2:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01B0A2 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01B0B0;       /* 0x01B0A6..0x01B0AA cmp.w $62(a2), d0 ; bne.b $1b0b0 */
    r->a[1] += 0x0Cu;                                                  /* 0x01B0AC lea.l $c(a1), a1 */
L_01B0B0:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01B0B0 movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x01B0B4 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00A0u)); /* 0x01B0B8 addi.w #$a0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x04u))); /* 0x01B0BC sub.w $4(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] > 0x40) goto L_01B0D6;              /* 0x01B0C0..0x01B0C4 cmpi.w #$40, d0 ; bgt.b $1b0d6 */
    if ((int16_t)(uint16_t)r->d[0] >= -0x40) goto L_01B0EC;            /* 0x01B0C6..0x01B0CA cmpi.w #$ffc0, d0 ; bge.b $1b0ec */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01B0DE;             /* 0x01B0CC..0x01B0D2 btst.b #$0, $c(a2) ; bne.b $1b0de */
    goto L_01B0E6;                                                     /* 0x01B0D4 bra.b $1b0e6 */
L_01B0D6:
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01B0E6;             /* 0x01B0D6..0x01B0DC btst.b #$0, $c(a2) ; bne.b $1b0e6 */
L_01B0DE:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x08u));                     /* 0x01B0DE..0x01B0E4 move.w $8(a1), $1c(a2) ; bra.b $1b0ec */
    goto L_01B0EC;
L_01B0E6:
    wr16(m, a2 + 0x1Cu, rd16(m, r->a[1] + 0x0Au));                     /* 0x01B0E6 move.w $a(a1), $1c(a2) */
L_01B0EC:
    push_long(m, r, r->d[5]);                                          /* 0x01B0EC movem.l d5, -(a7) */
    push_long(m, r, 0x01B0F4u);                                        /* 0x01B0F0 jsr $75f8.w */
    if (Kk_0075F8(m, r) < 0) return -1;
    r->d[5] = rd32(m, r->a[7]);                                        /* 0x01B0F4 movem.l (a7)+, d5 */
    r->a[7] += 4u;
    if ((uint16_t)r->d[7] == 0u) goto L_01B102;                        /* 0x01B0F8..0x01B0FA tst.w d7 ; beq.b $1b102 */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01B0FC move.w $bc(a2), $1c(a2) */
L_01B102:
    if (rd8(m, r->a[4] + 0x06u) != 0x05u) goto L_01B11C;               /* 0x01B102..0x01B108 cmpi.b #$5, $6(a4) ; bne.b $1b11c */
    if (play_sound(m, r, 0xB2u, 0x01B118u) < 0) return -1;             /* 0x01B10A..0x01B118 jsr $7c16.l, sound 0xB2 */
L_01B11C:
    push_long(m, r, 0x01B120u);                                        /* 0x01B11C jsr $5ed0.w */
    if (Kk_005ED0(m, r) < 0) return -1;
    push_long(m, r, r->a[3]);                                          /* 0x01B120 movem.l d5-d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x01B128u);                                        /* 0x01B124 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B128:
    r->d[5] = rd32(m, r->a[7]);                                        /* 0x01B128 movem.l (a7)+, d5-d6/a1/a3 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_01AF7C;                   /* 0x01B12C..0x01B130 cmpi.w #$ffff, d7 ; bne.w $1af7c */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x01B134 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x01B136 bclr.b #$2, $2(a2) */
    if (rd16(m, a2 + 0x5Au) == 0x0049u) goto L_01AF7C;                 /* 0x01B13C..0x01B142 cmpi.w #$49, $5a(a2) ; beq.w $1af7c */
    if (rd16(m, a2 + 0x5Au) == 0x004Bu) goto L_01B1BC;                 /* 0x01B146..0x01B14C cmpi.w #$4b, $5a(a2) ; beq.w $1b1bc */
    wr32(m, a2 + 0x34u, 0x30000u);                                     /* 0x01B150 move.l #$30000, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x30000u);                                     /* 0x01B158 move.l #$30000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01B160 move.l #$ffffc000, $40(a2) */
    r->d[7] = 0x0u;                                                    /* 0x01B168 moveq #$0, d7 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01B1B6;             /* 0x01B16A..0x01B170 btst.b #$0, $c(a2) ; beq.b $1b1b6 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01B172..0x01B176 neg.l $34(a2) ; bra.b $1b1b6 */
    goto L_01B1B6;
L_01B178:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01B196;                      /* 0x01B178..0x01B17C tst.w $5e(a2) ; beq.b $1b196 */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFEu));         /* 0x01B17E bclr.b #$0, $3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01B184 clr.w $5e(a2) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));    /* 0x01B188 eori.w #$100, $c(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                           /* 0x01B18E..0x01B192 clr.w $a8(a2) ; bra.w $1a0ea */
    r->pc = 0x01A0EAu; return 0;
L_01B196:
    if ((uint16_t)r->d[7] != 0u) goto L_01B1B6;                        /* 0x01B196..0x01B198 tst.w d7 ; bne.b $1b1b6 */
    if (rd32(m, a2 + 0x08u) != 0u) goto L_01B1B6;                      /* 0x01B19A..0x01B19E tst.l $8(a2) ; bne.b $1b1b6 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01B1A0 clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01B1A4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01B1A8 clr.l $40(a2) */
    r->a[4] += 0x10u;                                                  /* 0x01B1AC lea.l $10(a4), a4 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B1B0 clr.w $62(a2) */
    r->d[7] = 0xFFFFFFFFu;                                             /* 0x01B1B4 moveq #$ff, d7 */
L_01B1B6:
    push_long(m, r, 0x01B1BAu);                                        /* 0x01B1B6 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01B1BA:
    goto L_01B178;                                                     /* 0x01B1BA bra.b $1b178 */
L_01B1BC:
    if (tail(m, r, Kk_005D1C, 0x005D1Cu) < 0) return -1;               /* 0x01B1BC jmp $5d1c.w */
    if (r->pc == 0x005D0Au) r->pc = r->a[0];                           /* 0x005D1A jmp (a0) */
    return 0;
}
