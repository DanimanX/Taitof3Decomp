/* ROM 0x0CBF66: arm the stage's 0x1C30/0x1C32/0x1C4B busy bytes. Called once per
 * frame from 0x0CBBD2 (the A5+0x1C4A stage-event handler). With A5+0x1C4B
 * already set it does nothing; with the word A5+0x1C34 set it raises
 * 0x1C4B/0x1C32/0x1C30; when the signed word A5+0x1C5A is negative it raises
 * 0x1C4B/0x1C30 and, if 0x0C76EA finds a free word of the A5+0x1B1C ring,
 * seeds that slot with the pair 0x78 / 0xAD.
 *
 *   0CBF66  tst.b A5+0x1C4B ; bne.b $CBF9E
 *   0CBF6C  tst.w A5+0x1C34 ; beq.b $CBF80
 *   0CBF72  st.b A5+0x1C4B ; st.b A5+0x1C32 ; st.b A5+0x1C30 ; rts
 *   0CBF80  tst.w A5+0x1C5A ; bpl.b $CBF9E
 *   0CBF86  st.b A5+0x1C4B ; st.b A5+0x1C30 ; bsr.w $C76EA ; beq.b $CBF9E
 *   0CBF94  move.w #$AD,$2(a0) ; move.w #$78,(a0) ; rts
 *
 * A5 = 0x408000, so every byte above is Work RAM (0x401C30..0x401C5A) and the
 * ring is 0x401B1C..0x401B5B with its pointer list at 0x401ADC..0x401B1B. */
#include "ea_auto.h"

/* 0x0C76EA: claim a free word slot of the sixteen-entry ring at A5+0x1B1C and
 * publish it in the A5+0x1ADC pointer list.
 *
 *   0C76EA  movem.l d0-d1/a1,-(a7)
 *   0C76EE  moveq #$F,d0 ; lea $1B1C(a5),a0
 *   0C76F4  d1 = w(A5+0x1CAC)
 *   0C76F8  d1 += 4 ; d1 &= 0x3C ; tst.w (a0,d1.w) ; beq $C7710
 *   0C7704  dbra d0,$C76F8            (16 probes)
 *           restore ; moveq #0,d0 ; rts (Z set)
 *   0C7710  w(A5+0x1CAC) = d1 ; a0 = a0 + d1
 *   0C7718  w(A5+0x1CAE)++ ; d0 = w(A5+0x1CAE)
 *   0C7720  a1 = A5+0x1ADC ; (a1,d0.w*4) = a0
 *           restore ; rts (Z clear: the move.l stored a nonzero A0)
 *
 * Returns 1 when a slot was found (A0 = it, D0/D1/A1 = entry values, Z clear),
 * 0 when the ring is full (A0 = ring base, D0 = 0, Z set). */
static int sub_c76ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x1B1Cu;                        /* 0x0C76F0 lea */
    uint16_t d1 = rd16(m, a5 + 0x1CACu);               /* 0x0C76F4 */
    unsigned tries;

    for (tries = 0; tries <= 15u; tries++) {
        /* 0x0C76F8 addq.w #$4,d1 ; 0x0C76FA andi.w #$3c,d1 */
        d1 = (uint16_t)((uint16_t)(d1 + 4u) & 0x003Cu);
        if (rd16(m, a0 + (uint32_t)d1) == 0u)          /* 0x0C76FE tst.w ; beq */
            break;
        /* 0x0C7704 dbra d0,$c76f8 */
    }
    if (tries > 15u) {                                 /* 0x0C7708..0x0C770E */
        r->a[0] = a0;                                  /* A0 survives the movem */
        r->d[0] = 0u;                                  /* 0x0C770C moveq #$0,d0 */
        r->a[7] += 4u;                                 /* 0x0C770E rts */
        return 0;
    }

    wr16(m, a5 + 0x1CACu, d1);                         /* 0x0C7710 */
    a0 += d1;                                          /* 0x0C7714 lea (a0,d1.w) */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    {
        uint16_t n = rd16(m, a5 + 0x1CAEu);            /* 0x0C771C */
        /* 0x0C7724 brief ext 0x0400: d0.w sign-extended, scale 4 */
        wr32(m, a5 + 0x1ADCu + 4u * (uint32_t)(int32_t)(int16_t)n, a0);
    }
    r->a[0] = a0;                    /* movem.l (a7)+ restores D0/D1/A1 only */
    r->a[7] += 4u;                                     /* 0x0C772C rts */
    return 1;
}

int Ea_0CBF66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C4Bu) != 0u)                    /* 0x0CBF66 tst.b ; bne.b */
        goto done;
    if (rd16(m, a5 + 0x1C34u) != 0u) {                 /* 0x0CBF6C tst.w ; beq.b */
        wr8(m, a5 + 0x1C4Bu, 0xFFu);                   /* 0x0CBF72 st.b */
        wr8(m, a5 + 0x1C32u, 0xFFu);                   /* 0x0CBF76 st.b */
        wr8(m, a5 + 0x1C30u, 0xFFu);                   /* 0x0CBF7A st.b */
        r->a[7] += 4u;                                 /* 0x0CBF7E rts */
        return 0;
    }
    if ((int16_t)rd16(m, a5 + 0x1C5Au) >= 0)            /* 0x0CBF80 tst.w ; bpl.b */
        goto done;

    wr8(m, a5 + 0x1C4Bu, 0xFFu);                       /* 0x0CBF86 st.b */
    wr8(m, a5 + 0x1C30u, 0xFFu);                       /* 0x0CBF8A st.b */
    push_long(m, r, 0x0CBF92u);                        /* 0x0CBF8E bsr.w $C76EA */
    if (!sub_c76ea(m, r))                              /* 0x0CBF92 beq.b $CBF9E */
        goto done;
    wr16(m, r->a[0] + 2u, 0x00ADu);                    /* 0x0CBF94 move.w #$ad,$2(a0) */
    wr16(m, r->a[0], 0x0078u);                         /* 0x0CBF9A move.w #$78,(a0) */

done:
    r->a[7] += 4u;                                     /* 0x0CBF9E rts */
    return 0;
}
