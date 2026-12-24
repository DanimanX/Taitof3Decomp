/* ROM 0x017DF4: knock-back/launch state of fighter A2 (velocities in D5-D7): play the A4 script until its launch
 * frame, set the velocities, animate while rising, then fall until landed and jump to 0x005A74. */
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

int Kk_017DF4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x017E0Au: goto L_017E0A;
    case 0x017E04u: goto L_017E04;
    case 0x017E66u: goto L_017E66;
    case 0x017EAEu: goto L_017EAE;
    default: goto L_017DF4;
    }
L_017DF4:
    r->d[3] = 0xFFFFFFF0u;                                             /* 0x017DF4 moveq #$f0, d3 */
L_017DF6:
    if (rd8(m, r->a[4] + 0x06u) != 0u) goto L_017E0A;                  /* 0x017DF6..0x017DFA tst.b $6(a4) ; bne.b $17e0a */
    push_long(m, r, r->d[6]);                                          /* 0x017DFC movem.l d5-d6, -(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, 0x017E04u);                                        /* 0x017E00 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_017E04:
    r->d[5] = rd32(m, r->a[7]);                                        /* 0x017E04 movem.l (a7)+, d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    goto L_017DF6;                                                     /* 0x017E08 bra.b $17df6 */
L_017E0A:
    wr32(m, a2 + 0x34u, r->d[5]);                                      /* 0x017E0A move.l d5, $34(a2) */
    wr32(m, a2 + 0x38u, r->d[6]);                                      /* 0x017E0E move.l d6, $38(a2) */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                      /* 0x017E12 move.l d7, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFB000u);                                  /* 0x017E16 move.l #$ffffb000, $40(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                          /* 0x017E1E move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x017E24 move.w #$30, $a8(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_017E3A;             /* 0x017E2A..0x017E30 btst.b #$0, $c(a2) ; beq.b $17e3a */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x017E32 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x017E36 neg.l $38(a2) */
L_017E3A:
    if ((int16_t)rd16(m, a2 + 0x3Cu) < 0) goto L_017E68;               /* 0x017E3A..0x017E3E tst.w $3c(a2) ; bmi.b $17e68 */
    if ((int16_t)rd16(m, a2 + 0x5Au) < 0x59) goto L_017E62;            /* 0x017E40..0x017E46 cmpi.w #$59, $5a(a2) ; blt.b $17e62 */
    if (rd16(m, a2 + 0x62u) != 0x0016u) goto L_017E62;                 /* 0x017E48..0x017E4E cmpi.w #$16, $62(a2) ; bne.b $17e62 */
    if (play_sound(m, r, 0xADu, 0x017E5Eu) < 0) return -1;             /* 0x017E50..0x017E5E jsr $7c16.l, sound 0xAD */
L_017E62:
    push_long(m, r, 0x017E66u);                                        /* 0x017E62 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_017E66:
    goto L_017E3A;                                                     /* 0x017E66 bra.b $17e3a */
L_017E68:
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x017E68 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x017E6C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x017E70 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                                  /* 0x017E74 move.l #$ffffa000, $40(a2) */
    if ((int16_t)rd16(m, a2 + 0x5Au) >= 0x59) goto L_017EA4;           /* 0x017E7C..0x017E82 cmpi.w #$59, $5a(a2) ; bge.b $17ea4 */
    wr32(m, a2 + 0x34u, 0xFFFE0000u);                                  /* 0x017E84 move.l #$fffe0000, $34(a2) */
    wr32(m, a2 + 0x38u, 0x1000u);                                      /* 0x017E8C move.l #$1000, $38(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_017EA4;             /* 0x017E94..0x017E9A btst.b #$0, $c(a2) ; beq.b $17ea4 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x017E9C neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x017EA0 neg.l $38(a2) */
L_017EA4:
    if ((int32_t)rd32(m, a2 + 0x08u) <= 0) goto L_017EB0;              /* 0x017EA4..0x017EA8 tst.l $8(a2) ; ble.b $17eb0 */
    push_long(m, r, 0x017EAEu);                                        /* 0x017EAA jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_017EAE:
    goto L_017EA4;                                                     /* 0x017EAE bra.b $17ea4 */
L_017EB0:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x017EB0..0x017EB4 clr.w $5c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
