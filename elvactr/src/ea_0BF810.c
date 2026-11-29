/* ROM 0x0BF810: stack-arg dispatcher — (word at SP+8) is an unsigned index
 * below 12 selecting a handler from the 12-entry pointer table at 0x0BF836;
 * (long at SP+4) points at an object whose first word must be negative for
 * the handler to run. D0/A0 are preserved around the dispatch.
 *
 *   0BF810  cmpi.w #$c,$8(a7) ; bcc 0x0BF834
 *   0BF818  movem.l d0/a0,-(a7) ; a0 = long $c(a7) ; tst.w (a0) ; bpl 0xBF830
 *   0BF824  d0.w = word $10(a7) ; jsr ([$bf836,pc,d0.w*4])
 *   0BF830  movem.l (a7)+,d0/a0 ; rts
 *
 * Table 0x0BF836: 0 0xBF93A, 1 0xBF97A, 2 0xBF9BA, 3 0xBF9D4, 4-8 0xBF87A,
 * 9-11 0xBF906. */
#include "ea_auto.h"

/* 0x0BF9F0: clamp the word at A0+0x106 to at most 0x63, rts. */
static void h_bf9f0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if ((int16_t)rd16(m, a0 + 0x0106u) > 0x0063)    /* 0x0BF9F0 cmpi.w #$63 ; ble */
        wr16(m, a0 + 0x0106u, 0x0063u);             /* 0x0BF9F8 move.w #$63 */
    r->a[7] += 4u;                                  /* 0x0BF9FE rts */
}

/* 0x0BF9BA: +0x106(a0) += 5 (clamped), then queue the sound id pointed to by
 * 0x0C4E84. */
static void h_bf9ba(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr16(m, a0 + 0x0106u,
         (uint16_t)(rd16(m, a0 + 0x0106u) + 5u));   /* 0x0BF9BA addq.w #$5 */
    push_long(m, r, 0x000BF9C2u);                   /* 0x0BF9BE bsr $bf9f0 */
    h_bf9f0(m, r);
    a0 = rd32(m, 0x000C4E84u);                      /* 0x0BF9C2 movea.l $c4e84.l,a0 */
    r->a[0] = a0;
    push_word(m, r, rd16(m, a0));                   /* 0x0BF9C8 move.w (a0),-(a7) */
    push_long(m, r, 0x000BF9D2u);                   /* 0x0BF9CA jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                  /* 0x0BF9D0 addq.l #2,a7 */
    r->a[7] += 4u;                                  /* 0x0BF9D2 rts */
}

/* 0x0BF9D4: same, but +0x106(a0) += 0x0A. */
static void h_bf9d4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    wr16(m, a0 + 0x0106u,
         (uint16_t)(rd16(m, a0 + 0x0106u) + 0x000Au)); /* 0x0BF9D4 addi.w #$a */
    push_long(m, r, 0x000BF9DEu);                   /* 0x0BF9DA bsr $bf9f0 */
    h_bf9f0(m, r);
    a0 = rd32(m, 0x000C4E84u);                      /* 0x0BF9DE movea.l $c4e84.l,a0 */
    r->a[0] = a0;
    push_word(m, r, rd16(m, a0));                   /* 0x0BF9E4 move.w (a0),-(a7) */
    push_long(m, r, 0x000BF9ECu);                   /* 0x0BF9E6 jsr $2f3a.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                  /* 0x0BF9EC addq.l #2,a7 */
    r->a[7] += 4u;                                  /* 0x0BF9EE rts */
}

int Ea_0BF810(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t idx = rd16(m, sp + 8u);                /* 0x0BF810 $8(a7) */
    uint32_t a0;

    if (idx >= 12u) {                               /* 0x0BF816 bcc 0x0BF834 */
        r->a[7] = sp + 4u;                          /* 0x0BF834 rts */
        return 0;
    }

    /* 0x0BF818 movem.l d0/a0,-(a7) : lowest address holds D0 */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[0]);

    a0 = rd32(m, sp + 4u);                          /* 0x0BF81C movea.l $c(a7),a0 */
    r->a[0] = a0;

    if ((int16_t)rd16(m, a0) < 0) {                 /* 0x0BF820 tst.w (a0) ; 0x0BF822 bpl */
        r->d[0] = set_word(r->d[0], rd16(m, sp + 8u)); /* 0x0BF824 move.w $10(a7),d0 */
        push_long(m, r, 0x000BF82Eu);               /* 0x0BF828 jsr ([tbl,pc,d0.w*4]) */
        switch (idx) {
        case 0:  Ea_0BF93A(m, r); break;
        case 1:  Ea_0BF97A(m, r); break;
        case 2:  h_bf9ba(m, r);   break;
        case 3:  h_bf9d4(m, r);   break;
        case 9:  Ea_0BF906(m, r); break;
        case 10: Ea_0BF906(m, r); break;
        case 11: Ea_0BF906(m, r); break;
        default: Ea_0BF87A(m, r); break;            /* 4..8 */
        }
    }

    /* 0x0BF830 movem.l (a7)+,d0/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0BF834 rts */
    return 0;
}
