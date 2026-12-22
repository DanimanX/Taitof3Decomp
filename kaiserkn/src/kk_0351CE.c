/* ROM 0x0351CE: AI handlers 0x0351CE-0x03523B (beq 0351E2), ending in 0x0337C8, 0x0338FE, 0x035242 */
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

int Kk_0351CE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03520Au: goto L_03520A;
    case 0x035220u: goto L_035220;
    case 0x03522Eu: goto L_03522E;
    default: goto L_0351CE;
    }

L_0351CE:
    push_long(m, r, 0x0351D4u);                                        /* 0x0351CE jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0338FEu);           /* 0x0351D4 beq.w $338fe */
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0351D8 clr.w $138(a2) */
    if (rd16(m, r->a[3] + 0x56u) != 6u) {                              /* 0x0351DC cmpi.w #$6, $56(a3); 0x0351E2 beq.w $351fa */
        if ((uint16_t)r->d[2] < 0x60u) goto L_035224;                  /* 0x0351E6 cmpi.w #$60, d2; 0x0351EA bcs.w $35224 */
        if ((uint16_t)r->d[2] < 0xA0u) goto L_035232;                  /* 0x0351EE cmpi.w #$a0, d2; 0x0351F2 bcs.w $35232 */
        goto L_035216;                                                 /* 0x0351F6 bra.w $35216 */
    }
L_0351FA:
    push_long(m, r, 0x035200u);                                        /* 0x0351FA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x035200 clr.w $58(a2) */
    push_long(m, r, 0x03520Au);                                        /* 0x035204 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03520A:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x03520A btst.b #$1d, d6; 0x03520E beq.w $337c8 */
    goto L_0351FA;                                                     /* 0x035212 bra.w $351fa */
L_035216:
    r->d[0] = set_word(r->d[0], 0x3Cu);                                /* 0x035216 move.w #$3c, d0 */
    push_long(m, r, 0x035220u);                                        /* 0x03521A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_035220:
    return leave(r, 0x0337C8u);                                        /* 0x035220 bra.w $337c8 */
L_035224:
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x035224 move.w #$1f, d0 */
    push_long(m, r, 0x03522Eu);                                        /* 0x035228 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03522E:
    return leave(r, 0x0337C8u);                                        /* 0x03522E bra.w $337c8 */
L_035232:
    r->a[0] = 0x03523Cu;                                               /* 0x035232 lea.l $3523c.l, a0 */
    return leave(r, 0x035242u);                                        /* 0x035238 bra.w $35242 */
}
