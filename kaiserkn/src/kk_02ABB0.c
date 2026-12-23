/* ROM 0x02ABB0: walk until the opponent is at the distance D0.w (high word of D0 = frame limit): forward (command 2) when nearer, back (command 1) when farther; D0 = -1 reached, 0 time over or stopped by a status bit or by the range callback A2+0x100. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* per-fighter AI callbacks: A2+0x100 holds the range check that each fighter's AI stored there (move.l #x, $100(a2)).
 * No direct caller was found that gets here with 0x02DAD0, 0x03107A, 0x033896 or 0x03BBC8. */
static int callback(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    r->pc = fn;
    switch (fn) {
    case 0x02A516u: r->d[0] = 0xFFFFFFFFu; r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u); r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0; /* 0x02A516 moveq #-1,d0 */
    case 0x02A518u: r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;   /* 0x02A518 rts */
    case 0x02B3E6u: return Kk_02B3E6(m, r);
    case 0x02B3A0u: return Kk_02B3A0(m, r);
    case 0x02C5EEu: return Kk_02C5EE(m, r);
    case 0x02DAD0u: return Kk_02DAD0(m, r);
    case 0x02EF0Cu: return Kk_02EF0C(m, r);
    case 0x030326u: return Kk_030326(m, r);
    case 0x03107Au: return Kk_03107A(m, r);
    case 0x033896u: return Kk_033896(m, r);
    case 0x036D42u: return Kk_036D42(m, r);
    case 0x038128u: return Kk_038128(m, r);
    case 0x039304u: return Kk_039304(m, r);
    case 0x03A7F6u: return Kk_03A7F6(m, r);
    case 0x03A9A0u: return Kk_03A9A0(m, r);
    case 0x03BBC8u: return Kk_03BBC8(m, r);
    default: return -1;             /* the ROM stores no other value there */
    }
}

int Kk_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AB4Eu: goto L_02AB4E;
    case 0x02ABC6u: goto L_02ABC6;
    case 0x02ABFAu: goto L_02ABFA;
    case 0x02ABE6u: goto L_02ABE6;
    case 0x02AC1Au: goto L_02AC1A;
    case 0x02AB60u: goto L_02AB60;
    default: break;
    }
    if ((uint16_t)r->d[2] > (uint16_t)r->d[0]) goto L_02ABEC;        /* 0x02ABB0 cmp.w d0, d2 ; 0x02ABB2 bhi.b $2abec */
    if ((uint16_t)r->d[2] == (uint16_t)r->d[0]) goto L_02A516;       /* 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02ABB8 swap d0 */
    push_long(m, r, r->d[0]);                                        /* 0x02ABBA move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, 2u);                                    /* 0x02ABBC move.w #$2, $58(a2) */
L_02ABC2:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02ABC6u);                           /* 0x02ABC2 jsr $2a8a2(pc) */
L_02ABC6:
    if ((int16_t)r->d[2] < 0) goto L_02ABA2;                         /* 0x02ABC6 tst.w d2 ; 0x02ABC8 bmi.b $2aba2 */
    if ((uint16_t)r->d[2] >= rd16(m, r->a[7])) goto L_02A50A;        /* 0x02ABCA cmp.w (a7), d2 ; 0x02ABCC bcc.w $2a50a */
    wr16(m, r->a[7] + 2u, rd16(m, r->a[7] + 2u) - 1u);               /* 0x02ABD0 subq.w #$1, $2(a7) */
    if (rd16(m, r->a[7] + 2u) == 0u) goto L_02A4F4;                  /* 0x02ABD4 beq.w $2a4f4 */
    if ((r->d[7] & 0x30000u) != 0u) goto L_02A4F4;                   /* 0x02ABD8 bftst d7{14:2} ; 0x02ABDC bne.w $2a4f4 */
    push_long(m, r, 0x02ABE6u);                                      /* 0x02ABE0 jsr ([$100, a2]) */
    if (callback(m, r, rd32(m, r->a[2] + 0x100u)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                                /* the callback waits: the task goes on inside it */
    if (r->pc == 0x03A9A4u) return 0;                                /* 0x03A7F6 does not come back: its dispatcher 0x03A9A4 goes on */
L_02ABE6:
    if (r->d[0] == 0u) goto L_02A4F4;                                /* 0x02ABE6 beq.w $2a4f4 */
    goto L_02ABC2;                                                   /* 0x02ABEA bra.b $2abc2 */
L_02ABEC:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                        /* 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, 1u);                                    /* 0x02ABF0 move.w #$1, $58(a2) */
L_02ABF6:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02ABFAu);                           /* 0x02ABF6 jsr $2a8a2(pc) */
L_02ABFA:
    if ((int16_t)r->d[2] < 0) goto L_02ABA2;                         /* 0x02ABFA tst.w d2 ; 0x02ABFC bmi.b $2aba2 */
    if ((uint16_t)r->d[2] <= rd16(m, r->a[7])) goto L_02A50A;        /* 0x02ABFE cmp.w (a7), d2 ; 0x02AC00 bls.w $2a50a */
    wr16(m, r->a[7] + 2u, rd16(m, r->a[7] + 2u) - 1u);               /* 0x02AC04 subq.w #$1, $2(a7) */
    if (rd16(m, r->a[7] + 2u) == 0u) goto L_02A4F4;                  /* 0x02AC08 beq.w $2a4f4 */
    if ((r->d[7] & 0x30000u) != 0u) goto L_02A4F4;                   /* 0x02AC0C bftst d7{14:2} ; 0x02AC10 bne.w $2a4f4 */
    push_long(m, r, 0x02AC1Au);                                      /* 0x02AC14 jsr ([$100, a2]) */
    if (callback(m, r, rd32(m, r->a[2] + 0x100u)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                                /* the callback waits: the task goes on inside it */
    if (r->pc == 0x03A9A4u) return 0;                                /* 0x03A7F6 does not come back: its dispatcher 0x03A9A4 goes on */
L_02AC1A:
    if (r->d[0] == 0u) goto L_02A4F4;                                /* 0x02AC1A beq.w $2a4f4 */
    goto L_02ABF6;                                                   /* 0x02AC1E bra.b $2abf6 */
L_02A4F4:
    r->a[7] += 4u;                                                   /* 0x02A4F4 addq.l #$4, a7 */
    r->d[0] = 0u;                                                    /* 0x02A4F6 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A4F8 rts */
    r->a[7] += 4u;
    return 0;
L_02A500:
    r->d[0] = 0u;                                                    /* 0x02A500 moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A502 rts */
    r->a[7] += 4u;
    return 0;
L_02A50A:
    r->a[7] += 4u;                                                   /* 0x02A50A addq.l #$4, a7 */
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A50C moveq #$ff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A50E rts */
    r->a[7] += 4u;
    return 0;
L_02A516:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A516 moveq #$ff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A518 rts */
    r->a[7] += 4u;
    return 0;
L_02AB4A:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AB4Eu);                           /* 0x02AB4A jsr $2a8a2(pc) */
L_02AB4E:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x02AB4E subq.w #$1, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_02A516;                      /* 0x02AB50 beq.w $2a516 */
    if ((int16_t)r->d[2] < 0) goto L_02A500;                         /* 0x02AB54 tst.w d2 ; 0x02AB56 bmi.w $2a500 */
    push_long(m, r, 0x02AB60u);                                      /* 0x02AB5A jsr ([$100, a2]) */
    if (callback(m, r, rd32(m, r->a[2] + 0x100u)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                                /* the callback waits: the task goes on inside it */
    if (r->pc == 0x03A9A4u) return 0;                                /* 0x03A7F6 does not come back: its dispatcher 0x03A9A4 goes on */
L_02AB60:
    if (r->d[0] == 0u) goto L_02A500;                                /* 0x02AB60 beq.w $2a500 */
    goto L_02AB4A;                                                   /* 0x02AB64 bra.b $2ab4a */
L_02ABA2:
    r->d[1] = rd32(m, r->a[7]);                                      /* 0x02ABA2 move.l (a7)+, d1 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02ABA4 clr.w $58(a2) */
    goto L_02AB4A;                                                   /* 0x02ABA8 bra.b $2ab4a */
}
