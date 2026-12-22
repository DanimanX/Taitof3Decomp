/* ROM 0x032F88: AI distance branch; <=0x60 queues anim 0x0C, <=0x80 queues anim 0x10, >0x80 with A3+0x62 > 5 queues anim 0x0C, else sets D0.w=0x28, updates A2+0x67 via 0x02A770, clears A2+0x58, and yields via 0x02A8A2 (0x000A86). */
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

int Kk_032F88(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032F72u: goto L_032F72;
    case 0x032F84u: goto L_032F84;
    case 0x032FBAu: goto L_032FBA;
    case 0x032FD4u: goto L_032FD4;
    default: goto L_032F88;
    }

L_032F54:
    if (rd16(m, r->a[3] + 0x62u) > 7u) goto L_032F7A;                  /* 0x032F54 cmpi.w #$7, $62(a3); 0x032F5A bhi.w $32f7a */
    push_long(m, r, r->d[0]);                                          /* 0x032F5E movem.l d0, -(a7) */
    push_long(m, r, 0x032F68u);                                        /* 0x032F62 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032F68 clr.w $58(a2) */
    push_long(m, r, 0x032F72u);                                        /* 0x032F6C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032F72:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x032F72 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x032F76 dbra d0, $32f54 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_032F54;                   /* 0x032F76 dbra d0, $32f54 */
L_032F7A:
    r->d[0] = set_word(r->d[0], 0xCu);                                 /* 0x032F7A move.w #$c, d0 */
    push_long(m, r, 0x032F84u);                                        /* 0x032F7E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032F84:
    { r->pc = 0x032F1Cu; return Kk_032F1C(m, r); }                     /* 0x032F84 bra.w $32f1c */
L_032F88:
    if ((uint16_t)r->d[2] <= 0x60u) goto L_032F7A;                     /* 0x032F88 cmpi.w #$60, d2; 0x032F8C bls.w $32f7a */
    if ((uint16_t)r->d[2] <= 0x80u) goto L_032FCA;                     /* 0x032F90 cmpi.w #$80, d2; 0x032F94 bls.w $32fca */
    r->d[0] = set_word(r->d[0], 0x28u);                                /* 0x032F98 move.w #$28, d0 */
L_032F9C:
    if (rd16(m, r->a[3] + 0x62u) > 5u) goto L_032F7A;                  /* 0x032F9C cmpi.w #$5, $62(a3); 0x032FA2 bhi.w $32f7a */
    push_long(m, r, r->d[0]);                                          /* 0x032FA6 movem.l d0, -(a7) */
    push_long(m, r, 0x032FB0u);                                        /* 0x032FAA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032FB0 clr.w $58(a2) */
    push_long(m, r, 0x032FBAu);                                        /* 0x032FB4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032FBA:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x032FBA movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x032FBE dbra d0, $32f9c */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_032F9C;                   /* 0x032FBE dbra d0, $32f9c */
    r->d[0] = set_word(r->d[0], 0x14u);                                /* 0x032FC2 move.w #$14, d0 */
    goto L_032F54;                                                     /* 0x032FC6 bra.w $32f54 */
L_032FCA:
    r->d[0] = set_word(r->d[0], 0x10u);                                /* 0x032FCA move.w #$10, d0 */
    push_long(m, r, 0x032FD4u);                                        /* 0x032FCE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_032FD4:
    { r->pc = 0x032F1Cu; return Kk_032F1C(m, r); }                     /* 0x032FD4 bra.w $32f1c */
}
