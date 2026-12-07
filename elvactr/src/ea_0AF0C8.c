/* ROM 0x0AF0C8: step of the "rolling" object at A4 - probe the floor ahead of
 * it through 0x00468A; when the probe is clear, arm script 0x0AF880 at
 * A4+0x1C, reset the local stack at A4+0x20 and the wait counter, and always
 * continue through the 0x3FD8 handler dispatch.
 *
 *   0AF0C8  jsr $468A ; tst.w d0 ; beq $af0e4
 *   0AF0D0  long[$1c(a4)] = 0xAF880 ; lea $34(a4),a0 ; long[$20(a4)] = a0
 *   0AF0E0  clr.w $44(a4)
 *   0AF0E4  jmp $3fd8        (jmp ([$10,a4]) -> the object's step vector) */
#include "ea_auto.h"

static int s_0BD546(const f3mem_t *m, f3regs_t *r);

/* cmp2.w (ea),Dn: true when v lies OUTSIDE the signed inclusive bounds
 * {w[ea], w[ea+2]}. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD546: 0 when the cell is free, else 1/2 for the first rectangle in
 * the 0x41B81C list that spans (D0, D1). Flag classes: 1 = solid (N=1),
 * 2 = D0 = 0 (Z=1), 0 = a 1/2 hit (N=0, Z=0). The movem.w pair restores D0/D1
 * sign-extended and A0 keeps the record the probe found. */
static int s_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint16_t probe, d2w;
    uint32_t a0, a1;

    push_word(m, r, d1w);                                /* 0x0BD546 movem.w d0-d1,-(a7) */
    push_word(m, r, d0w);
    push_long(m, r, 0x000BD54Cu);                        /* 0x0BD54A bsr.b 0x0BD516 */
    Ea_0BD516(m, r);
    probe = (uint16_t)r->d[0];
    a0 = r->a[0];

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x0BD54C movem.w (a7)+ */
    d1w = rd16(m, r->a[7] + 2u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
    r->a[7] += 4u;
    r->a[0] = a0;

    if (probe != 0u) {                                   /* 0x0BD550 bne.b 0x0BD59C */
        r->a[7] += 4u;
        return 1;
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {             /* 0x0BD552/0x0BD558 bmi */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 2;
    }

    push_long(m, r, r->a[1]);                            /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                          /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                    /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                                /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!outside(m, a0 + 0x0034u, d0w)) {            /* 0x0BD56C cmp2.w $34(a0) */
            if (!outside(m, a0 + 0x003Cu, d1w)) {        /* 0x0BD574 cmp2.w $3C(a0) */
                r->d[2] = rd32(m, r->a[7] + 0u);         /* 0x0BD5A6 movem.l (a7)+ */
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;
                r->a[0] = a0;
                return 0;
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u) {               /* 0x0BD57C tst.l $24(a0) */
            if (!outside(m, a0 + 0x0024u, d0w)) {        /* 0x0BD582 cmp2.w $24(a0) */
                if (!outside(m, a0 + 0x002Cu, d1w)) {    /* 0x0BD58A cmp2.w $2C(a0) */
                    r->d[2] = rd32(m, r->a[7] + 0u);     /* 0x0BD59E movem.l (a7)+ */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;
                    r->a[0] = a0;
                    return 0;
                }
            }
        }
        d2w = (uint16_t)(d2w - 1u);                      /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;
    }
    r->d[2] = rd32(m, r->a[7] + 0u);                     /* 0x0BD596 movem.l (a7)+ */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 2;
}

/* ROM 0x00456E: probe the cell 0x28 above the object (0xBDB38). */
static void h_456e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = rd16(m, a4 + 0x0046u), d1 = rd16(m, a4 + 0x004Au);
    uint16_t d2 = d1;

    d1 = (uint16_t)(d1 - 0x0028u);
    d2 = (uint16_t)(d2 - 2u);
    push_word(m, r, d2);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_long(m, r, 0x00458Au);
    Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0u));   /* 0x458A move.w (a7)+,d0 */
    r->a[0] = rd32(m, r->a[7] + 2u);                      /* 0x458C movea.l (a7)+,a0 */
    r->a[7] += 6u;
}

/* ROM 0x004590: the same probe through 0xBDD0E. */
static void h_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = rd16(m, a4 + 0x0046u), d1 = rd16(m, a4 + 0x004Au);
    uint16_t d2 = d1;

    d1 = (uint16_t)(d1 - 0x0028u);
    d2 = (uint16_t)(d2 - 2u);
    push_word(m, r, d2);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_long(m, r, 0x0045ACu);
    Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0u));
    r->a[0] = rd32(m, r->a[7] + 2u);
    r->a[7] += 6u;
}

/* ROM 0x004466: cache the floor cell 8 px above the object into A4+0xBE..0xC6
 * and nudge the object down/up one step towards it. D0 is saved/restored. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t saved_d0 = r->d[0];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));   /* 0x04466 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 8u)); /* 0x0446A/0x04472 */
    push_long(m, r, 0x00447Cu);                           /* 0x04476 jsr $bd9f2 */
    Ea_0BD9F2(m, r);
    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);             /* 0x0447C */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x0000u));    /* 0x04480 */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x0002u));    /* 0x04484 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x0004u));    /* 0x0448A */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 0x0006u));    /* 0x04490 */

    /* 0x04496 cmp.w $4a(a4),d0 ; beq/ blt */
    if ((uint16_t)r->d[0] != rd16(m, a4 + 0x004Au)) {
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x004Au))
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x044A8 */
        else
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x0449E */
    }
    h_456e(m, r);                                         /* 0x044B4 bsr.w $456e */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x044B8 / ble */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);         /* 0x044BE */
    h_4590(m, r);                                         /* 0x044C2 bsr.w $4590 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x044C6 / bge */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);         /* 0x044CC */
    r->d[0] = saved_d0;                                   /* 0x044D0 movem.l (a7)+,d0 */
}

/* ROM 0x00468A: is the cell under the object's forward probe free? D0.w = 0
 * when it is, +1/-1 when the object has to step, 0xFFFF for a solid cell. */
static void h_468a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a1 = r->a[1];
    uint32_t saved_d2 = r->d[2];
    uint16_t d2w;
    int cls;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));   /* 0x0468E */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) + 1u)); /* 0x04692/0x04696 */
    push_long(m, r, 0x00469Eu);                           /* 0x04698 jsr $bd546 */
    cls = s_0BD546(m, r);
    if (cls == 2)                                         /* 0x0469E beq.w $4710 */
        goto ret0;
    if (cls == 0) {                                       /* 0x046A2 bgt.w $46ae */
        a1 = r->a[0];
        r->a[1] = a1;
    } else {
        r->d[0] = set_word(r->d[0], 0xFFFFu);             /* 0x046A6 move.w #$ffff,d0 */
    }

    d2w = (uint16_t)r->d[0];                              /* 0x046B0 move.w d0,d2 */
    r->d[2] = saved_d2;
    r->d[2] = set_word(saved_d2, d2w);
    r->a[0] = rd32(m, a4 + 0x0004u);                      /* 0x046B2 movea.l $4(a4),a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[0] + 0x0002u)
                                          - rd16(m, r->a[0])));
    if ((uint16_t)r->d[0] == 0u)                          /* 0x046BC beq.b $4710 */
        goto ret0;
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 1)); /* 0x046BE asr.w #1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                           + rd16(m, r->a[0]))); /* 0x046C0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x0004u)); /* 0x046C2 */
    push_long(m, r, 0x0046CCu);                           /* 0x046C6 jsr $bd546 */
    cls = s_0BD546(m, r);
    if (cls == 2)                                         /* 0x046CC beq.w $4710 */
        goto ret0;
    if (cls == 0)                                         /* 0x046D0 bgt.w $46e0 */
        goto case_46e0;

    if (d2w == 1u)                                        /* 0x046D4 cmpi.w #1,d2 ; beq */
        goto ret0;
    if ((int16_t)d2w <= 0)                                /* 0x046DA tst.w d2 ; ble */
        goto ret0;
    goto case_46fe;

case_46e0:
    if ((uint16_t)r->d[0] == 2u)                          /* 0x046E0 cmpi.w #2,d0 ; beq */
        goto ret0;
    if ((int16_t)d2w >= 0)                                /* 0x046E6 tst.w d2 ; bge */
        goto ret0;
    a1 = r->a[0];                                         /* 0x046EA movea.l a0,a1 */
    r->a[1] = a1;
    if ((int16_t)rd16(m, a1 + 0x001Au) <= 0)              /* 0x046EC tst.w $1a(a1) ; ble */
        goto ret0;
    r->d[0] = set_word(r->d[0], 1u);                      /* 0x046F2 move.w #$1,d0 */
    wr16(m, a4 + 0x0062u, 1u);                            /* 0x046F6 */
    r->d[2] = saved_d2;                                   /* 0x04714 movem.l (a7)+,d2 */
    return;

case_46fe:
    if ((int16_t)rd16(m, a1 + 0x001Au) >= 0)              /* 0x046FE tst.w $1a(a1) ; bge */
        goto ret0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);                 /* 0x04704 move.w #$ffff,d0 */
    wr16(m, a4 + 0x0062u, 0xFFFFu);                       /* 0x04708 */
    r->d[2] = saved_d2;
    return;

ret0:
    r->d[0] = set_word(r->d[0], 0u);                      /* 0x04710 move.w #$0,d0 */
    r->d[2] = saved_d2;                                   /* 0x04714 movem.l (a7)+,d2 */
}

/* ROM 0x0AF266: the walk step. jsr $4466 refreshes the floor box, the object
 * slides by long[A4+0x64] (which decays 0x1800 per frame), then the step
 * routine for the facing (0x4512 / 0x4540) decides whether it keeps walking.
 * Ends through 0x3FDE (jmp ([$14,a4])). */
static int h_af266(const f3mem_t *m, f3regs_t *r, uint32_t *next)
{
    uint32_t a4 = r->a[4];
    uint32_t d2;
    uint16_t d7;

    r->d[7] = set_word(r->d[7], 0x0018u);                 /* 0x0AF266 move.w #$18,d7 */
    d7 = 0x0018u;
    push_long(m, r, 0x0AF27Eu);                           /* 0x0AF27A jsr $4466.w */
    h_4466(m, r);

    r->d[0] = set_word(r->d[0], 0u);                      /* 0x0AF27E moveq #$0,d0 */
    r->d[1] = set_word(r->d[1], 0u);                      /* 0x0AF280 moveq #$0,d1 */
    d2 = rd32(m, a4 + 0x0064u);                           /* 0x0AF282 move.l $64(a4),d2 */
    r->d[2] = d2;
    wr32(m, a4 + 0x0064u, rd32(m, a4 + 0x0064u) - 0x00001800u); /* 0x0AF286 subi.l */
    if ((int32_t)rd32(m, a4 + 0x0064u) < 0)               /* 0x0AF28E bge.b */
        wr32(m, a4 + 0x0064u, 0u);                        /* 0x0AF290 clr.l */

    if ((rd8(m, a4 + 0x0063u) & 0x01u) != 0u) {           /* 0x0AF294 btst.b #$0,$63(a4) */
        r->d[2] = (uint32_t)(-(int32_t)d2);               /* 0x0AF29C neg.l d2 */
        wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + r->d[2]); /* 0x0AF29E add.l */
        push_long(m, r, 0x0AF2A6u);                       /* 0x0AF2A2 jsr $4512.w */
        Ea_004512(m, r);
    } else {
        wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + d2); /* 0x0AF2A8 add.l d2,$46(a4) */
        push_long(m, r, 0x0AF2B0u);                       /* 0x0AF2AC jsr $4540.w */
        Ea_004540(m, r);
    }

    if ((int16_t)(uint16_t)r->d[0] < 8)                   /* 0x0AF2B0 cmpi.w #$8,d0 ; blt */
        goto dispatch;
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0046u)
                                           + rd16(m, a4 + 0x0052u))); /* 0x0AF2B6/0x0AF2BA */
    if ((rd8(m, a4 + 0x0063u) & 0x01u) == 0u)             /* 0x0AF2BE btst / beq $af2de */
        goto right_edge;
    if ((int16_t)rd16(m, a4 + 0x00C4u) >= 0)              /* 0x0AF2C6 tst.w $c4(a4) ; bge */
        goto dispatch;
    r->d[7] = set_word(r->d[7], (uint16_t)(-(int16_t)d7)); /* 0x0AF2CC neg.w d7 */
    d7 = (uint16_t)r->d[7];
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + d7)); /* 0x0AF2CE add.w d7,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                           - rd16(m, a4 + 0x00C0u))); /* 0x0AF2D0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0)                  /* 0x0AF2D4 bge */
        goto dispatch;
    r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(uint16_t)r->d[0])); /* 0x0AF2D6 neg.w d0 */
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)r->d[0]));
    goto dispatch;

right_edge:
    if ((int16_t)rd16(m, a4 + 0x00C6u) >= 0)              /* 0x0AF2DE tst.w $c6(a4) ; bge */
        goto dispatch;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + d7)); /* 0x0AF2E4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                           - rd16(m, a4 + 0x00C2u))); /* 0x0AF2E6 */
    if ((int16_t)(uint16_t)r->d[0] <= 0)                  /* 0x0AF2EA ble */
        goto dispatch;
    wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - (uint16_t)r->d[0]));

dispatch:
    *next = rd32(m, a4 + 0x0014u);                        /* 0x0AF2F0 jmp $3fde.w */
    return 0;
}

/* ROM 0x004A50: spawn the footstep sound/object for the sub-record at A4+4. */
static int h_4a50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0 = rd32(m, a4 + 0x0004u);
    uint32_t a1 = a5 - 0x0842u;
    uint32_t a1_saved = r->a[1];
    uint16_t d1;

    r->a[1] = a1;
    if ((rd8(m, a0 + 0x0010u) & 0x20u) != 0u) {           /* 0x04A58 btst.b #$5 */
        r->a[1] = a1_saved;                              /* movem.l (a7)+,d0-d1/a1 */
        return 0;                                        /* 0x04A5E bne $4acc */
    }
    if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u) {           /* 0x04A60 btst.b #$3 */
        a1 = a5 + 0x009Au;                               /* 0x04A68 lea $9a(a5),a1 */
        r->a[1] = a1;
    }
    {
        uint16_t idx = rd16(m, a4 + 0x005Au);            /* 0x04A6C move.w $5a(a4),d0 */
        if ((rd16(m, a4 + 0x005Eu) & 0x0002u) != 0u) {   /* 0x04A70 bftst {14:1} */
            uint32_t base = 0x04A7Cu + 0x00A8u;          /* 0x04A78 PC base = ext word */
            d1 = rd16(m, base + (uint32_t)((int16_t)idx * 2));
        } else {
            uint32_t base = 0x04A86u + 0x04D2u;          /* 0x04A82 */
            d1 = rd16(m, base + (uint32_t)((int16_t)idx * 2));
        }
    }
    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x004Au));  /* 0x04A8E move.w $4a(a4),d0 */
    r->a[1] = a1_saved;
    return -1;                                            /* 0x04A92 jsr $15039a: not decompiled */
}

/* ROM 0x004CB0: footstep sound for the sub-record at A4+4. */
static void h_4cb0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = rd32(m, a4 + 0x0004u);
    uint16_t d0;

    if ((rd8(m, a0 + 0x0011u) & 0x01u) == 0u)             /* 0x04CB8 btst.b #$0,$11(a0) */
        return;                                          /* 0x04CBE beq $4cf6 */
    if ((rd8(m, a0 + 0x0011u) & 0x02u) != 0u) {           /* 0x04CC2 btst.b #$1 */
        a0 = 0x00004D58u;
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)         /* 0x04CE6 btst.b #$3 */
            a0 = 0x00004D68u;                            /* 0x04CEE */
    } else {
        a0 = 0x00004D50u;                                /* 0x04CCA lea $4d50(pc),a0 */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u)         /* 0x04CD0 btst.b #$3 */
            a0 = 0x00004D60u;                            /* 0x04CD8 */
    }
    wr16(m, a5 - 0x60B2u, (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u)); /* 0x04D14 */
    d0 = rd16(m, a5 - 0x60B2u);                           /* 0x04D18 */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 >= 4) {                               /* 0x04D1C cmpi.w #4 ; blt */
        d0 = 0;                                           /* 0x04D24 moveq #$0,d0 */
        r->d[0] = set_word(r->d[0], 0u);
        wr16(m, a5 - 0x60B2u, 0u);                        /* 0x04D26 */
    }
    d0 = rd16(m, a0 + (uint32_t)((int16_t)d0 * 2));       /* 0x04D2A move.w (a0,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], d0);
    push_word(m, r, d0);                                  /* 0x04D2E move.w d0,-(a7) */
    push_long(m, r, 0x004D36u);                           /* 0x04D30 jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                        /* 0x04D36 lea $2(a7),a7 */
}

/* ROM 0x0AF456: behaviour step - the probe 0x49F2 decides whether the object
 * leaves (script 0xAF880) or plays one footstep and re-arms script 0xAF520[D0].
 * Ends through 0x3FEA. */
static int h_af456(const f3mem_t *m, f3regs_t *r, uint32_t *next)
{
    uint32_t a4 = r->a[4], a0;

    *next = 0x00003FEAu;                                  /* every arm ends at jmp $3fea */

    if (rd16(m, a4 + 0x00CCu) != 0u)                      /* 0x0AF456 tst.w / beq */
        wr16(m, a4 + 0x00CCu, (uint16_t)(rd16(m, a4 + 0x00CCu) - 1u)); /* 0x0AF45C */
    push_long(m, r, 0x0AF464u);                           /* 0x0AF460 jsr $49f2.w */
    Ea_0049F2(m, r);
    if ((int16_t)(uint16_t)r->d[0] == 0)                  /* 0x0AF464 tst.w d0 ; beq */
        goto normal;
    if ((int16_t)(uint16_t)r->d[0] < 0)                   /* 0x0AF468 blt */
        goto leave;
    if ((int16_t)(uint16_t)r->d[1] < 0x20)                /* 0x0AF46A cmpi.w #$20,d1 ; blt */
        goto normal;

leave:
    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) != 0u) {        /* 0x0AF470 bftst {11:1} */
        if ((rd16(m, a4 + 0x005Eu) & 0x4000u) == 0u)      /* 0x0AF478 bftst {1:1} ; beq */
            goto normal;
    }
    wr32(m, a4 + 0x001Cu, 0x000AF880u);                   /* 0x0AF480 */
    r->a[0] = a4 + 0x0034u;                               /* 0x0AF488 lea */
    wr32(m, a4 + 0x0020u, r->a[0]);                       /* 0x0AF48C */
    wr16(m, a4 + 0x0044u, 0u);                            /* 0x0AF490 clr.w */
    return 0;                                             /* 0x0AF494 bra.w $af51c */

normal:
    if ((int16_t)rd16(m, a4 + 0x0056u) < 0)               /* 0x0AF498 tst.w $56(a4) ; blt */
        return 0;                                         /* 0x0AF49C blt.w $af51c */
    a0 = rd32(m, a4 + 0x0004u);                           /* 0x0AF4A0 movea.l $4(a4),a0 */
    if (rd16(m, a0 + 0x0010u) == 0u)                      /* 0x0AF4A4 tst.w $10(a0) ; beq */
        return 0;                                         /* 0x0AF4A8 beq.w $af51c */
    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u)); /* 0x0AF4AC */
    if (h_4a50(m, r) < 0)                                 /* 0x0AF4B0 jsr $4a50.w */
        return -1;
    h_4cb0(m, r);                                         /* 0x0AF4B4 jsr $4cb0.w */

    r->d[0] = set_word(r->d[0], 2u);                      /* 0x0AF4B8 moveq #$2,d0 */
    wr32(m, a4 + 0x0064u, 0x00028000u);                   /* 0x0AF4BA */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0054u));   /* 0x0AF4C2 move.w $54(a4),d1 */
    wr16(m, a4 + 0x0054u, 0x000Au);                       /* 0x0AF4C6 move.w #$a,$54(a4) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x000Au)); /* 0x0AF4CC subi.w */
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)r->d[1])); /* 0x0AF4D0 */
    r->d[1] = set_word(r->d[1], rd8(m, a0 + 0x0010u));    /* 0x0AF4D4 move.b $10(a0),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1));   /* 0x0AF4D8 lsr.w #1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 1u));   /* 0x0AF4DA andi.w #1 */
    if ((uint16_t)r->d[1] != 0u)                          /* 0x0AF4DE beq */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0AF4E0 addq.w #1 */
    wr16(m, a0 + 0x0010u, 0u);                            /* 0x0AF4E2 clr.w $10(a0) */
    wr16(m, a4 + 0x0056u, 0xFFFFu);                       /* 0x0AF4E6 */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x8000u)); /* 0x0AF4EC bfset {0:1} */
    push_word(m, r, 0x006Du);                             /* 0x0AF4F2 move.w #$6d,-(a7) */
    push_long(m, r, 0x0AF4FCu);                           /* 0x0AF4F6 jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                        /* 0x0AF4FC lea 2(a7),a7 */
    wr16(m, a4 + 0x0062u, (uint16_t)r->d[0]);             /* 0x0AF500 move.w d0,$62(a4) */
    /* 0x0AF504 move.l $af520(pc,d0.w),d0: the d0.w index is scaled by 4 */
    {
        int16_t idx = (int16_t)(uint16_t)r->d[0];
        r->d[0] = rd32(m, 0x000AF520u + (uint32_t)(idx * 4));
    }
    wr32(m, a4 + 0x001Cu, r->d[0]);                       /* 0x0AF50C */
    r->a[0] = a4 + 0x0034u;                               /* 0x0AF510 lea */
    wr32(m, a4 + 0x0020u, r->a[0]);                       /* 0x0AF514 */
    wr16(m, a4 + 0x0044u, 0u);                            /* 0x0AF518 clr.w */
    return 0;                                             /* 0x0AF51C jmp $3fea */
}

/* The A4 handler chain: 0x3FD8 -> +0x10, 0x3FDE -> +0x14, 0x3FE4 -> +0x18;
 * 0x3FEA re-enters the physics body 0x3FF4. A tail jump pushes no return
 * address, so the final rts pops the caller's PC. */
static int tail_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x00003FD8u:                                /* 0x003FD8 jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x0010u);
            break;
        case 0x00003FDEu:                                /* 0x003FDE jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x0014u);
            break;
        case 0x00003FE4u:                                /* 0x003FE4 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x0018u);
            break;
        case 0x00003FEAu:
            return Ea_003FEA(m, r);                      /* 0x003FEA bsr $3ff4 ; bra $3fb6 */
        case 0x00003FF4u:
            return Ea_003FF4(m, r);                      /* the physics body */
        case 0x000AF266u:
            if (h_af266(m, r, &t) < 0)
                return -1;
            break;
        case 0x000AF456u:
            if (h_af456(m, r, &t) < 0)
                return -1;
            break;
        default:
            return -1;                                   /* handler not decompiled */
        }
    }
    return -1;
}

static int ea_0af0c8_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    h_468a(m, r);                                        /* 0x0AF0C8 jsr $468a.w */
    if ((uint16_t)r->d[0] == 0u)                         /* 0x0AF0CC tst.w / 0x0AF0CE beq */
        goto dispatch;
    wr32(m, a4 + 0x001Cu, 0x000AF880u);                  /* 0x0AF0D0 */
    r->a[0] = a4 + 0x0034u;                              /* 0x0AF0D8 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                      /* 0x0AF0DC */
    wr16(m, a4 + 0x0044u, 0u);                           /* 0x0AF0E0 clr.w $44(a4) */
dispatch:
    return tail_dispatch(m, r, 0x00003FD8u);             /* 0x0AF0E4 jmp $3fd8.w */
}

/* 0x0AF0C8 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0AF0C8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0af0c8_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
