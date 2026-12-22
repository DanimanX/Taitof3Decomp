/* ROM 0x032FD8: when D2.w > 0xC0 and projectile flag A2[+0x2C][+1] is negative, exit to 0x030FBC if A2+0x138 == 0 or D6 bit 29 is clear. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_032FD8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032FF8u: goto L_032FF8;
    case 0x03301Cu: goto L_03301C;
    case 0x033038u: goto L_033038;
    case 0x03305Au: goto L_03305A;
    default: goto L_032FD8;
    }

L_032FD8:
    if ((uint16_t)r->d[2] > 0xC0u) goto L_033044;                      /* 0x032FD8 cmpi.w #$c0, d2; 0x032FDC bhi.w $33044 */
    r->a[0] = 0x031EECu;                                               /* 0x032FE0 lea.l $31eec.l, a0 */
    r->d[0] = set_word(r->d[0], 5u);                                   /* 0x032FE6 move.w #$5, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x032FEA swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x032FEC move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x032FEE move.l $2(a0), d1 */
    push_long(m, r, 0x032FF8u);                                        /* 0x032FF2 jsr $2aa50.l */
    return leave(r, 0x02AA50u);
L_032FF8:
    if ((uint16_t)r->d[2] > 0x80u) goto L_033044;                      /* 0x032FF8 cmpi.w #$80, d2; 0x032FFC bhi.w $33044 */
L_033000:
    if ((uint16_t)r->d[2] < 0x70u) goto L_033020;                      /* 0x033000 cmpi.w #$70, d2; 0x033004 bcs.w $33020 */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x033008 btst.b #$1d, d6; 0x03300C beq.w $30fbc */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x033010 move.w #$1, $58(a2) */
    push_long(m, r, 0x03301Cu);                                        /* 0x033016 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_03301C:
    goto L_033000;                                                     /* 0x03301C bra.w $33000 */
L_033020:
    push_long(m, r, 0x033024u);                                        /* 0x033020 jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x033024 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x033028 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03303Cu + (uint32_t)(int16_t)r->d[0])); /* 0x03302A move.w $3303c(pc, d0.w), d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x032C46u);           /* 0x03302E beq.w $32c46 */
    push_long(m, r, 0x033038u);                                        /* 0x033032 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_033038:
    return leave(r, 0x032F1Cu);                                        /* 0x033038 bra.w $32f1c */
L_033044:
    r->a[1] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x033044 movea.l $2c(a2), a1 */
    if ((int8_t)rd8(m, r->a[1] + 1u) < 0) return leave(r, 0x032F1Cu);  /* 0x033048 tst.b $1(a1); 0x03304C bmi.w $32f1c */
    r->d[0] = set_word(r->d[0], 0x2Eu);                                /* 0x033050 move.w #$2e, d0 */
    push_long(m, r, 0x03305Au);                                        /* 0x033054 jsr $2a96a.l */
    return leave(r, 0x02A96Au);
L_03305A:
    return leave(r, 0x032F1Cu);                                        /* 0x03305A bra.w $32f1c */
}
