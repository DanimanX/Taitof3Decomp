/* ROM 0x036022: AI handlers 0x036022-0x036079 (bcs 036026), ending in 0x0337C8 */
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

int Kk_036022(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03605Au: goto L_03605A;   /* other entry of this span */
    case 0x036036u: goto L_036036;
    case 0x03604Cu: goto L_03604C;
    case 0x036072u: goto L_036072;
    default: goto L_036022;
    }

L_036022:
    if ((uint16_t)r->d[2] < 0xB0u) goto L_036042;                      /* 0x036022 cmpi.w #$b0, d2; 0x036026 bcs.w $36042 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x03602A move.w #$1, $58(a2) */
    push_long(m, r, 0x036036u);                                        /* 0x036030 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_036036:
    if (rd16(m, r->a[2] + 0x138u) == 0u) return leave(r, 0x0337C8u);   /* 0x036036 tst.w $138(a2); 0x03603A beq.w $337c8 */
    goto L_036022;                                                     /* 0x03603E bra.w $36022 */
L_036042:
    r->d[0] = set_word(r->d[0], 0x10u);                                /* 0x036042 move.w #$10, d0 */
    push_long(m, r, 0x03604Cu);                                        /* 0x036046 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03604C:
    if (rd16(m, r->a[3] + 0x5Cu) == 5u) goto L_036022;                 /* 0x03604C cmpi.w #$5, $5c(a3); 0x036052 beq.w $36022 */
    return leave(r, 0x0337C8u);                                        /* 0x036056 bra.w $337c8 */
L_03605A:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x03605A clr.w $138(a2) */
    push_long(m, r, 0x036062u);                                        /* 0x03605E jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));             /* 0x036062 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x036066 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x03607Au + (uint32_t)(int16_t)r->d[0])); /* 0x036068 move.w $3607a(pc, d0.w), d0 */
    push_long(m, r, 0x036072u);                                        /* 0x03606C jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_036072:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x036072 clr.w $138(a2) */
    return leave(r, 0x0337C8u);                                        /* 0x036076 bra.w $337c8 */
}
