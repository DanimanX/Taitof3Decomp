/* ROM 0x032E1A: AI handlers 0x032E1A-0x032EA9 (bmi 032CCC), ending in 0x030FBC, 0x032C46, 0x0336D0 */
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

int Kk_032E1A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032E4Cu: goto L_032E4C;
    case 0x032E8Eu: goto L_032E8E;
    case 0x032E9Cu: goto L_032E9C;
    case 0x032EA6u: goto L_032EA6;
    default: goto L_032E1A;
    }

L_032E1A:
    push_long(m, r, 0x032E1Eu);                                        /* 0x032E1A jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    if ((r->d[0] & 0x1u) != 0u) {                                      /* 0x032E1E btst.b #$0, d0; 0x032E22 beq.w $32e2a */
        goto L_032E72;                                                 /* 0x032E26 bra.w $32e72 */
    }
    if ((r->d[7] & 0x10000u) == 0u) {                                  /* 0x032E2A btst.b #$10, d7; 0x032E2E bne.w $32e4c */
        if ((r->d[7] & 0x20000u) == 0u) {                              /* 0x032E32 btst.b #$11, d7; 0x032E36 bne.w $32e4c */
            if ((uint16_t)r->d[2] <= 0x80u) {                          /* 0x032E3A cmpi.w #$80, d2; 0x032E3E bhi.w $32e4c */
                r->d[0] = set_word(r->d[0], 6u);                       /* 0x032E42 move.w #$6, d0 */
                push_long(m, r, 0x032E4Cu);                            /* 0x032E46 jsr $2aa3c.l */
                return leave(r, 0x02AA3Cu);
            }
        }
    }
L_032E4C:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x032E4C btst.b #$1d, d6; 0x032E50 beq.w $30fbc */
    r->a[1] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x032E54 movea.l $2c(a2), a1 */
    if ((int8_t)rd8(m, r->a[1] + 1u) >= 0) {                           /* 0x032E58 tst.b $1(a1); 0x032E5C bmi.w $32e72 */
        push_long(m, r, 0x032E64u);                                    /* 0x032E60 jsr $1ff4.w */
        if (s_001FF4(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 5u));         /* 0x032E64 andi.w #$5, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));    /* 0x032E68 add.w d0, d0 */
        r->d[0] = set_word(r->d[0], rd16(m, 0x032EAAu + (uint32_t)(int16_t)r->d[0])); /* 0x032E6A move.w $32eaa(pc, d0.w), d0 */
        return leave(r, 0x03375Cu);                                    /* 0x032E6E bra.w $3375c */
    }
L_032E72:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x030FBCu);     /* 0x032E72 btst.b #$1d, d6; 0x032E76 beq.w $30fbc */
    if ((uint16_t)r->d[2] < 0xA0u) goto L_032E92;                      /* 0x032E7A cmpi.w #$a0, d2; 0x032E7E bcs.w $32e92 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x032E82 move.w #$1, $58(a2) */
    push_long(m, r, 0x032E8Eu);                                        /* 0x032E88 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032E8E:
    goto L_032E72;                                                     /* 0x032E8E bra.w $32e72 */
L_032E92:
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x032E92 move.w #$1f, d0 */
    push_long(m, r, 0x032E9Cu);                                        /* 0x032E96 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032E9C:
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x032E9C move.w #$6, d0 */
    push_long(m, r, 0x032EA6u);                                        /* 0x032EA0 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_032EA6:
    return leave(r, 0x030FBCu);                                        /* 0x032EA6 bra.w $30fbc */
}
