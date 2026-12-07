/* ROM 0x0C426A: one state of the "deployed panel" object: probe up to five
 * positions along the object's velocity (0xBD546), and either queue a moving
 * marker record on A5+0x1D04 (no hit) or fall into the impact states at
 * 0x0C43D8 / 0x0C408A which park the object, play the hit sound and queue a
 * sprite record. Re-arms its own state in 4(A2) when it stays put. */
#include "ea_auto.h"

/* 0x0BD516: bounds-check the cell column D0.w / row D1.w against the map header
 * at A5+0x998 and return 0xFFFF when that cell's bit is set, 0 otherwise. The
 * row table at A5+0x994 gives the row's 11-byte bit map (0x58 columns), so the
 * column picks the byte and the bit inside it (checked against the capture:
 * 0x0C426A's objects trip it at the columns they run into). */
static uint16_t s_bd516(const f3mem_t *m, uint32_t a5, uint32_t d0w, uint32_t d1w)
{
    uint16_t w0, w1;
    uint32_t a0;

    w0 = (uint16_t)((uint16_t)d0w - rd16(m, a5 + 0x0998u));  /* 0x0BD516 sub.w */
    w0 = (uint16_t)((int16_t)w0 >> 2);                       /* 0x0BD51A asr.w #2 */
    if (w0 >= rd16(m, a5 + 0x099Cu))                         /* 0x0BD51C bcc */
        return 0u;
    w1 = (uint16_t)((uint16_t)d1w - rd16(m, a5 + 0x099Au));  /* 0x0BD522 sub.w */
    w1 = (uint16_t)((int16_t)w1 >> 1);                       /* 0x0BD526 asr.w #1 */
    if (w1 >= rd16(m, a5 + 0x099Eu))                         /* 0x0BD528 bcc */
        return 0u;
    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ; 0x0BD534
     * adda.w (a0,d1.w*2),a0 : the A5+0x994 table holds one byte offset per
     * map row, each row being an 11-byte bit map of the 0x58 columns. */
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w1 * 2u);
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    if ((rd8(m, a0 + (uint32_t)((uint16_t)w0 >> 3)) & (0x80u >> ((uint16_t)w0 & 7u))) != 0u)
        return 0xFFFFu;
    return 0u;
}

/* 0x0BD546: point-vs-object probe. 0 = free (Z set), 1 = primary box hit,
 * 2 = secondary box hit, 3 = cell blocked (N set, Z clear), 4 = probe off the
 * map (N clear, Z clear). The two early exits come back through the caller's
 * D0/D1 (movem.w restore) with the flags of the probe's last cmp/ext.w, which
 * is what the callers branch on. */
static int s_bd546(const f3mem_t *m, f3regs_t *r, uint32_t d0w, uint32_t d1w)
{
    const uint32_t a5 = r->a[5];
    const uint32_t d0_in = r->d[0];
    uint16_t w0, w1;
    uint32_t a0, a1, d2;

    /* ---- 0x0BD516, inlined: its flags reach the bne at 0x0BD550 ---- */
    w0 = (uint16_t)((uint16_t)d0w - rd16(m, a5 + 0x0998u));
    w0 = (uint16_t)((int16_t)w0 >> 2);
    if (w0 >= rd16(m, a5 + 0x099Cu)) {
        if (w0 != rd16(m, a5 + 0x099Cu)) {               /* bcc taken, Z clear */
            r->d[0] = set_word(d0_in, (uint16_t)d0w);
            return 4;
        }
        goto scan;                                       /* Z set: bne falls through */
    }
    w1 = (uint16_t)((uint16_t)d1w - rd16(m, a5 + 0x099Au));
    w1 = (uint16_t)((int16_t)w1 >> 1);
    if (w1 >= rd16(m, a5 + 0x099Eu)) {
        if (w1 != rd16(m, a5 + 0x099Eu)) {
            r->d[0] = set_word(d0_in, (uint16_t)d0w);
            return 4;
        }
        goto scan;
    }
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w1 * 2u);
    r->a[0] = a0;
    if ((rd8(m, a0 + (uint32_t)((uint16_t)w0 >> 3))
         & (0x80u >> ((uint16_t)w0 & 7u))) != 0u) {      /* bne at 0x0BD550 */
        r->d[0] = set_word(d0_in, (uint16_t)d0w);
        return 3;
    }

scan:
    if ((int16_t)rd16(m, 0x41B818u) < 0) {                /* 0x0BD552 bmi */
        r->d[0] = 0u;
        return 0;
    }
    d2 = rd16(m, 0x41B818u);                         /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 */
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs */
        if (d0w >= rd16(m, a0 + 0x0034u) && d0w <= rd16(m, a0 + 0x0036u)) {
            /* 0x0BD574 cmp2.w $3c(a0),d1 ; 0x0BD57A bcc */
            if (d1w >= rd16(m, a0 + 0x003Cu) && d1w <= rd16(m, a0 + 0x003Eu)) {
                r->d[0] = 1u;                        /* 0x0BD5AA moveq #1 */
                return 1;
            }
        }
        /* 0x0BD57C tst.l $24(a0) ; beq next */
        if (rd32(m, a0 + 0x0024u) != 0u) {
            /* 0x0BD582 cmp2.w $24(a0),d0 ; 0x0BD588 bcs next */
            if (d0w >= rd16(m, a0 + 0x0024u) && d0w <= rd16(m, a0 + 0x0026u)) {
                /* 0x0BD58A cmp2.w $2c(a0),d1 ; 0x0BD590 bcc */
                if (d1w >= rd16(m, a0 + 0x002Cu) && d1w <= rd16(m, a0 + 0x002Eu)) {
                    r->d[0] = 2u;                    /* 0x0BD5A2 moveq #2 */
                    return 2;
                }
            }
        }
        if ((uint16_t)d2 == 0u)                      /* 0x0BD592 dbra d2 */
            break;
        d2 = (uint16_t)(d2 - 1u);
    }
    r->d[0] = 0u;                                    /* 0x0BD59A moveq #0 */
    return 0;
}

/* 0x0BDE8C: 4-bit cell attribute at (D0.w, D1.w) of the map strip at
 * A5+0x9A4/A5+0x9A6 (cell 8, bounds A5+0x9A8/0x9AA), 0 when off the map. */
static uint16_t s_bde8c(const f3mem_t *m, uint32_t a5, uint32_t d0w, uint32_t d1w)
{
    uint16_t w0, w1;
    uint32_t a0;

    w1 = (uint16_t)((uint16_t)d1w - rd16(m, a5 + 0x09A6u));  /* 0x0BDE8C */
    w1 = (uint16_t)((int16_t)w1 >> 3);                       /* 0x0BDE90 asr.w #3 */
    if (w1 >= rd16(m, a5 + 0x09AAu))                         /* 0x0BDE92 bcc */
        return 0u;
    w0 = (uint16_t)((uint16_t)d0w - rd16(m, a5 + 0x09A4u));  /* 0x0BDE98 */
    w0 = (uint16_t)((int16_t)w0 >> 3);                       /* 0x0BDE9C asr.w #3 */
    if (w0 >= rd16(m, a5 + 0x09A8u))                         /* 0x0BDE9E bcc */
        return 0u;
    /* 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0 ; 0x0BDEAE bfextu (a0){D0:4},d0 --
     * the long at A5+0x9A0 is the row-pointer table, and the ANDed A5+0x9A4
     * ext.l/lsl.l #2 result is the 4-bit cell's bit offset, not dead code. */
    a0 = rd32(m, rd32(m, a5 + 0x09A0u) + (uint32_t)(int32_t)(int16_t)w1 * 4u);
    {
        uint32_t off = (uint32_t)(int32_t)(int16_t)w0 * 4u;
        uint16_t bits = rd16(m, a0 + (off >> 3));

        return (uint16_t)((bits >> (16u - (off & 7u) - 4u)) & 0xFu);
    }
}

/* 0x0034A0: trigger sound effect (D2.w = record id, D3.b = variant). Builds the
 * 4-byte command at A5-0x7E2C and ships it through 0x2E8C; D0/D1/A0/A1/A2 and
 * the caller's argument words are all restored. */
static void s_34a0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    /* 0x0034A0 movem.l d0-d1/a0-a2,-(a7), highest register first */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    {
        uint16_t d0, d1, rec;
        uint32_t a0, a1, a2;

        /* 0x0034A4 move.w $18(a7),d0 ; 0x0034A8 movea.l -$7eb4(a5),a0 */
        d0 = rd16(m, r->a[7] + 0x0018u);
        a0 = rd32(m, a5 - 0x7EB4u);
        a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u);  /* 0x0034AC */
        a0 += 1u;                                                /* 0x0034B0 */
        d0 = (uint16_t)rd8(m, a0);                               /* 0x0034B6 */
        d0 = (uint16_t)(d0 - 1u);                                /* 0x0034B8 */
        d0 = (uint16_t)(d0 << 3);                                /* 0x0034BC asl.w #3 */
        d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)));
        /* 0x0034C2 move.b $9e8f(a5,d0.w),d0 : 0x9E8F is the SIGNED d16 A5-0x6171 */
        rec = rd8(m, a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)d0);
        if (rec != 0u && rec == rd8(m, a0 + 5u)) {               /* 0x0034CA */
            a1 = 0x00C00000u;                                    /* 0x0034D0 */
            d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);          /* 0x0034D6 */
            a2 = a5 - 0x7E2Cu;                                   /* 0x0034DC */
            wr16(m, a2, 0x058Bu);                                /* 0x0034E0 */
            a2 += 2u;
            wr8(m, a2, rd8(m, a0));                              /* 0x0034E4 */
            a2 += 1u;
            wr8(m, a2, rd8(m, a0 + 2u));                         /* 0x0034E6 */
            a2 += 1u;
            wr8(m, a2, rd8(m, r->a[7] + 0x001Bu));               /* 0x0034EA */
            r->a[1] = a1;                                        /* 0x0034D0 lea.l */
            r->d[1] = set_word(r->d[1], d1);                     /* 0x0034D6 */
            push_long(m, r, 0x0034F2u);                          /* 0x0034EE bsr */
            Ea_002E8C(m, r);
            d1 = (uint16_t)r->d[1];                              /* 0x2E8C leaves D1 */
            d1 = (uint16_t)(d1 + d1);                            /* 0x0034F2 */
            wr16(m, a1 + 0x480u, d1);                            /* 0x0034F4 */
        }
    }
    /* 0x0034F8 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0034FC rts */
}

/* 0x0C412E: unhook A2 from the A4+0x10C list of A4+0x108 long entries; D0 ends
 * on the count left, A0 past the slot. */
static void s_412e(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a2)
{
    uint32_t a0 = a4 + 0x010Cu;                      /* 0x0C412E lea.l $10c(a4),a0 */
    uint16_t d0 = rd16(m, a4 + 0x0108u);             /* 0x0C4132 */

    for (;;) {
        uint32_t v = rd32(m, a0);                    /* 0x0C4136 cmpa.l (a0)+,a2 */

        a0 += 4u;
        if (v == a2) {
            wr32(m, a0 - 4u, 0u);                    /* 0x0C413A clr.l -$4(a0) */
            break;
        }
        if (d0 == 0u)                                /* 0x0C4140 dbra d0 */
            break;
        d0 = (uint16_t)(d0 - 1u);
    }
    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = a0;
}

/* 0x0C4146: run the two "object near this point" sweeps (probe = D4/D5). */
static void s_4146(const f3mem_t *m, f3regs_t *r, uint32_t a2)
{
    const uint32_t a5 = r->a[5];

    r->d[4] = set_word(r->d[4], rd16(m, a2 + 0x0008u));    /* 0x0C4146 */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x000Cu));    /* 0x0C414A */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x06F6u));    /* 0x0C414E */
    if ((int16_t)rd16(m, a5 - 0x06F6u) >= 0) {              /* 0x0C4152 bmi */
        r->a[1] = a5 - 0x06F2u;                             /* 0x0C4154 */
        push_long(m, r, 0x0C415Cu);
        Ea_0C416C(m, r);                                    /* 0x0C4158 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x01E6u));    /* 0x0C415C */
    if ((int16_t)rd16(m, a5 + 0x01E6u) >= 0) {              /* 0x0C4160 bmi */
        r->a[1] = a5 + 0x01EAu;                             /* 0x0C4162 */
        push_long(m, r, 0x0C416Au);
        Ea_0C416C(m, r);                                    /* 0x0C4166 */
    }
}

/* 0x0C3EDA: drop the object: clear *(A3) and the A2 type word. */
static void s_3eda(const f3mem_t *m, f3regs_t *r, uint32_t a2)
{
    wr32(m, r->a[3], 0u);                            /* 0x0C3EDA clr.l (a3) */
    wr16(m, a2, 0u);                                 /* 0x0C3EDC clr.w (a2) */
}

/* Push one 8-word sprite record on the A5+0x1D08 queue in front of A0; the
 * memory layout ends up as {long tag}{0}{0}{w2}{w3}{0x44}{w4}{0}. */
static uint32_t s_push_rec(const f3mem_t *m, uint32_t a0, uint32_t tag,
                           uint16_t w2, uint16_t w3, uint16_t w4)
{
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, w4);
    a0 -= 2u; wr16(m, a0, 0x0044u);
    a0 -= 2u; wr16(m, a0, w3);
    a0 -= 2u; wr16(m, a0, w2);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 4u; wr32(m, a0, tag);
    return a0;
}

/* 0x0C408A: "stuck in the wall" animation state; steps the table at 0x0C41AC
 * and re-arms itself, or drops the object past the table end. */
static void s_408a(const f3mem_t *m, f3regs_t *r, uint32_t a2)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, d1, d2, d3;
    uint32_t a0, a1;

    /* 0x0C408A subq.w #1,$14(a2) ; bgt $c40aa */
    wr16(m, a2 + 0x0014u, (uint16_t)(rd16(m, a2 + 0x0014u) - 1u));
    if ((int16_t)rd16(m, a2 + 0x0014u) <= 0) {
        wr16(m, a2 + 0x0002u, (uint16_t)(rd16(m, a2 + 0x0002u) + 1u)); /* 0x0C4090 */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0002u));           /* 0x0C4094 */
        d0 = (uint16_t)r->d[0];
        a0 = 0x000C41ACu;                                             /* 0x0C4098 */
        /* 0x0C409C tst.l (a0,d0.w*8) ; bmi $c4126 */
        if ((int32_t)rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 8u) < 0) {
            s_3eda(m, r, a2);
            r->a[7] += 4u;
            return;
        }
        /* 0x0C40A4 move.w $4(a0,d0.w),$14(a2) */
        wr16(m, a2 + 0x0014u,
             rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 8u + 4u));
    }
    d0 = rd16(m, a2 + 0x0002u);                       /* 0x0C40AA */
    /* 0x0C40AE lea.l ([$d16,pc,d0.w*8]),a1 : the 0x0C41AC table holds pointers */
    a1 = rd32(m, 0x000C41ACu + (uint32_t)(int32_t)(int16_t)d0 * 8u);
    d1 = (uint16_t)((r->d[1] & 0xFF00u) | rd8(m, a2 + 1u));          /* 0x0C40B6 */
    d2 = rd16(m, a2 + 0x0008u);                                      /* 0x0C40BC */
    d3 = rd16(m, a2 + 0x000Cu);                                      /* 0x0C40C0 */
    d2 = (uint16_t)(d2 - rd16(m, a5 + 0x1BC4u));                     /* 0x0C40C4 */
    d3 = (uint16_t)(d3 - rd16(m, a5 + 0x1BC6u));                     /* 0x0C40C8 */
    if (rd8(m, a2 + 0x001Fu) != 0u) {                                /* 0x0C40CC */
        a0 = rd32(m, a2 + 0x0018u);                                  /* 0x0C40D2 */
        d0 = rd16(m, a0 + 0x001Au);                                  /* 0x0C40D6 */
        wr16(m, a2 + 0x000Cu, (uint16_t)(rd16(m, a2 + 0x000Cu) + d0)); /* 0x0C40DA */
    }
    if (rd8(m, a2 + 1u) == 0u)                                       /* 0x0C40DE */
        d2 = (uint16_t)(d2 - 0x0010u);                               /* 0x0C40E6 */
    d3 = (uint16_t)(d3 - 0x001Bu);                                   /* 0x0C40EA */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {                               /* 0x0C40EE */
        uint32_t qa = rd32(m, a5 + 0x1D08u);                         /* 0x0C40F4 */

        qa = s_push_rec(m, qa, a1, d2, d3, d1);
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u)); /* 0x0C4110 */
        wr32(m, a5 + 0x1D08u, qa);                                     /* 0x0C4114 */
        r->a[0] = qa;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[1] = a1;
    wr32(m, a2 + 4u, 0x000C408Au);                                   /* 0x0C4118 */
    r->a[7] += 4u;                                                   /* 0x0C4120 rts */
}

/* 0x0C43D8: the impact state; steps the table at 0x0C4200 the same way. */
static void s_43d8(const f3mem_t *m, f3regs_t *r, uint32_t a2)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, d1, d2, d3;
    uint32_t a0, a1;

    wr16(m, a2 + 0x0014u, (uint16_t)(rd16(m, a2 + 0x0014u) - 1u));  /* 0x0C43D8 */
    if ((int16_t)rd16(m, a2 + 0x0014u) <= 0) {
        wr16(m, a2 + 0x0002u, (uint16_t)(rd16(m, a2 + 0x0002u) + 1u)); /* 0x0C43DE */
        d0 = rd16(m, a2 + 0x0002u);                                  /* 0x0C43E2 */
        a0 = 0x000C4200u;                                            /* 0x0C43E6 */
        if ((int32_t)rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 8u) < 0) {
            s_3eda(m, r, a2);                                        /* 0x0C43EE */
            r->a[7] += 4u;
            return;
        }
        wr16(m, a2 + 0x0014u,
             rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 8u + 4u)); /* 0x0C43F2 */
    }
    d0 = rd16(m, a2 + 0x0002u);                                      /* 0x0C43F8 */
    a1 = rd32(m, 0x000C4200u + (uint32_t)(int32_t)(int16_t)d0 * 8u);  /* 0x0C43FC */
    d1 = (uint16_t)((r->d[1] & 0xFF00u) | rd8(m, a2 + 1u));          /* 0x0C4402 */
    d2 = rd16(m, a2 + 0x0008u);                                      /* 0x0C4408 */
    d3 = rd16(m, a2 + 0x000Cu);                                      /* 0x0C440C */
    d2 = (uint16_t)(d2 - rd16(m, a5 + 0x1BC4u));                     /* 0x0C4410 */
    d3 = (uint16_t)(d3 - rd16(m, a5 + 0x1BC6u));                     /* 0x0C4414 */
    if (rd8(m, a2 + 0x001Fu) != 0u) {                                /* 0x0C4418 */
        a0 = rd32(m, a2 + 0x0018u);                                  /* 0x0C441E */
        d0 = rd16(m, a0 + 0x001Au);                                  /* 0x0C4422 */
        wr16(m, a2 + 0x000Cu, (uint16_t)(rd16(m, a2 + 0x000Cu) + d0)); /* 0x0C4426 */
    }
    d2 = (uint16_t)(d2 - 5u);                                        /* 0x0C442A */
    if (rd8(m, a2 + 1u) != 0u)                                       /* 0x0C442C */
        d2 = (uint16_t)(d2 - 6u);                                    /* 0x0C4434 */
    d3 = (uint16_t)(d3 + 1u);                                        /* 0x0C4436 */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {                               /* 0x0C4438 */
        uint32_t qa = rd32(m, a5 + 0x1D08u);                         /* 0x0C443E */

        qa = s_push_rec(m, qa, a1, d2, d3, d1);
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u)); /* 0x0C445A */
        wr32(m, a5 + 0x1D08u, qa);                                     /* 0x0C445E */
        r->a[0] = qa;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[1] = a1;
    wr32(m, a2 + 4u, 0x000C43D8u);                                   /* 0x0C4462 */
    r->a[7] += 4u;                                                   /* 0x0C446A rts */
}

static int ea_0c426a_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a2 = r->a[2];
    uint32_t d0, d1, d2, d3, d4, d5, d6, a1;
    int res;

    /* 0x0C426A tst.b $1c(a2) ; bmi $c4122 ; bgt $c4352 */
    {
        int8_t f = (int8_t)rd8(m, a2 + 0x001Cu);

        if (f < 0) {
            /* 0x0C4122 bsr $c412e ; 0x0C4126 bra $c3eda */
            push_long(m, r, 0x0C4126u);
            s_412e(m, r, r->a[4], a2);
            s_3eda(m, r, a2);
            r->a[7] += 4u;
            return 0;
        }
        if (f > 0) {
            /* 0x0C4352 */
            d0 = (uint16_t)(rd16(m, a2 + 0x0008u) - 2u);
            if (rd8(m, a2 + 1u) != 0u)                     /* 0x0C4358 */
                d0 = (uint16_t)(d0 + 4u);
            d1 = rd16(m, a2 + 0x000Cu);                    /* 0x0C4360 */
            res = s_bd546(m, r, (uint16_t)d0, d1);         /* 0x0C4364 */
            if (res != 0) {
                /* 0x0C436E */
                a1 = rd32(m, 0x000C4DFCu);
                d0 = rd32(m, a2 + 0x0008u)
                     - ((uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x0010u) << 2);
                d0 = (d0 >> 16) | (d0 << 16);              /* 0x0C4382 swap */
                d1 = rd32(m, a2 + 0x000Cu)
                     - ((uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x0012u) << 2);
                d1 = (d1 >> 16) | (d1 << 16);              /* 0x0C4392 swap */
                goto impact;
            }
            /* 0x0C4022 */
            a1 = rd32(m, 0x000C4DFCu);
            d0 = rd16(m, a2 + 0x0008u);
            goto park;
        }
    }

    /* 0x0C4276 moveq #4,d4 ; 0x0C4278..0x0C4286 velocities *4 */
    d4 = 4u;
    d5 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x0010u) << 2;
    d6 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x0012u) << 2;
    r->d[5] = d5;
    r->d[6] = d6;

    /* 0x0C4288 bra $c4292: the first probe runs without a step; the dbra
     * target 0x0C428A is the add, so each retry steps first. */
    for (;;) {
        d1 = rd16(m, a2 + 0x000Cu);                      /* 0x0C4292 */
        d0 = rd16(m, a2 + 0x0008u);                      /* 0x0C4296 */
        res = s_bd546(m, r, d0, d1);                     /* 0x0C429A */
        r->d[1] = set_word(r->d[1], d1);
        if (res == 1 || res == 2 || res == 4)            /* 0x0C42A0 bgt */
            goto hit;
        if (res == 3) {                                  /* 0x0C42A4 bne $c4352 */
            d0 = (uint16_t)(rd16(m, a2 + 0x0008u) - 2u);
            if (rd8(m, a2 + 1u) != 0u)
                d0 = (uint16_t)(d0 + 4u);
            d1 = rd16(m, a2 + 0x000Cu);
            res = s_bd546(m, r, (uint16_t)d0, d1);
            if (res != 0) {
                a1 = rd32(m, 0x000C4DFCu);
                d0 = rd32(m, a2 + 0x0008u)
                     - ((uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x0010u) << 2);
                d0 = (d0 >> 16) | (d0 << 16);
                d1 = rd32(m, a2 + 0x000Cu)
                     - ((uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0x0012u) << 2);
                d1 = (d1 >> 16) | (d1 << 16);
                goto impact;
            }
            a1 = rd32(m, 0x000C4DFCu);
            d0 = rd16(m, a2 + 0x0008u);
            goto park;
        }
        d4 = (uint16_t)(d4 - 1u);                        /* 0x0C42A8 dbra d4 */
        if ((uint16_t)d4 == 0xFFFFu)
            break;
        wr32(m, a2 + 0x0008u, rd32(m, a2 + 0x0008u) + d5);   /* 0x0C428A */
        wr32(m, a2 + 0x000Cu, rd32(m, a2 + 0x000Cu) + d6);   /* 0x0C428E */
    }
    r->d[4] = d4;

    /* 0x0C42AC move.w $8(a2),d1 ; sub.w $1bc4(a5),d1 */
    d1 = (uint16_t)(rd16(m, a2 + 0x0008u) - rd16(m, a5 + 0x1BC4u));
    /* 0x0C42B4 tst.b $1(a2) ; bne $c42ca */
    if (rd8(m, a2 + 1u) == 0u) {
        if ((int16_t)d1 > (int16_t)0x41EC)               /* 0x0C42BA bgt $c4122 */
            goto drop;
        d1 = (uint16_t)(d1 - 0x000Fu);                   /* 0x0C42C2 */
        d3 = 1u;                                         /* 0x0C42C6 moveq #1 */
    } else {
        if ((int16_t)d1 < (int16_t)0xFFF0)               /* 0x0C42CA blt $c4122 */
            goto drop;
        d3 = 0u;                                         /* 0x0C42D2 moveq #0 */
    }
    r->d[1] = set_word(r->d[1], d1);
    r->d[3] = d3;

    /* 0x0C42D4 */
    d2 = (uint16_t)(rd16(m, a2 + 0x000Cu) - rd16(m, a5 + 0x1BC6u) - 1u);
    r->d[2] = set_word(r->d[2], d2);
    d0 = 0x0003FBD2u;                                    /* 0x0C42DE */
    if (rd16(m, a2 + 0x0016u) != 0u)                     /* 0x0C42E4 beq */
        d0 = 0x0003FBEAu;                                /* 0x0C42EA */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {                   /* 0x0C42F0 beq */
        uint32_t a0 = rd32(m, a5 + 0x1D04u);             /* 0x0C42F6 movea.l */

        a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0C42FA */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);             /* 0x0C42FC */
        a0 -= 2u; wr16(m, a0, 0x0044u);                  /* 0x0C42FE */
        a0 -= 2u; wr16(m, a0, d2);                       /* 0x0C4302 */
        a0 -= 2u; wr16(m, a0, d1);                       /* 0x0C4304 */
        a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0C4306 */
        a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0C4308 */
        a0 -= 4u; wr32(m, a0, d0);                       /* 0x0C430A move.l d0,-(a0) */
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u)); /* 0x0C430C */
        wr32(m, a5 + 0x1D04u, a0);                       /* 0x0C4310 */
        r->a[0] = a0;
    }
    r->d[0] = d0;
    wr32(m, a2 + 4u, 0x000C426Au);                       /* 0x0C4314 */
    r->a[7] += 4u;                                       /* 0x0C431C rts */
    return 0;

drop:
    /* 0x0C4122 bsr $c412e ; bra $c3eda */
    push_long(m, r, 0x0C4126u);
    s_412e(m, r, r->a[4], a2);
    s_3eda(m, r, a2);
    r->a[7] += 4u;
    return 0;

hit:
    /* 0x0C431E: park on the object A0 the probe hit and check it again */
    wr32(m, a2 + 0x0018u, r->a[0]);                      /* 0x0C431E */
    d0 = (uint16_t)(rd16(m, a2 + 0x0008u) - 2u);         /* 0x0C4322 */
    if (rd8(m, a2 + 1u) != 0u)                           /* 0x0C4328 */
        d0 = (uint16_t)(d0 + 4u);
    d1 = rd16(m, a2 + 0x000Cu);                          /* 0x0C4330 */
    res = s_bd546(m, r, (uint16_t)d0, d1);               /* 0x0C4334 */
    if (res == 0) {                                      /* 0x0C433A beq $c4012 */
        rd8(m, a2 + 0x001Fu);                            /* 0x0C4012 st.b $1f(a2) */
        wr8(m, a2 + 0x001Fu, 0xFFu);
        a1 = rd32(m, 0x000C4DD2u);                       /* 0x0C4016 */
        d0 = rd16(m, a2 + 0x0008u);                      /* 0x0C401C */
        goto park;
    }
    wr8(m, a2 + 0x001Fu, 0xFFu);                         /* 0x0C433E st.b $1f(a2) */
    a1 = rd32(m, 0x000C4DD2u);                           /* 0x0C4342 */
    d0 = rd16(m, a2 + 0x0008u);                          /* 0x0C4348 */
    d1 = rd16(m, a2 + 0x000Cu);                          /* 0x0C434C */

impact:
    /* 0x0C4394 jsr $bde8c ; 0x0C439A move.w (a1,d0.w*2),d2 */
    d0 = s_bde8c(m, a5, (uint16_t)d0, (uint16_t)d1);
    d2 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u);
    /* 0x0C439E */
    d3 = (uint16_t)(rd16(m, a2 + 0x0008u) - rd16(m, a5 + 0x1BC4u) - 0x00A0u);
    d3 = (uint16_t)((int16_t)d3 >> 1);
    /* 0x0C43AC move.w d3,-(a7) ; move.w d2,-(a7) ; jsr $34a0 */
    push_word(m, r, d3);
    push_word(m, r, d2);
    push_long(m, r, 0x0C43B6u);
    s_34a0(m, r);
    r->a[7] += 4u;                                       /* 0x0C43B6 addq.l #4,a7 */
    /* 0x0C43B8 move.w d2,-(a7) ; jsr $2f3a ; addq.l #2,a7. Ea_002F3A also
     * mirrors the ring index into DPRAM +0x482 (its own capture needs that);
     * 0x0C426A's capture shows the ROM only writing +0x480, so keep +0x482. */
    push_word(m, r, d2);
    push_long(m, r, 0x0C43C0u);
    {
        uint16_t ring2 = rd16(m, 0x00C00482u);

        Ea_002F3A(m, r);
        wr16(m, 0x00C00482u, ring2);
    }
    r->a[7] += 2u;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a2 + 0x0002u, 0xFFFFu);                      /* 0x0C43C2 */
    wr16(m, a2 + 0x0014u, 0u);                           /* 0x0C43C8 */
    wr8(m, a2 + 0x001Eu, 0u);                            /* 0x0C43CC sf.b */
    push_long(m, r, 0x0C43D4u);                          /* 0x0C43D0 bsr $c412e */
    s_412e(m, r, r->a[4], a2);
    push_long(m, r, 0x0C43D8u);                          /* 0x0C43D4 bsr $c4146 */
    s_4146(m, r, a2);
    s_43d8(m, r, a2);                                    /* falls into 0x0C43D8 */
    return 0;

park:
    /* 0x0C4038 movem.l d0-d3/a0-a1,-(a7) */
    {
        uint32_t sd0 = d0, sd1, sd2, sd3, sa0 = r->a[0], sa1 = a1;
        uint16_t ring2;

        push_long(m, r, a1);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0u);                             /* d3 placeholder */
        push_long(m, r, 0u);                             /* d2 placeholder */
        push_long(m, r, 0u);                             /* d1 placeholder */
        push_long(m, r, d0);                             /* d0 */
        d3 = (uint16_t)d0;                               /* 0x0C403C move.w d0,d3 */
        d1 = rd16(m, a2 + 0x000Cu);                      /* 0x0C403E */
        d0 = s_bde8c(m, a5, (uint16_t)d0, (uint16_t)d1); /* 0x0C4042 jsr $bde8c */
        d2 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u); /* 0x0C4048 */
        d3 = (uint16_t)(d3 - rd16(m, a5 + 0x1BC4u));     /* 0x0C404C */
        d3 = (uint16_t)(d3 - 0x00A0u);                   /* 0x0C4050 */
        d3 = (uint16_t)((int16_t)d3 >> 1);               /* 0x0C4054 */
        push_word(m, r, d3);
        push_word(m, r, d2);
        push_long(m, r, 0x0C4060u);                      /* 0x0C405A jsr $34a0 */
        s_34a0(m, r);
        r->a[7] += 4u;                                   /* 0x0C4060 */
        push_word(m, r, d2);
        push_long(m, r, 0x0C406Au);                      /* 0x0C4064 jsr $2f3a */
        ring2 = rd16(m, 0x00C00482u);
        Ea_002F3A(m, r);
        wr16(m, 0x00C00482u, ring2);                     /* see the impact path */
        r->a[7] += 2u;
        /* 0x0C406C movem.l (a7)+,d0-d3/a0-a1 */
        sd1 = rd32(m, r->a[7] + 4u);
        sd2 = rd32(m, r->a[7] + 8u);
        sd3 = rd32(m, r->a[7] + 12u);
        sa0 = rd32(m, r->a[7] + 16u);
        sa1 = rd32(m, r->a[7] + 20u);
        r->a[7] += 24u;
        d0 = sd0; d1 = sd1; d2 = sd2; d3 = sd3;
        r->a[0] = sa0;
        a1 = sa1;
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        r->d[1] = set_word(r->d[1], (uint16_t)d1);
        r->d[2] = set_word(r->d[2], (uint16_t)d2);
        r->d[3] = set_word(r->d[3], (uint16_t)d3);
    }
    wr16(m, a2 + 0x0008u, (uint16_t)d0);                 /* 0x0C4070 */
    wr16(m, a2 + 0x0002u, 0xFFFFu);                      /* 0x0C4074 */
    wr16(m, a2 + 0x0014u, 0u);                           /* 0x0C407A */
    wr8(m, a2 + 0x001Eu, 0u);                            /* 0x0C407E sf.b */
    push_long(m, r, 0x0C4086u);                          /* 0x0C4082 bsr $c412e */
    s_412e(m, r, r->a[4], a2);
    push_long(m, r, 0x0C408Au);                          /* 0x0C4086 bsr $c4146 */
    s_4146(m, r, a2);
    s_408a(m, r, a2);                                    /* falls into 0x0C408A */
    return 0;
}

/* 0x0C426A leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C426A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0c426a_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
