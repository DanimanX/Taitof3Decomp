/* ROM 0x0164BA: fighter projectile move state (D6=0, move 0x49): initialize move via Kk_0066D0/Kk_007C16/Kk_0076F0, spawn projectile tasks via Kk_000C3E, step 0x0066DE until A2+0x5E is non-zero or yield via 0x000A86, then branch to 0x0110DC. */
#include "kk_auto.h"

/* 0x0066DE: local copy using fixed sKk_03C558 and yielding to 0x000A86 at 0x006902. */
static int sKk_0066DE_yield(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    return r->pc == 0x000A86u;   /* 1 = the frame wait was reached */
}

/* (not run in this copy, not counted here) */
static int spawn_proj(const f3mem_t *m, f3regs_t *r, uint32_t ptr_off, uint32_t ret_c3e, uint32_t ret_7c16)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = rd32(m, a2 + ptr_off);

    r->a[0] = a0;                                                  /* movea.l ptr_off(a2), a0 */
    wr32(m, a0 + 0x2Cu, a2);                                       /* move.l a2, $2c(a0) */
    wr8(m, a0 + 1u, 0x80u);                                        /* move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) != 6u)                                 /* cmpi.w #$6, $14(a2) ; beq */
        wr8(m, a0 + 1u, rd8(m, a0 + 1u) | 0x40u);                  /* bset.b #$6, $1(a0) */
    wr16(m, a0 + 4u, rd16(m, a2 + 4u));                            /* move.w $4(a2), $4(a0) */
    wr16(m, a0 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* move.w $c(a2), $c(a0) */
    wr16(m, a0 + 0x12u, rd16(m, a2 + 0x12u));                      /* move.w $12(a2), $12(a0) */
    wr16(m, a0 + 0x56u, (uint16_t)r->d[6]);                        /* move.w d6, $56(a0) */
    wr16(m, a0 + 0x14u, 0x001Fu);                                  /* move.w #$1f, $14(a0) */
    wr16(m, a0 + 0x1Au, 0u);                                       /* clr.w $1a(a0) */
    push_long(m, r, a0);                                           /* move.l a0, -(a7) */
    push_word(m, r, 0x001Fu);                                      /* move.w #$1f, -(a7) */
    push_long(m, r, ret_c3e);                                      /* jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* addq.l #$6, a7 */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 8u);                         /* bset.b #$3, $2(a2) */
    push_long(m, r, r->d[0]);                                      /* movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x008Eu);                          /* move.w #$8e, d0 */
    push_long(m, r, ret_7c16);                                     /* jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* movem.l (a7)+, d0 */
    r->a[7] += 4u;
    return 0;
}

int Kk_0164BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4;

    if (r->pc != 0x0164BAu)
        return -1;

    r->d[6] = 0u;                                                  /* 0x0164BA moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x0049u);                                  /* 0x0164BC move.w #$49, $5a(a2) */
    /* 0x0164C2 bra.b $164ea */
    push_long(m, r, 0x000164EEu);                                  /* 0x0164EA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;

    push_long(m, r, r->d[0]);                                      /* 0x0164EE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x002Fu);                          /* 0x0164F2 move.w #$2f, d0 */
    push_long(m, r, 0x000164FCu);                                  /* 0x0164F6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0164FC movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x016500 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x016504 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x016508 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01650C clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016510 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x016514 clr.w $9a(a2) */
    wr16(m, a2 + 0x5Cu, 1u);                                       /* 0x016518 move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01651E move.w #$b, $10(a2) */
    push_long(m, r, 0x00016528u);                                  /* 0x016524 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    r->d[7] = 0u;                                                  /* 0x016528 moveq #$0, d7 */

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x01652A..0x01652E tst.w $5e(a2) ; bne.w $16622 */
            /* 0x016622 (not run in this copy, not counted here: validated in another file) */
            wr8(m, a2 + 2u, rd8(m, a2 + 2u) & (uint8_t)~8u);       /* 0x016622 bclr.b #$3, $2(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x016628 clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x01662C clr.w $5e(a2) */
            r->pc = 0x000110DCu;                                   /* 0x016630 bra.w $110dc */
            return 0;
        }
        a4 = r->a[4];
        if ((rd8(m, a2 + 2u) & 8u) == 0u) {                        /* 0x016532..0x016538 btst.b #$3, $2(a2) ; bne.b $165a4 */
            if (rd8(m, a4 + 6u) != 0u) {                           /* 0x01653A..0x01653E tst.b $6(a4) ; beq.w $16612 */
                /* 0x016542 (not run in this copy, not counted here: validated in another file) */
                if (spawn_proj(m, r, 0x2Cu, 0x00016588u, 0x0001659Eu) < 0)
                    return -1;
            }
        } else if ((uint16_t)r->d[7] == 0u && rd8(m, a4 + 6u) == 2u) { /* 0x0165A4..0x0165AE */
            /* 0x0165B0 (not run in this copy, not counted here: validated in another file) */
            if (spawn_proj(m, r, 0x30u, 0x000165F6u, 0x0001660Cu) < 0)
                return -1;
            r->d[7] = 0xFFFFFFFFu;                                 /* 0x016610 moveq #$ff, d7 */
        }
        push_long(m, r, r->d[6]);                                  /* 0x016612 movem.l d6, -(a7) */
        push_long(m, r, 0x0001661Au);                              /* 0x016616 jsr $66de.w */
        {
            int rc = sKk_0066DE_yield(m, r);
            if (rc < 0)
                return -1;
            if (rc > 0)
                return 0;
        }
        r->d[6] = rd32(m, r->a[7]);                                /* 0x01661A movem.l (a7)+, d6 */
        r->a[7] += 4u;
    }
}
