/* ROM 0x016BE2: tail-jump thunk to fighter walk-backward/guard-check state 0x00569C. */
#include "kk_auto.h"

/* ROM 0x006008: select anim 0x0C (if bit 1 of A2+0x67 set) or 0x0E (otherwise), then tick via 0x00601C..0x006058. */
static int sKk_006008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x000Cu);                                  /* 0x006008 move.w #$c,$5a(a2) */
    if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                      /* 0x00600E..0x006014 btst.b #$1,$67(a2) ; bne.b $601c */
        wr16(m, a2 + 0x5Au, 0x000Eu);                              /* 0x006016 move.w #$e,$5a(a2) */
    }
    push_long(m, r, 0x00006020u);                                  /* 0x00601C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x006020 move.w #$a,$10(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Eu));                      /* 0x006026 move.w $9e(a2),$62(a2) */
    push_long(m, r, 0x00006030u);                                  /* 0x00602C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x006030 */

    wr16(m, a2 + 0x9Eu, rd16(m, a2 + 0x62u));                      /* 0x006030 move.w $62(a2),$9e(a2) */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x006036..0x00603A tst.w $5e(a2) ; beq.b $6054 */
        wr8(m, a2 + 0u, (uint8_t)(rd8(m, a2 + 0u) & ~0x10u));      /* 0x00603C bclr.b #$4,$0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x006042 clr.w $5e(a2) */
        if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                  /* 0x006046..0x00604C btst.b #$1,$67(a2) ; bne.b $6054 */
            wr16(m, a2 + 0x9Au, 0x0032u);                          /* 0x00604E move.w #$32,$9a(a2) */
        }
    }

    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x006054 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x006058 jmp (a0) (stack untouched) */
}

/* ROM 0x005708: shared walk tail — update facing via 0x0076F0, apply signed X velocity D0 to A2+0x34, tick anim via 0x0066D0/0x0066DE with counter A2+0x98, and exit via jmp ($78(A2)). */
static int sKk_005708(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;

    push_long(m, r, r->d[0]);                                      /* 0x005708 movem.l d0,-(a7) */
    push_long(m, r, 0x00005710u);                                  /* 0x00570C jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    d0 = rd32(m, r->a[7]);                                         /* 0x005710 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x005714..0x00571A btst.b #$0,$c(a2) ; beq.b $571e */
        d0 = (uint32_t)(0u - d0);                                  /* 0x00571C neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a2 + 0x34u, d0);                                       /* 0x00571E move.l d0,$34(a2) */

    push_long(m, r, 0x00005726u);                                  /* 0x005722 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005726 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00572A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00572E clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x005732 clr.w $96(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005736 clr.w $9a(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x00573A clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x00573E clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005742 clr.w $a2(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005746 move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x00574C move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x98u));                      /* 0x005752 move.w $98(a2),$62(a2) */

    push_long(m, r, 0x0000575Cu);                                  /* 0x005758 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x00575C */

    wr16(m, a2 + 0x98u, rd16(m, a2 + 0x62u));                      /* 0x00575C move.w $62(a2),$98(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005762 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005766 jmp (a0) (stack untouched) */
}

/* ROM 0x00569C: check opponent attack/projectile proximity to enter standing guard (0x005FA4), continue guard (0x006008), or walk backward at -3/4 speed. */
int Kk_016BE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    r->pc = 0x0000569Cu;                                           /* 0x016BE2 jmp $569c.w */
    if ((rd8(m, a5 + 0x3161u) & 0x20u) != 0u) {                    /* 0x00569C..0x0056A2 btst.b #$5,$3161(a5) ; bne.b $56f6 */
        goto L_56F6;
    }
    if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                         /* 0x0056A4..0x0056A8 tst.b $2(a2) ; bmi.b $56f6 */
        goto L_56F6;
    }
    if ((rd8(m, a2 + 0u) & 0x10u) != 0u) {                         /* 0x0056AA..0x0056B0 btst.b #$4,$0(a2) ; beq.b $56d0 */
        if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u) != 0u) {         /* 0x0056B2..0x0056BC btst.b #$5,([$6c,a2]) ; bne.w $5fa4 */
            return Kk_005FA4(m, r);
        }
        push_long(m, r, 0x000056C4u);                              /* 0x0056C0 jsr $774e(pc) */
        if (Kk_00774E(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x00C0) {                /* 0x0056C4..0x0056C8 cmpi.w #$c0,d0 ; ble.w $5fa4 */
            return Kk_005FA4(m, r);
        }
        return sKk_006008(m, r);                                   /* 0x0056CC bra.w $6008 */
    }

    push_long(m, r, 0x000056D4u);                                  /* 0x0056D0 jsr $774e(pc) */
    if (Kk_00774E(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= 0x00C0) {                    /* 0x0056D4..0x0056DA cmpi.w #$c0,d0 ; bgt.b $56de ; bra.w $5fa4 */
        return Kk_005FA4(m, r);
    }

    push_long(m, r, 0x000056E2u);                                  /* 0x0056DE jsr $7722(pc) */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= 0x00C0) {                    /* 0x0056E2..0x0056E6 cmpi.w #$c0,d0 ; bgt.b $56f6 */
        if ((rd8(m, rd32(m, a2 + 0x6Cu)) & 0x20u) != 0u) {         /* 0x0056E8..0x0056F2 btst.b #$5,([$6c,a2]) ; bne.w $5fa4 */
            return Kk_005FA4(m, r);
        }
    }

L_56F6:
    wr16(m, a2 + 0x5Au, 0x0002u);                                  /* 0x0056F6 move.w #$2,$5a(a2) */
    d0 = rd32(m, a2 + 0x44u);                                      /* 0x0056FC move.l $44(a2),d0 */
    d1 = d0;                                                       /* 0x005700 move.l d0,d1 */
    d1 >>= 2;                                                      /* 0x005702 lsr.l #$2,d1 */
    d0 = d0 - d1;                                                  /* 0x005704 sub.l d1,d0 */
    d0 = (uint32_t)(0u - d0);                                      /* 0x005706 neg.l d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    return sKk_005708(m, r);
}
