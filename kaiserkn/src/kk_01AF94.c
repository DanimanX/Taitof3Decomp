/* ROM 0x01AF94: throw 0x01AE8A, movement part of its frame loop: launch on script event 4, landing, script event 1 (hit effect, victim released) */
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

int Kk_01AF94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01AFEEu: goto L_01AFEE;
    default: goto L_01AF94;
    }
L_01AF94:
    if ((uint16_t)r->d[5] != 0u) goto L_01AFEE;                        /* 0x01AF94..0x01AF96 tst.w d5 ; bne.b $1afee */
    if (rd8(m, r->a[4] + 0x06u) != 0x04u) { r->pc = 0x01B0A2u; return 0; } /* 0x01AF98..0x01AF9E cmpi.b #$4, $6(a4) ; bne.w $1b0a2 */
    wr32(m, a2 + 0x34u, rd32(m, r->a[7])); r->a[7] += 4u;              /* 0x01AFA2 move.l (a7)+, $34(a2) */
    wr32(m, a2 + 0x3Cu, 0x60000u);                                     /* 0x01AFA6 move.l #$60000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01AFAE move.l #$ffffc000, $40(a2) */
    r->d[5] = 0xFFFFFFFFu;                                             /* 0x01AFB6 moveq #$ff, d5 */
    if (play_sound(m, r, 0x44u, 0x01AFC6u) < 0) return -1;             /* 0x01AFB8..0x01AFC6 jsr $7c16.l, sound 0x44 */
    if (play_sound(m, r, 0xB2u, 0x01AFD8u) < 0) return -1;             /* 0x01AFCA..0x01AFD8 jsr $7c16.l, sound 0xB2 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) { r->pc = 0x01B0A2u; return 0; } /* 0x01AFDC..0x01AFE2 btst.b #$0, $c(a2) ; bne.w $1b0a2 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01AFE6..0x01AFEA neg.l $34(a2) ; bra.w $1b0a2 */
    r->pc = 0x01B0A2u; return 0;
L_01AFEE:
    if (rd32(m, a2 + 0x40u) == 0u) goto L_01B02E;                      /* 0x01AFEE..0x01AFF2 tst.l $40(a2) ; beq.b $1b02e */
    if (rd32(m, a2 + 0x08u) != 0u) { r->pc = 0x01B0A2u; return 0; }    /* 0x01AFF4..0x01AFF8 tst.l $8(a2) ; bne.w $1b0a2 */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01AFFC clr.l $34(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01B000 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01B004 clr.l $40(a2) */
    r->a[4] += 0x10u;                                                  /* 0x01B008 lea.l $10(a4), a4 */
    r->a[1] += 0x0Cu;                                                  /* 0x01B00C lea.l $c(a1), a1 */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01B010 clr.w $62(a2) */
    if (rd16(m, a2 + 0x5Au) != 0x0049u) goto L_01B02E;                 /* 0x01B014..0x01B01A cmpi.w #$49, $5a(a2) ; bne.b $1b02e */
    if (play_sound(m, r, 0x96u, 0x01B02Au) < 0) return -1;             /* 0x01B01C..0x01B02A jsr $7c16.l, sound 0x96 */
L_01B02E:
    if ((uint16_t)r->d[7] != 0u) { r->pc = 0x01B102u; return 0; }      /* 0x01B02E..0x01B030 tst.w d7 ; bne.w $1b102 */
    if (rd8(m, r->a[4] + 0x06u) != 0x01u) { r->pc = 0x01B0A2u; return 0; } /* 0x01B034..0x01B03A cmpi.b #$1, $6(a4) ; bne.b $1b0a2 */
    if ((rd8(m, a2 + 0x03u) & 0x01u) != 0u) goto L_01B058;             /* 0x01B03C..0x01B042 btst.b #$0, $3(a2) ; bne.b $1b058 */
    r->a[0] = r->a[4];                                                 /* 0x01B044 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                          /* 0x01B046 movem.l a1, -(a7) */
    r->a[1] = rd32(m, a2 + 0x6Cu);                                     /* 0x01B04A movea.l $6c(a2), a1 */
    push_long(m, r, 0x01B054u);                                        /* 0x01B04E jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    a2 = r->a[2]; /* the callee leaves A2 = +0x6C of the victim (normally this fighter) */
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01B054 movem.l (a7)+, a1 */
    r->a[7] += 4u;
L_01B058:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x04u));             /* 0x01B058 move.w $4(a1), d0 */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) goto L_01B066;             /* 0x01B05C..0x01B062 btst.b #$0, $c(a2) ; bne.b $1b066 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));   /* 0x01B064 neg.w d0 */
L_01B066:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x04u))); /* 0x01B066 add.w $4(a2), d0 */
    wr16(m, r->a[3] + 0x04u, (uint16_t)r->d[0]);                       /* 0x01B06A move.w d0, $4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x08u));                  /* 0x01B06E move.w $8(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[1] + 0x06u))); /* 0x01B072 add.w $6(a1), d0 */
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
    r->pc = 0x01B0A2u; return 0;
}
