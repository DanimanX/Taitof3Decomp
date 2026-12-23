/* ROM 0x0164D8: fighter projectile move state (D6=3, move 0x4C): initialize move via Kk_0066D0/Kk_007C16/Kk_0076F0, spawn projectile tasks via Kk_000C3E, step 0x0066DE until A2+0x5E is non-zero or yield via 0x000A86, then branch to 0x0153A4. */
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

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_0164D8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[6] = 0x3u;                                                    /* 0x0164D8 moveq #$3, d6 */
    wr16(m, a2 + 0x5Au, 0x004Cu);                                      /* 0x0164DA..0x0164E0 move.w #$4c, $5a(a2) ; bra.b $164ea */
    goto L_0164EA;
L_0164EA:
    push_long(m, r, 0x0164EEu);                                        /* 0x0164EA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x2Fu, 0x0164FCu) < 0) return -1;             /* 0x0164EE..0x0164FC jsr $7c16.l, sound 0x2F */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x016500 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x016504 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x016508 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01650C clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x016510 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                           /* 0x016514 clr.w $9a(a2) */
    wr16(m, a2 + 0x5Cu, 0x0001u);                                      /* 0x016518 move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01651E move.w #$b, $10(a2) */
    push_long(m, r, 0x016528u);                                        /* 0x016524 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    r->d[7] = 0x0u;                                                    /* 0x016528 moveq #$0, d7 */
L_01652A:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_016622;                      /* 0x01652A..0x01652E tst.w $5e(a2) ; bne.w $16622 */
    if ((rd8(m, a2 + 0x02u) & 0x08u) != 0u) goto L_0165A4;             /* 0x016532..0x016538 btst.b #$3, $2(a2) ; bne.b $165a4 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_016612;                  /* 0x01653A..0x01653E tst.b $6(a4) ; beq.w $16612 */
    return tail(m, r, Kk_016542, 0x016542u);
L_0165A4:
    if ((uint16_t)r->d[7] != 0u) goto L_016612;                        /* 0x0165A4..0x0165A6 tst.w d7 ; bne.b $16612 */
    if (rd8(m, r->a[4] + 0x06u) != 0x02u) goto L_016612;               /* 0x0165A8..0x0165AE cmpi.b #$2, $6(a4) ; bne.b $16612 */
    return tail(m, r, Kk_0165B0, 0x0165B0u);
L_016612:
    push_long(m, r, r->d[6]);                                          /* 0x016612 movem.l d6, -(a7) */
    push_long(m, r, 0x01661Au);                                        /* 0x016616 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
    r->d[6] = rd32(m, r->a[7]);                                        /* 0x01661A movem.l (a7)+, d6 */
    r->a[7] += 4u;
    goto L_01652A;                                                     /* 0x01661E bra.w $1652a */
L_016622:
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xF7u));         /* 0x016622 bclr.b #$3, $2(a2) */
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x016628 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01662C..0x016630 clr.w $5e(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
}
