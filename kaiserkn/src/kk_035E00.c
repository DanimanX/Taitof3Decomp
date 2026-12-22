/* ROM 0x035E00: AI handlers 0x035E00-0x035F21 (bmi 035E2E), ending in 0x0337C8, 0x0338FE, 0x033ADC */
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

/* handlers of this file that a table can jump to */
static int is_entry(uint32_t pc)
{
    return pc == 0x035E00u
        || pc == 0x035EE2u;
}

int Kk_035E00(const f3mem_t *m, f3regs_t *r)
{
dispatch:
    switch (r->pc) {
    case 0x035EE2u: goto L_035EE2;   /* other entry of this span */
    case 0x035E38u: goto L_035E38;
    case 0x035E4Eu: goto L_035E4E;
    case 0x035E64u: goto L_035E64;
    case 0x035E7Au: goto L_035E7A;
    case 0x035E9Au: goto L_035E9A;
    case 0x035ED0u: goto L_035ED0;
    case 0x035EDEu: goto L_035EDE;
    default: goto L_035E00;
    }

L_035E00:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x035E00 clr.w $138(a2) */
    push_long(m, r, 0x035E0Au);                                        /* 0x035E04 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x035E0A beq.w $338fe */
    push_long(m, r, 0x035E12u);                                        /* 0x035E0E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) == 0u) goto L_035E52;                         /* 0x035E12 btst.b #$0, d0; 0x035E16 beq.w $35e52 */
    if ((uint16_t)r->d[2] > 0x80u) goto L_035E52;                      /* 0x035E1A cmpi.w #$80, d2; 0x035E1E bhi.w $35e52 */
    if ((uint16_t)r->d[2] > 0x4Cu) goto L_035E6E;                      /* 0x035E22 cmpi.w #$4c, d2; 0x035E26 bhi.w $35e6e */
L_035E2A:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_035E3C;          /* 0x035E2A tst.l $3c(a3); 0x035E2E bmi.w $35e3c */
    push_long(m, r, 0x035E38u);                                        /* 0x035E32 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035E38:
    goto L_035E2A;                                                     /* 0x035E38 bra.w $35e2a */
L_035E3C:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x033ADCu);     /* 0x035E3C btst.b #$1f, d6; 0x035E40 beq.w $33adc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x035E44 clr.w $58(a2) */
    push_long(m, r, 0x035E4Eu);                                        /* 0x035E48 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035E4E:
    goto L_035E3C;                                                     /* 0x035E4E bra.w $35e3c */
L_035E52:
    push_long(m, r, 0x035E56u);                                        /* 0x035E52 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x035E56 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x2Fu));          /* 0x035E5A addi.w #$2f, d0 */
    push_long(m, r, 0x035E64u);                                        /* 0x035E5E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035E64:
    wr16(m, r->a[2] + 0x13Au, 0x60u);                                  /* 0x035E64 move.w #$60, $13a(a2) */
    return leave(r, 0x0337C8u);                                        /* 0x035E6A bra.w $337c8 */
L_035E6E:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x035E6E move.w #$1, $58(a2) */
    push_long(m, r, 0x035E7Au);                                        /* 0x035E74 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035E7A:
    if ((int16_t)rd16(m, r->a[3] + 0x3Cu) >= 0) {                      /* 0x035E7A tst.w $3c(a3); 0x035E7E bmi.w $35e8e */
        if ((uint16_t)r->d[2] < 0x4Cu) goto L_035E3C;                  /* 0x035E82 cmpi.w #$4c, d2; 0x035E86 bcs.w $35e3c */
        goto L_035E6E;                                                 /* 0x035E8A bra.w $35e6e */
    }
L_035E8E:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x035E8E move.w #$1, $58(a2) */
    push_long(m, r, 0x035E9Au);                                        /* 0x035E94 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035E9A:
    if ((r->d[6] & 0x80000000u) != 0u) {                               /* 0x035E9A btst.b #$1f, d6; 0x035E9E beq.w $35eae */
        if ((uint16_t)r->d[2] < 0x4Cu) goto L_035E3C;                  /* 0x035EA2 cmpi.w #$4c, d2; 0x035EA6 bcs.w $35e3c */
        goto L_035E8E;                                                 /* 0x035EAA bra.w $35e8e */
    }
    if ((uint16_t)r->d[2] <= 0xA0u) {                                  /* 0x035EAE cmpi.w #$a0, d2; 0x035EB2 bhi.w $35ec2 */
        if ((uint16_t)r->d[2] > 0x72u) goto L_035ED4;                  /* 0x035EB6 cmpi.w #$72, d2; 0x035EBA bhi.w $35ed4 */
        return leave(r, 0x033ADCu);                                    /* 0x035EBE bra.w $33adc */
    }
L_035EC2:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x035EC2 btst.b #$1d, d6; 0x035EC6 beq.w $337c8 */
    push_long(m, r, 0x035ED0u);                                        /* 0x035ECA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035ED0:
    goto L_035EC2;                                                     /* 0x035ED0 bra.w $35ec2 */
L_035ED4:
    r->d[0] = set_word(r->d[0], 0x10u);                                /* 0x035ED4 move.w #$10, d0 */
    push_long(m, r, 0x035EDEu);                                        /* 0x035ED8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035EDE:
    return leave(r, 0x0337C8u);                                        /* 0x035EDE bra.w $337c8 */
L_035EE2:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x035EE2 clr.w $138(a2) */
    push_long(m, r, 0x035EECu);                                        /* 0x035EE6 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x035EEC beq.w $338fe */
    if ((uint16_t)r->d[2] <= 0xB5u) {                                  /* 0x035EF0 cmpi.w #$b5, d2; 0x035EF4 bhi.w $35efc */
        goto L_035F04;                                                 /* 0x035EF8 bra.w $35f04 */
    }
    r->a[0] = 0x035F22u;                                               /* 0x035EFC lea.l $35f22(pc), a0 */
    goto L_035F08;                                                     /* 0x035F00 bra.w $35f08 */
L_035F04:
    r->a[0] = 0x035F42u;                                               /* 0x035F04 lea.l $35f42(pc), a0 */
L_035F08:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x035F08 move.l a0, $134(a2) */
    push_long(m, r, 0x035F10u);                                        /* 0x035F0C jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x035F10 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x035F14 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x035F16 add.w d0, d0 */
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x035F18 movea.l $134(a2), a0 */
    r->a[1] = rd32(m, r->a[0] + (uint32_t)(int16_t)r->d[0]);           /* 0x035F1C movea.l (a0, d0.w), a1 */
    r->pc = r->a[1];                                                   /* 0x035F20 jmp (a1) */
    if (is_entry(r->pc)) goto dispatch;
    return 0;
}
