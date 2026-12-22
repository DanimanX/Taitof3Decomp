/* ROM 0x03B372: AI handlers 0x03B372-0x03B3FB (reached by call 0x03B372), ending in 0x02A96A, 0x03A03E, 0x03A5CC */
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

int Kk_03B372(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B390u: goto L_03B390;
    case 0x03B3C2u: goto L_03B3C2;
    case 0x03B3FAu: goto L_03B3FA;
    default: goto L_03B372;
    }

L_03B372:
    push_long(m, r, 0x03B378u);                                        /* 0x03B372 jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03B692u);           /* 0x03B378 beq.w $3b692 */
    push_long(m, r, 0x03B380u);                                        /* 0x03B37C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x8000u;                              /* 0x03B380 subi.w #$8000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x8000u));
    if (borrow) goto L_03B3C4;                                         /* 0x03B384 bcs.w $3b3c4 */
L_03B388:
    r->d[0] = 0xAu;                                                    /* 0x03B388 moveq #$a, d0 */
    push_long(m, r, 0x03B390u);                                        /* 0x03B38A jsr $2ad9e.l */
    return leave(r, 0x02AD9Eu);
L_03B390:
    if ((uint16_t)r->d[1] <= 0x48u) goto L_03B3C4;                     /* 0x03B390 cmpi.w #$48, d1; 0x03B394 bls.b $3b3c4 */
    if ((uint16_t)r->d[1] <= 0x66u) {                                  /* 0x03B396 cmpi.w #$66, d1; 0x03B39A bhi.b $3b3aa */
        if ((uint16_t)r->d[0] <= 0x28u) {                              /* 0x03B39C cmpi.w #$28, d0; 0x03B3A0 bhi.b $3b3aa */
            r->d[0] = 0x19u;                                           /* 0x03B3A2 moveq #$19, d0 */
            return leave(r, 0x02A96Au);                                /* 0x03B3A4 jmp $2a96a.l */
        }
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x03A03Eu);    /* 0x03B3AA tst.w $5c(a3); 0x03B3AE beq.w $3a03e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B3B2 clr.w $58(a2) */
    push_long(m, r, 0x03B3BCu);                                        /* 0x03B3B6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03B3C2u);                                        /* 0x03B3BC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B3C2:
    goto L_03B388;                                                     /* 0x03B3C2 bra.b $3b388 */
L_03B3C4:
    borrow = (uint16_t)r->d[0] < 0xAAAAu;                              /* 0x03B3C4 subi.w #$aaaa, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xAAAAu));
    if (borrow) return leave(r, 0x03A684u);                            /* 0x03B3C8 bcs.w $3a684 */
L_03B3CC:
    if ((uint16_t)r->d[3] <= 0x46u) {                                  /* 0x03B3CC cmpi.w #$46, d3; 0x03B3D0 bhi.b $3b3e2 */
        if ((int16_t)r->d[2] >= 0x90) return leave(r, 0x03A65Au);      /* 0x03B3D2 cmpi.w #$90, d2; 0x03B3D6 bge.w $3a65a */
        if ((uint16_t)r->d[2] <= 0x58u) return leave(r, 0x03A5CCu);    /* 0x03B3DA cmpi.w #$58, d2; 0x03B3DE bls.w $3a5cc */
    }
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x03A03Eu);    /* 0x03B3E2 tst.w $5c(a3); 0x03B3E6 beq.w $3a03e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B3EA clr.w $58(a2) */
    push_long(m, r, 0x03B3F4u);                                        /* 0x03B3EE jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03B3FAu);                                        /* 0x03B3F4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B3FA:
    goto L_03B3CC;                                                     /* 0x03B3FA bra.b $3b3cc */
}
