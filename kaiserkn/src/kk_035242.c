/* ROM 0x035242: AI handlers 0x035242-0x03539D (bra 035238), ending in 0x0337C8, 0x0338FE, 0x033AE4 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_035242(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035280u: goto L_035280;   /* other entry of this span */
    case 0x0352E6u: goto L_0352E6;   /* other entry of this span */
    case 0x035252u: goto L_035252;
    case 0x03527Cu: goto L_03527C;
    case 0x0352BAu: goto L_0352BA;
    case 0x0352D4u: goto L_0352D4;
    case 0x035310u: goto L_035310;
    case 0x035324u: goto L_035324;
    case 0x03534Cu: goto L_03534C;
    case 0x035376u: goto L_035376;
    case 0x03538Au: goto L_03538A;
    default: goto L_035242;
    }

L_035242:
    push_long(m, r, 0x035248u);                                        /* 0x035242 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x035248 clr.w $58(a2) */
    push_long(m, r, 0x035252u);                                        /* 0x03524C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035252:
    if (rd16(m, r->a[3] + 0x5Au) == 0xCu) return leave(r, 0x035B8Cu);  /* 0x035252 cmpi.w #$c, $5a(a3); 0x035258 beq.w $35b8c */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x03525C btst.b #$1d, d6; 0x035260 beq.w $337c8 */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_035242;      /* 0x035264 cmp.w $2(a0), d2; 0x035268 bhi.w $35242 */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_035242;      /* 0x03526C cmp.w $4(a0), d3; 0x035270 bhi.w $35242 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x035274 move.w (a0), d0 */
    push_long(m, r, 0x03527Cu);                                        /* 0x035276 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03527C:
    return leave(r, 0x0337C8u);                                        /* 0x03527C bra.w $337c8 */
L_035280:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x035280 clr.w $138(a2) */
    push_long(m, r, 0x03528Au);                                        /* 0x035284 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x03528A beq.w $338fe */
    if ((uint16_t)r->d[2] >= 0x86u) {                                  /* 0x03528E cmpi.w #$86, d2; 0x035292 bcs.w $3529a */
        goto L_03529E;                                                 /* 0x035296 bra.w $3529e */
    }
    goto L_0352C4;                                                     /* 0x03529A bra.w $352c4 */
L_03529E:
    push_long(m, r, 0x0352A2u);                                        /* 0x03529E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_0352C4;                         /* 0x0352A2 btst.b #$0, d0; 0x0352A6 beq.w $352c4 */
    goto L_0352AE;                                                     /* 0x0352AA bra.w $352ae */
L_0352AE:
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x0352AE move.w #$1b, $58(a2) */
    push_long(m, r, 0x0352BAu);                                        /* 0x0352B4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0352BA:
    if ((r->d[6] & 0x20000000u) != 0u) goto L_0352AE;                  /* 0x0352BA btst.b #$1d, d6; 0x0352BE bne.b $352ae */
    return leave(r, 0x0337C8u);                                        /* 0x0352C0 bra.w $337c8 */
L_0352C4:
    push_long(m, r, 0x0352CAu);                                        /* 0x0352C4 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0352CA clr.w $58(a2) */
    push_long(m, r, 0x0352D4u);                                        /* 0x0352CE jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0352D4:
    if ((r->d[6] & 0x20000000u) != 0u) goto L_0352C4;                  /* 0x0352D4 btst.b #$1d, d6; 0x0352D8 bne.b $352c4 */
    if ((uint16_t)r->d[2] > 0x6Au) return leave(r, 0x0337C8u);         /* 0x0352DA cmpi.w #$6a, d2; 0x0352DE bhi.w $337c8 */
    return leave(r, 0x033AE4u);                                        /* 0x0352E2 bra.w $33ae4 */
L_0352E6:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0352E6 clr.w $138(a2) */
    push_long(m, r, 0x0352F0u);                                        /* 0x0352EA jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x0352F0 beq.w $338fe */
    push_long(m, r, 0x0352FAu);                                        /* 0x0352F4 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03537E;                        /* 0x0352FA beq.w $3537e */
    push_long(m, r, 0x035304u);                                        /* 0x0352FE jsr $1ff4.l */
    if (s_001FF4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) goto L_035314;                        /* 0x035304 bne.b $35314 */
    r->d[0] = set_word(r->d[0], 0x2Fu);                                /* 0x035306 move.w #$2f, d0 */
    push_long(m, r, 0x035310u);                                        /* 0x03530A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035310:
    return leave(r, 0x0337C8u);                                        /* 0x035310 bra.w $337c8 */
L_035314:
    push_long(m, r, 0x03531Au);                                        /* 0x035314 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03531A clr.w $58(a2) */
    push_long(m, r, 0x035324u);                                        /* 0x03531E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035324:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) {                              /* 0x035324 cmpi.w #$2, $5c(a3); 0x03532A beq.b $3533a */
        if ((r->d[6] & 0x20000000u) != 0u) goto L_035314;              /* 0x03532C btst.b #$1d, d6; 0x035330 bne.b $35314 */
        if ((uint16_t)r->d[2] > 0x60u) return leave(r, 0x0337C8u);     /* 0x035332 cmpi.w #$60, d2; 0x035336 bhi.w $337c8 */
    }
L_03533A:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_035358;          /* 0x03533A tst.l $3c(a3); 0x03533E bmi.b $35358 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x035340 move.w #$1, $58(a2) */
    push_long(m, r, 0x03534Cu);                                        /* 0x035346 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03534C:
    if ((uint16_t)r->d[2] >= 0x40u) {                                  /* 0x03534C cmpi.w #$40, d2; 0x035350 bcs.b $35358 */
        if ((r->d[6] & 0x80000000u) != 0u) goto L_03533A;              /* 0x035352 btst.b #$1f, d6; 0x035356 bne.b $3533a */
    }
L_035358:
    r->d[0] = 0xFBFB0000u;                                             /* 0x035358 move.l #$fbfb0000, d0 */
    if ((rd8(m, r->a[2] + 0xDu) & 0x1u) != 0u) {                       /* 0x03535E btst.b #$0, $d(a2); 0x035364 beq.b $3536c */
        r->d[0] = 0xF7F70000u;                                         /* 0x035366 move.l #$f7f70000, d0 */
    }
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x03536C move.w #$9, d0 */
    push_long(m, r, 0x035376u);                                        /* 0x035370 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035376:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x035376 clr.w $138(a2) */
    return leave(r, 0x0337C8u);                                        /* 0x03537A bra.w $337c8 */
L_03537E:
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x03537E move.w #$1b, $58(a2) */
    push_long(m, r, 0x03538Au);                                        /* 0x035384 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03538A:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x03538A btst.b #$1d, d6; 0x03538E beq.w $337c8 */
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x035392 btst.b #$1f, d6; 0x035396 beq.w $337c8 */
    return leave(r, 0x0354B4u);                                        /* 0x03539A bra.w $354b4 */
}
