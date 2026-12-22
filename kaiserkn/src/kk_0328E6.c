/* ROM 0x0328E6: AI handlers 0x0328E6-0x03295B (bmi 0328F0), ending in 0x030FBC, 0x030FFC, 0x032A46 */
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

int Kk_0328E6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032930u: goto L_032930;
    case 0x032958u: goto L_032958;
    default: goto L_0328E6;
    }

L_0328E6:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x0328E6 clr.w $138(a2) */
    push_long(m, r, 0x0328F0u);                                        /* 0x0328EA jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((int16_t)r->d[0] >= 0) {                                       /* 0x0328F0 bmi.w $328fe */
        wr16(m, r->a[2] + 0x13Bu, 0x60u);                              /* 0x0328F4 move.w #$60, $13b(a2) */
        return leave(r, 0x030FBCu);                                    /* 0x0328FA bra.w $30fbc */
    }
    if ((uint16_t)r->d[2] >= 0x80u) {                                  /* 0x0328FE cmpi.w #$80, d2; 0x032902 bcs.b $32910 */
        push_long(m, r, 0x032908u);                                    /* 0x032904 jsr $1ff4.w */
        if (s_001FF4(m, r) < 0) return -1;
        if ((int16_t)r->d[0] >= 0) {                                   /* 0x032908 btst.b #$0, d0; 0x03290C bmi.b $32910 */
            goto L_03291A;                                             /* 0x03290E bra.b $3291a */
        }
    }
    r->a[0] = 0x03295Cu;                                               /* 0x032910 lea.l $3295c.l, a0 */
    return leave(r, 0x032A46u);                                        /* 0x032916 bra.w $32a46 */
L_03291A:
    r->a[0] = 0x032962u;                                               /* 0x03291A lea.l $32962.l, a0 */
L_032920:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032920 clr.w $58(a2) */
    push_long(m, r, 0x03292Au);                                        /* 0x032924 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x032930u);                                        /* 0x03292A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032930:
    if (rd16(m, r->a[2] + 0x138u) == 0xFu) return leave(r, 0x030FFCu); /* 0x032930 cmpi.w #$f, $138(a2); 0x032936 beq.w $30ffc */
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x030FBCu);             /* 0x03293A tst.l d6; 0x03293C bpl.w $30fbc */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_032920;      /* 0x032940 cmp.w $2(a0), d2; 0x032944 bhi.w $32920 */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_032920;      /* 0x032948 cmp.w $4(a0), d3; 0x03294C bhi.w $32920 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x032950 move.w (a0), d0 */
    push_long(m, r, 0x032958u);                                        /* 0x032952 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032958:
    return leave(r, 0x030FBCu);                                        /* 0x032958 bra.w $30fbc */
}
