/* ROM 0x030E8E: AI handlers 0x030E8E-0x030F73 (targets of the jump table 0x0304D6), ending in 0x02FDDE */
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

int Kk_030E8E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030F64u: goto L_030F64;
    case 0x030EE8u: goto L_030EE8;   /* other entry of this span */
    case 0x030F1Cu: goto L_030F1C;   /* other entry of this span */
    case 0x030EC6u: goto L_030EC6;
    case 0x030ED2u: goto L_030ED2;
    case 0x030EE0u: goto L_030EE0;
    case 0x030F0Cu: goto L_030F0C;
    case 0x030F18u: goto L_030F18;
    case 0x030F46u: goto L_030F46;
    case 0x030F60u: goto L_030F60;
    default: goto L_030E8E;
    }

L_030E8E:
    push_long(m, r, 0x030E94u);                                        /* 0x030E8E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_030F64;                        /* 0x030E94 beq.w $30f64 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_030ECA;                 /* 0x030E98 tst.w $1a(a3); 0x030E9C bne.b $30eca */
    if ((int32_t)r->d[6] < 0) goto L_030ED6;                           /* 0x030E9E tst.l d6; 0x030EA0 bmi.w $30ed6 */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_030ED6;                   /* 0x030EA4 btst.b #$1a, d6; 0x030EA8 bne.b $30ed6 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                         /* 0x030EAA move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x030EAE btst.b #$0, $c(a2); 0x030EB4 beq.b $30eba */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                     /* 0x030EB6 move.b #$fb, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x030EBA swap d0 */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x030EBC move.w #$8, d0 */
    push_long(m, r, 0x030EC6u);                                        /* 0x030EC0 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030EC6:
    return leave(r, 0x02FDDEu);                                        /* 0x030EC6 bra.w $2fdde */
L_030ECA:
    r->d[0] = 6u;                                                      /* 0x030ECA moveq #$6, d0 */
    push_long(m, r, 0x030ED2u);                                        /* 0x030ECC jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_030ED2:
    return leave(r, 0x02FDDEu);                                        /* 0x030ED2 bra.w $2fdde */
L_030ED6:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030ED6 clr.w $58(a2) */
    push_long(m, r, 0x030EE0u);                                        /* 0x030EDA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030EE0:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x02FDDEu);             /* 0x030EE0 tst.l d6; 0x030EE2 bpl.w $2fdde */
    goto L_030ED6;                                                     /* 0x030EE6 bra.b $30ed6 */
L_030EE8:
    push_long(m, r, 0x030EEEu);                                        /* 0x030EE8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_030F64;                        /* 0x030EEE beq.w $30f64 */
L_030EF2:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xEu) return leave(r, 0x02FDDEu);  /* 0x030EF2 cmpi.w #$e, $5c(a3); 0x030EF8 bne.w $2fdde */
    if ((uint16_t)r->d[2] <= 0x8Cu) goto L_030F0E;                     /* 0x030EFC cmpi.w #$8c, d2; 0x030F00 bls.b $30f0e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030F02 clr.w $58(a2) */
    push_long(m, r, 0x030F0Cu);                                        /* 0x030F06 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030F0C:
    goto L_030EF2;                                                     /* 0x030F0C bra.b $30ef2 */
L_030F0E:
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x030F0E move.w #$33, d0 */
    push_long(m, r, 0x030F18u);                                        /* 0x030F12 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030F18:
    return leave(r, 0x02FDDEu);                                        /* 0x030F18 bra.w $2fdde */
L_030F1C:
    push_long(m, r, 0x030F22u);                                        /* 0x030F1C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_030F64;                        /* 0x030F22 beq.b $30f64 */
L_030F24:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x030F24 move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xEAu));          /* 0x030F28 addi.w #$ea, d0 */
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_030F48; /* 0x030F2C cmp.w $18(a3), d0; 0x030F30 ble.b $30f48 */
L_030F32:
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) return leave(r, 0x02FDDEu);  /* 0x030F32 cmpi.w #$f, $5c(a3); 0x030F38 bne.w $2fdde */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x030F3C clr.w $58(a2) */
    push_long(m, r, 0x030F46u);                                        /* 0x030F40 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030F46:
    goto L_030F24;                                                     /* 0x030F46 bra.b $30f24 */
L_030F48:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));             /* 0x030F48 move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));          /* 0x030F4C addi.w #$ec, d0 */
    if ((int16_t)r->d[0] < (int16_t)rd16(m, r->a[3] + 0x18u)) goto L_030F32; /* 0x030F50 cmp.w $18(a3), d0; 0x030F54 blt.b $30f32 */
    r->d[0] = set_word(r->d[0], 0xEu);                                 /* 0x030F56 move.w #$e, d0 */
    push_long(m, r, 0x030F60u);                                        /* 0x030F5A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_030F60:
    return leave(r, 0x02FDDEu);                                        /* 0x030F60 bra.w $2fdde */
L_030F64:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x030F64 move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x030F68 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x030F74u + (uint32_t)(int16_t)r->d[0])); /* 0x030F6A move.w $30f74(pc, d0.w), $11e(a2) */
    return leave(r, 0x02FDDEu);                                        /* 0x030F70 bra.w $2fdde */
}
