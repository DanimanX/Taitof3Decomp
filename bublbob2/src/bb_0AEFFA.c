/* ROM 0x0AEFFA: spawn shot/effect 0x40 from the A4 object's position through the
 * generic shot dispatcher 0x042694 (descriptor 0x0B380A / handler 0x0B35AE).
 * Fixed (stack check): s0B35AE now writes its movem d0-d1/a0/a3 frame and runs with the reduced SP; the jsr $b035c return address is pushed; the Line-A A01F frame uses SR 0x2700, the frame PC and dispatcher A0. */
#include "bb_auto.h"

/* Line-A 0xA01F (handler 0x0ED85C, palette copy job queue): the 68020 Line-A
 * frame is SR, PC, 0x0028; the dispatcher links A6 on it and saves D0/A0 at
 * A6-8/A6-4 (see bb_0004F6.c). The pushed arguments start at A6+0xC. */
static int sLineA_a01f(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);               /* 0x0EA2BC frame: SR (as the ROM runs it) */
    wr32(m, r->a[7] + 2u, ret_pc);               /* PC */
    wr16(m, r->a[7] + 6u, 0x0028u);              /* vector */
    push_long(m, r, sv_a6);                      /* link a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                               /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;                            /* dispatcher: a0 = frame PC */
    push_long(m, r, 0x000EA2DAu);                /* jsr ([$ea2e4,pc,d0.w*4]) */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);               /* movem.l (a7)+,d0/a0 ; unlk ; rte */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0B035C: take a 0x8C record from the 0x48-slot pool at A5-0x60B8 via
 * 0x0174FE and clear it; carry set (r->sr bit 0) when no slot is free. */
static int s0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3;

    push_long(m, r, r->a[5] - 0x60B8u);          /* 0x0B035C pea.l -$60b8(a5) */
    push_word(m, r, 0x0040u);                    /* 0x0B0360 move.w #$40,-(a7) */
    push_word(m, r, 0x002Bu);                    /* 0x0B0364 move.w #$2b,-(a7) */
    push_long(m, r, 0u);                         /* 0x0B0368 move.l #0,-(a7) */
    push_long(m, r, 0x000B0374u);                /* 0x0B036E jsr $174fe */
    if (Bb_0174FE(m, r) < 0)
        return -1;
    a3 = rd32(m, r->a[7]);                       /* 0x0B0374 movea.l (a7),a3 */
    r->a[7] += 0x0Cu;                            /* 0x0B0376 lea $c(a7),a7 */
    r->a[3] = a3;
    if (a3 == 0u) {                              /* 0x0B037A cmpa.l #0,a3 ; 0x0B0380 bne */
        r->sr |= 1u;                             /* 0x0B0382 ori.b #1,ccr */
        r->a[7] += 4u;                           /* 0x0B0386 rts */
        return 0;
    }
    wr32(m, a3, 0u);                             /* 0x0B0388 clr.l (a3) */
    wr8(m, a3, 0x8Cu);                           /* 0x0B038A move.b #$8c,(a3) */
    wr16(m, a3 + 4u, 0u);                        /* 0x0B038E clr.w $4(a3) */
    wr32(m, a3 + 6u, 0u);                        /* 0x0B0392 clr.l $6(a3) */
    wr32(m, a3 + 0x0Au, 0u);                     /* 0x0B0396 clr.l $a(a3) */
    wr8(m, a3 + 0x0Eu, 0u);                      /* 0x0B039A clr.b $e(a3) */
    wr16(m, a3 + 0x10u, 0u);                     /* 0x0B039E clr.w $10(a3) */
    wr16(m, a3 + 0x12u, 0xFE00u);                /* 0x0B03A2 move.w #$fe00,$12(a3) */
    wr8(m, a3 + 0x26u, 0u);                      /* 0x0B03A8 clr.b $26(a3) */
    r->sr &= ~1u;                                /* 0x0B03AC andi.b #$fe,ccr */
    r->a[7] += 4u;                               /* 0x0B03B0 rts */
    return 0;
}


/* ROM 0x0B35AE: fill record 0x8E for shot 0x40 and queue its palette copy
 * (Line-A 0xA01F), then hand the record to 0x0431AE. */
static int s0B35AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a3 = r->a[3];
    uint32_t a3;
    uint16_t d0;

    /* 0x0B35AE movem.l d0-d1/a0/a3,-(a7) */
    r->a[7] = sp0 - 16u;
    wr32(m, r->a[7] + 0x0u, sv_d0);
    wr32(m, r->a[7] + 0x4u, sv_d1);
    wr32(m, r->a[7] + 0x8u, sv_a0);
    wr32(m, r->a[7] + 0xCu, sv_a3);
    r->a[0] = rd32(m, sp0 + 0x12u);              /* 0x0B35B2 movea.l $22(a7),a0 */

    push_long(m, r, 0x000B35BCu);                /* 0x0B35B6 jsr $b035c (return address) */
    if (s0B035C(m, r) < 0)                       /* 0x0B35BC bcs */
        return -1;
    if (r->sr & 1u) {
        r->d[0] = sv_d0; r->d[1] = sv_d1; r->a[0] = sv_a0; r->a[3] = sv_a3;
        r->a[7] = sp0 + 4u;                      /* 0x0B3684 movem ; 0x0B3688 rts */
        return 0;
    }
    a3 = r->a[3];
    wr16(m, a3 + 4u, 0x1078u);                   /* 0x0B35C0 move.w #$1078,$4(a3) */
    wr16(m, a3 + 0x18u, 0x1717u);                /* 0x0B35C6 move.w #$1717,$18(a3) */
    wr16(m, a3 + 0x16u, 6u);                     /* 0x0B35CC move.w #6,$16(a3) */
    wr32(m, a3 + 0x34u, rd32(m, sp0 + 0x0Eu));   /* 0x0B35D2 move.l $1e(a7),$34(a3) */
    wr8(m, a3 + 0x14u, rd8(m, sp0 + 5u));        /* 0x0B35D8 move.b $15(a7),$14(a3) */
    wr8(m, a3 + 0x22u, 0u);                      /* 0x0B35DE move.b #0,$22(a3) */
    wr8(m, a3 + 0x0Eu, 0xB0u);                   /* 0x0B35E4 move.b #$b0,$e(a3) */
    d0 = rd16(m, sp0 + 0x16u);                   /* 0x0B35EA move.w $26(a7),d0 */
    wr8(m, a3 + 0x15u, (uint8_t)d0);             /* 0x0B35EE move.b d0,$15(a3) */
    if ((uint8_t)d0 == 0u) {                     /* 0x0B35F2 beq.b $b3626 */
        wr16(m, a3 + 0x2Cu, 3u);                 /* 0x0B3626 move.w #3,$2c(a3) */
        push_long(m, r, 0x000B368Au);            /* 0x0B362C pea.l $b368a(pc) */
    } else {
        wr8(m, a3 + 3u, (uint8_t)(rd8(m, a3 + 3u) | 1u)); /* 0x0B35F4 bset.b #0,$3(a3) */
        wr16(m, a3 + 0x2Cu, 0xFFFDu);            /* 0x0B35FA move.w #$fffd,$2c(a3) */
        push_long(m, r, 0x000B370Au);            /* 0x0B3600 pea.l $b370a(pc) */
    }
    push_long(m, r, 0x00446C00u);                /* 0x0B3632 pea.l $446c00 */
    push_word(m, r, 0x0020u);                    /* 0x0B3638 move.w #$20,-(a7) */
    push_word(m, r, 4u);
    push_word(m, r, 4u);
    push_word(m, r, 4u);
    {   /* 0x0B361C / 0x0B3648 dc.w $a01f */
        uint32_t next = ((uint8_t)d0 == 0u) ? 0x000B364Cu : 0x000B3620u;
        if (sLineA_a01f(m, r, next) < 0)
            return -1;
    }
    r->a[7] += 0x10u;                            /* 0x0B3620 / 0x0B364C adda.w #$10,a7 */
    wr16(m, a3 + 0x2Eu, 0x001Eu);                /* 0x0B3650 move.w #$1e,$2e(a3) */
    wr32(m, a3 + 0x28u, 0u);                     /* 0x0B3656 clr.l $28(a3) */
    wr32(m, a3 + 0x38u, 0x000B51C4u);            /* 0x0B365A move.l #$b51c4,$38(a3) */
    wr16(m, a3 + 0x3Eu, 0xFFFFu);                /* 0x0B3662 move.w #$ffff,$3e(a3) */
    wr16(m, a3 + 0x3Cu, 0u);                     /* 0x0B3668 clr.w $3c(a3) */
    push_long(m, r, a3);                         /* 0x0B366C pea.l (a3) */
    push_long(m, r, 0x000B3674u);                /* 0x0B366E jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0B3674 lea $4(a7),a7 */
    wr32(m, a3 + 6u, rd32(m, sp0 + 0x0Au));      /* 0x0B3678 move.l $1a(a7),$6(a3) */
    wr32(m, a3 + 0x0Au, rd32(m, sp0 + 6u));      /* 0x0B367E move.l $16(a7),$a(a3) */
    r->d[0] = sv_d0; r->d[1] = sv_d1; r->a[0] = sv_a0; r->a[3] = sv_a3;
    r->a[7] = sp0 + 4u;                          /* 0x0B3684 movem ; 0x0B3688 rts */
    return 0;
}

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int sDispatch(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    int status;

    push_movem(m, r, 0x471Fu);                  /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                 /* 0x042698 */
    uint16_t command = rd16(m, sp + 4u);        /* 0x04269C */
    r->d[0] = set_word(r->d[0], command);
    uint32_t descriptor = 0x0426DEu + (uint32_t)((int32_t)(int16_t)command * 8); /* 0x0426A0 */
    r->a[1] = rd32(m, descriptor);              /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                /* 0x0426AA */
    uint32_t extra = sp + 20u;                  /* 0x0426AE, 0x0426B6 */
    uint16_t count = rd16(m, sp + 18u);
    r->a[2] = extra;
    for (unsigned i = count; i != 0u; --i)      /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);       /* 0x0426B6-0x0426C4 */
    r->d[4] = set_word(r->d[4], 18u + 2u * count);
    push_long(m, r, r->a[6]);                   /* 0x0426C8 */
    push_long(m, r, r->a[1]);                   /* 0x0426CA */
    push_long(m, r, r->d[1]);                   /* 0x0426CC */
    push_long(m, r, r->d[2]);                   /* 0x0426CE */
    push_word(m, r, command);                   /* 0x0426D0 */
    push_long(m, r, 0x0426D6u);                 /* 0x0426D2 */
    switch (rd32(m, r->a[0])) {
    case 0x0B35AEu:
        status = s0B35AE(m, r);
        break;
    default:
        return -1;
    }
    if (status < 0)
        return -1;
    for (unsigned i = 0; i < 5; ++i)            /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                          /* 0x0426DC */
    return 0;
}

int Bb_0AEFFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_word(m, r, (uint16_t)r->d[1]);          /* 0x0AEFFA move.w d1,-(a7) */
    push_word(m, r, 1u);                         /* 0x0AEFFC move.w #$1,-(a7) */
    push_long(m, r, rd32(m, a4 + 6u));           /* 0x0AF000 move.l $6(a4),-(a7) */
    push_long(m, r, rd32(m, a4 + 0x0Au));        /* 0x0AF004 move.l $a(a4),-(a7) */
    push_long(m, r, a4);                         /* 0x0AF008 move.l a4,-(a7) */
    push_word(m, r, 0x0040u);                    /* 0x0AF00A move.w #$40,-(a7) */
    push_long(m, r, 0x000AF014u);                /* 0x0AF00E jsr $42694 */
    if (sDispatch(m, r) < 0)
        return -1;
    r->a[7] += 0x12u;                            /* 0x0AF014 lea $12(a7),a7 */
    r->a[7] += 4u;                               /* 0x0AF018 rts */
    return 0;
}
