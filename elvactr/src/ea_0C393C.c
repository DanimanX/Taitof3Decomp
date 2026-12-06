/* ROM 0x0C393C: tick the two object-handler lists of the structure at A4.
 * First it runs the step functions of the A4+0x150 slots (count at A4+0x14C):
 * each slot points at an object whose +4 field is the handler to call with
 * A2 = object and A3 = slot. Then it compacts both lists in place, dropping the
 * null slots, and stores the new counts (A4+0x14C, A4+0x108) plus the sign
 * summary of the A4+0x10C list (A4+0x10A). */
#include "ea_auto.h"

/* 0x0C3EDA: kill the object A2 and clear its slot A3. */
static void h_C3EDA(const f3mem_t *m, uint32_t a2, uint32_t a3)
{
    wr32(m, a3, 0u);                                       /* 0x0C3EDA clr.l (a3) */
    wr16(m, a2, 0u);                                       /* 0x0C3EDC clr.w (a2) */
}

/* 0x0C412E: unlink A2 from the A4+0x10C handler list (count at A4+0x108).
 * Leaves A0 just past the slot it stopped on and D0 at the remaining count. */
static void h_C412E(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a2)
{
    uint32_t a0 = a4 + 0x010Cu;                            /* 0x0C412E */
    uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0108u)); /* 0x0C4132 */
    for (;;) {
        uint32_t v = rd32(m, a0);                          /* 0x0C4136 cmpa.l (a0)+ */
        a0 += 4u;
        if (v == a2) {                                     /* 0x0C4138 bne */
            wr32(m, a0 - 4u, 0u);                          /* 0x0C413A clr.l -4(a0) */
            break;
        }
        if ((uint16_t)d0 == 0u)                            /* 0x0C4140 dbra */
            break;
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
    }
    r->a[0] = a0;
    r->d[0] = d0;
}

/* 0x0C408A: one frame of the "shoot out of the wall" effect at A2. It counts
 * A2+0x14 down, steps to the next 8-byte record of the ROM table at 0x0C41AC
 * (a negative record pointer ends the effect), reloads A2+0x14 from the record,
 * pushes the 0x44 display entry for the record's descriptor and re-arms. */
static void h_C408A(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t a3,
                    uint32_t a5)
{
    uint32_t d0, d1, d2, d3, a0 = r->a[0], a1 = r->a[1];
    uint16_t v;

    v = (uint16_t)(rd16(m, a2 + 0x0014u) - 1u);            /* 0x0C408A */
    wr16(m, a2 + 0x0014u, v);
    if ((int16_t)v > 0)                                    /* 0x0C408E bgt */
        goto L_C40AA;
    wr16(m, a2 + 0x0002u, (uint16_t)(rd16(m, a2 + 0x0002u) + 1u)); /* 0x0C4090 */
    d0 = set_word(r->d[0], rd16(m, a2 + 0x0002u));         /* 0x0C4094 */
    a0 = 0x000C41ACu;                                      /* 0x0C4098 lea (pc),a0 */
    if ((int32_t)rd32(m, 0x000C41ACu + (uint32_t)(int32_t)(int16_t)d0 * 8u) < 0)
        goto L_C3EDA;                                      /* 0x0C40A0 bmi */
    wr16(m, a2 + 0x0014u,                                 /* 0x0C40A4 */
         rd16(m, 0x000C41ACu + (uint32_t)(int32_t)(int16_t)d0 * 8u + 4u));

L_C40AA:
    d0 = set_word(r->d[0], rd16(m, a2 + 0x0002u));         /* 0x0C40AA */
    /* 0x0C40AE lea ([$c41ac,pc,d0.w*8]),a1: memory indirect, so A1 is the
     * descriptor long stored in the record. */
    a1 = rd32(m, 0x000C41ACu + (uint32_t)(int32_t)(int16_t)d0 * 8u);
    d1 = set_word(r->d[1], 0u);                            /* 0x0C40B6 moveq #0,d1 */
    d1 = (d1 & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 0x0001u); /* 0x0C40B8 */
    d2 = set_word(r->d[2], rd16(m, a2 + 0x0008u));         /* 0x0C40BC */
    d3 = set_word(r->d[3], rd16(m, a2 + 0x000Cu));         /* 0x0C40C0 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC4u))); /* 0x0C40C4 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - rd16(m, a5 + 0x1BC6u))); /* 0x0C40C8 */
    if (rd8(m, a2 + 0x001Fu) != 0u) {                      /* 0x0C40CC beq */
        a0 = rd32(m, a2 + 0x0018u);                        /* 0x0C40D2 */
        d0 = set_word(r->d[0], rd16(m, a0 + 0x001Au));     /* 0x0C40D6 */
        wr16(m, a2 + 0x000Cu,                              /* 0x0C40DA add.w d0,$c(a2) */
             (uint16_t)(rd16(m, a2 + 0x000Cu) + (uint16_t)d0));
    }
    if (rd8(m, a2 + 0x0001u) == 0u)                        /* 0x0C40DE bne */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x0010u)); /* 0x0C40E6 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 0x001Bu)); /* 0x0C40EA */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {                     /* 0x0C40EE beq */
        a0 = rd32(m, a5 + 0x1D08u);                        /* 0x0C40F4 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C40F8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);               /* 0x0C40FC */
        a0 -= 2u; wr16(m, a0, 0x0044u);                    /* 0x0C40FE */
        a0 -= 2u; wr16(m, a0, (uint16_t)d3);               /* 0x0C4102 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);               /* 0x0C4104 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C4106 */
        a0 -= 2u; wr16(m, a0, 0u);                         /* 0x0C410A */
        a0 -= 4u; wr32(m, a0, a1);                         /* 0x0C410E */
        wr16(m, a5 + 0x1CF4u,                              /* 0x0C4110 */
             (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);                         /* 0x0C4114 */
    }
    wr32(m, a2 + 0x0004u, 0x000C408Au);                    /* 0x0C4118 */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->a[0] = a0; r->a[1] = a1;
    return;

L_C3EDA:
    /* 0x0C4126 bra.w $c3eda */
    r->d[0] = d0;
    r->a[0] = a0;
    h_C3EDA(m, a2, a3);
}

/* 0x0C3EEA: drop the object and its A4+0x10C entry, then kill the slot. */
static void h_C3EEA(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t a3, uint32_t a4)
{
    h_C412E(m, r, a4, a2);                                 /* 0x0C3EEA bsr.w */
    h_C3EDA(m, a2, a3);                                    /* 0x0C3EEE bra */
}

int Ea_0C393C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0, d1, d2, d7, a2, a3;
    uint32_t tgt;

    /* 0x0C393C movem.l d0-d1/d7/a2-a3,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    d7 = set_word(r->d[7], rd16(m, a4 + 0x014Cu));         /* 0x0C3940 */
    if ((int16_t)d7 < 0)                                   /* 0x0C3944 bmi */
        goto L_C39B2;
    a3 = a4 + 0x0150u;                                     /* 0x0C3946 */
    a3 += (uint32_t)(int32_t)(int16_t)d7 * 4u;             /* 0x0C394A */

    for (;;) {
        /* 0x0C394E */
        d0 = rd32(m, a3);
        if ((int32_t)d0 > 0) {                             /* 0x0C3950 ble */
            a2 = d0;                                       /* 0x0C3952 */
            d0 = rd32(m, a2 + 0x0004u);                    /* 0x0C3954 */
            if ((int32_t)d0 > 0) {                         /* 0x0C3958 ble */
                tgt = d0;
                push_long(m, r, 0x000C395Eu);              /* 0x0C395A jsr (d0) */
                if (tgt == 0x000C3EE0u) {
                    wr32(m, a2 + 0x0004u, 0x000C3EEAu);    /* 0x0C3EE0 */
                    r->a[7] += 4u;
                } else if (tgt == 0x000C3EEAu) {
                    h_C3EEA(m, r, a2, a3, a4);
                    r->a[7] += 4u;
                } else if (tgt == 0x000C408Au) {
                    h_C408A(m, r, a2, a3, a5);
                    r->a[7] += 4u;
                } else {
                    return -1;                             /* target not translated */
                }
            }
        }
        a3 -= 4u;                                          /* 0x0C395E */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));  /* 0x0C3960 dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    /* 0x0C3964: compact the A4+0x150 list */
    d7 = set_word(r->d[7], rd16(m, a4 + 0x014Cu));
    a3 = a4 + 0x0150u;                                     /* 0x0C3968 */
    a2 = a3;                                               /* 0x0C396C */
    d1 = set_word(r->d[1], 0xFFFFu);                       /* 0x0C396E moveq #-1,d1 */
    for (;;) {
        d0 = rd32(m, a3);                                  /* 0x0C3970 move.l (a3)+,d0 */
        a3 += 4u;
        if (d0 != 0u) {                                    /* 0x0C3972 beq */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C3974 */
            wr32(m, a2, d0);                               /* 0x0C3976 move.l d0,(a2)+ */
            a2 += 4u;
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));  /* 0x0C3978 dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    wr16(m, a4 + 0x014Cu, (uint16_t)d1);                   /* 0x0C397C */

    /* 0x0C3980: compact the A4+0x10C list */
    d1 = set_word(d1, 0xFFFFu);                            /* 0x0C3980 moveq #-1,d1 */
    d2 = 0xFFFFFFFFu;                                      /* 0x0C3982 moveq #-1,d2 */
    d7 = set_word(r->d[7], rd16(m, a4 + 0x0108u));         /* 0x0C3984 */
    if ((int16_t)d7 < 0)                                   /* 0x0C3988 bmi */
        goto L_C39A2;
    a3 = a4 + 0x010Cu;                                     /* 0x0C398A */
    a2 = a3;                                               /* 0x0C398E */
    for (;;) {
        d0 = rd32(m, a3);                                  /* 0x0C3990 move.l (a3)+,d0 */
        a3 += 4u;
        if (d0 != 0u) {                                    /* 0x0C3992 beq */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C3994 */
            wr32(m, a2, d0);                               /* 0x0C3996 move.l d0,(a2)+ */
            a2 += 4u;
            d2 = (d2 & 0xFFFFFF00u)                        /* 0x0C3998 sub.b $1d(d0),d2 */
                 | (((d2 & 0xFFu) - (uint32_t)rd8(m, d0 + 0x001Du)) & 0xFFu);
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u));  /* 0x0C399E dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

L_C39A2:
    d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)(uint8_t)d2); /* 0x0C39A2 ext.w d2 */
    r->d[2] = d2;                                          /* not in the movem list */
    wr16(m, a4 + 0x0108u, (uint16_t)d1);                   /* 0x0C39A4 */
    wr16(m, a4 + 0x010Au, (uint16_t)d2);                   /* 0x0C39A8 */
    goto L_restore;

L_C39B2:
    wr16(m, a4 + 0x014Cu, 0xFFFFu);                        /* 0x0C39B2 */

L_restore:
    /* 0x0C39AC / 0x0C39B8 movem.l (a7)+,d0-d1/d7/a2-a3 */
    d0 = rd32(m, r->a[7] + 0u);
    d1 = rd32(m, r->a[7] + 4u);
    d7 = rd32(m, r->a[7] + 8u);
    a2 = rd32(m, r->a[7] + 12u);
    a3 = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}
