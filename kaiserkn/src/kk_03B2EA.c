/* ROM 0x03B2EA: AI handlers 0x03B2EA-0x03B367 (reached by call 0x03B16A), ending in 0x02A96A, 0x03A03E, 0x03A548 */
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

int Kk_03B2EA(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03B33Cu: goto L_03B33C;   /* other entry of this span */
    case 0x03B31Au: goto L_03B31A;
    default: goto L_03B2EA;
    }

L_03B2EA:
    if (rd16(m, r->a[3] + 0x5Cu) != 1u) return leave(r, 0x03A03Eu);    /* 0x03B2EA cmpi.w #$1, $5c(a3); 0x03B2F0 bne.w $3a03e */
    push_long(m, r, 0x03B2FAu);                                        /* 0x03B2F4 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] <= 0x40u) goto L_03B31C;                     /* 0x03B2FA cmpi.w #$40, d0; 0x03B2FE bls.w $3b31c */
    if ((uint16_t)r->d[0] > 0xFFFu) return leave(r, 0x03A03Eu);        /* 0x03B302 cmpi.w #$fff, d0; 0x03B306 bhi.w $3a03e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03B30A clr.w $58(a2) */
    push_long(m, r, 0x03B314u);                                        /* 0x03B30E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03B31Au);                                        /* 0x03B314 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03B31A:
    goto L_03B2EA;                                                     /* 0x03B31A bra.b $3b2ea */
L_03B31C:
    push_long(m, r, 0x03B320u);                                        /* 0x03B31C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x4000u;                              /* 0x03B320 subi.w #$4000, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x4000u));
    if (borrow) return leave(r, 0x03A636u);                            /* 0x03B324 bcs.w $3a636 */
    if ((uint16_t)r->d[2] <= 0x60u) return leave(r, 0x03A62Eu);        /* 0x03B328 cmpi.w #$60, d2; 0x03B32C bls.w $3a62e */
    if ((uint16_t)r->d[2] <= 0x88u) return leave(r, 0x03A632u);        /* 0x03B330 cmpi.w #$88, d2; 0x03B334 bls.w $3a632 */
    return leave(r, 0x03A62Au);                                        /* 0x03B338 bra.w $3a62a */
L_03B33C:
    push_long(m, r, 0x03B342u);                                        /* 0x03B33C jsr $39fc8.l */
    if (Kk_039FC8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x03B692u);           /* 0x03B342 beq.w $3b692 */
    push_long(m, r, 0x03B34Au);                                        /* 0x03B346 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x03B34A andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x03B34E beq.b $3b364 */
        if ((uint16_t)r->d[0] != 3u) {                                 /* 0x03B350 cmpi.w #$3, d0; 0x03B354 beq.b $3b364 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));     /* 0x03B356 andi.w #$1, d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1Cu));  /* 0x03B35A addi.w #$1c, d0 */
            return leave(r, 0x02A96Au);                                /* 0x03B35E jmp $2a96a.l */
        }
    }
    return leave(r, 0x03A65Au);                                        /* 0x03B364 jmp $3a65a(pc) */
}
