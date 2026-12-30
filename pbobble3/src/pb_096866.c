/* ROM 0x096866: run main gameplay board/character/timer update for state 6 until 0x293 ticks elapse. */
#include "pb_auto.h"

/* ROM 0x09743E: look up board slot D0.w position (X -> D0.w, Y -> D1.w) from table at 0x097450. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int32_t idx = (int32_t)(int16_t)r->d[0] * 4;
    r->d[1] = set_word(r->d[1], rd16(m, (uint32_t)(0x00097452 + idx))); /* 0x09743E move.w $97452(pc, d0.w*4), d1 */
    r->d[0] = set_word(r->d[0], rd16(m, (uint32_t)(0x00097450 + idx))); /* 0x097446 move.w $97450(pc, d0.w*4), d0 */
    r->a[7] += 4u;                              /* 0x09744E rts */
    return 0;
}

/* ROM 0x0979A2: clip sprite arg0 at board-relative (arg1, arg2) against camera A5+0x3064/0x3068 and draw via Pb_002A70. */
static int sub_0979A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int16_t d0w, d1w, d2w, d3w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x0979A2 link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 28u;                             /* 0x0979A6 movem.l d0-d5/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, r->a[6] + 0x08u);              /* 0x0979AA movea.l $8(a6), a0 */
    d0w = (int16_t)(rd16(m, r->a[6] + 0x0Cu) + 0x00A0u); /* 0x0979AE..0x0979B2 */
    d1w = (int16_t)(0x0098u - rd16(m, r->a[6] + 0x0Eu)); /* 0x0979B6..0x0979BA */
    d2w = (int16_t)rd8(m, a0 + 1u);             /* 0x0979BE..0x0979C2 */
    d3w = (int16_t)rd8(m, a0);                  /* 0x0979C0..0x0979C6 */
    d2w = (int16_t)((d2w + 1) << 3);            /* 0x0979C8..0x0979CC */
    d3w = (int16_t)((d3w + 1) << 4);            /* 0x0979CA..0x0979CE */
    d0w = (int16_t)(d0w - d2w);                 /* 0x0979D0 */
    d1w = (int16_t)(d1w - d3w);                 /* 0x0979D2 */
    d0w = (int16_t)(d0w - (int16_t)rd16(m, a5 + 0x3064u)); /* 0x0979D4 */
    d1w = (int16_t)(d1w + (int16_t)rd16(m, a5 + 0x3068u)); /* 0x0979D8 */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = (uint32_t)(uint16_t)d2w;
    r->d[3] = (uint32_t)(uint16_t)d3w;

    if (d0w <= 0x0140 && d1w <= 0x00E8) {       /* 0x0979DC..0x0979E6 */
        d2w = (int16_t)(-(int16_t)((uint16_t)d2w << 1)); /* 0x0979E8..0x0979EA */
        d3w = (int16_t)(-d3w);                  /* 0x0979EC */
        r->d[2] = set_word(r->d[2], (uint16_t)d2w);
        r->d[3] = set_word(r->d[3], (uint16_t)d3w);
        if (d0w > d2w && d1w > d3w) {           /* 0x0979EE..0x0979F4 */
            push_word(m, r, rd16(m, r->a[6] + 0x12u)); /* 0x0979F6 */
            push_word(m, r, rd16(m, r->a[6] + 0x14u)); /* 0x0979FA */
            push_word(m, r, (uint16_t)d1w);     /* 0x0979FE */
            push_word(m, r, (uint16_t)d0w);     /* 0x097A00 */
            push_word(m, r, rd16(m, r->a[6] + 0x10u)); /* 0x097A02 */
            push_long(m, r, a0);                /* 0x097A06 */
            push_long(m, r, 0x00097A0Eu);       /* 0x097A08 jsr $2a70.l */
            rc = Pb_002A70(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 14u;                     /* 0x097A0E lea.l $e(a7), a7 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x097A12 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] = r->a[6];                          /* 0x097A16 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x097A18 rts */
    return 0;
}

/* ROM 0x097A1A: clip sorted sprite arg0 at board-relative (arg1, arg2) against camera A5+0x3064/0x3068 and queue via Pb_08A5E2. */
static int sub_097A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int16_t d0w, d1w, d2w, d3w;
    int rc;

    push_long(m, r, r->a[6]);                   /* 0x097A1A link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 28u;                             /* 0x097A1E movem.l d0-d5/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, r->a[6] + 0x08u);              /* 0x097A22 movea.l $8(a6), a0 */
    d0w = (int16_t)(rd16(m, r->a[6] + 0x0Cu) + 0x00A0u); /* 0x097A26..0x097A2A */
    d1w = (int16_t)(0x0098u - rd16(m, r->a[6] + 0x0Eu)); /* 0x097A2E..0x097A32 */
    d2w = (int16_t)rd8(m, a0 + 1u);             /* 0x097A36..0x097A3A */
    d3w = (int16_t)rd8(m, a0);                  /* 0x097A38..0x097A3E */
    d2w = (int16_t)((d2w + 1) << 3);            /* 0x097A40..0x097A44 */
    d3w = (int16_t)((d3w + 1) << 4);            /* 0x097A42..0x097A46 */
    d0w = (int16_t)(d0w - d2w);                 /* 0x097A48 */
    d1w = (int16_t)(d1w - d3w);                 /* 0x097A4A */
    d0w = (int16_t)(d0w - (int16_t)rd16(m, a5 + 0x3064u)); /* 0x097A4C */
    d1w = (int16_t)(d1w + (int16_t)rd16(m, a5 + 0x3068u)); /* 0x097A50 */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = (uint32_t)(uint16_t)d2w;
    r->d[3] = (uint32_t)(uint16_t)d3w;

    if (d0w <= 0x0140 && d1w <= 0x00E8) {       /* 0x097A54..0x097A5E */
        d2w = (int16_t)(-(int16_t)((uint16_t)d2w << 1)); /* 0x097A60..0x097A62 */
        d3w = (int16_t)(-d3w);                  /* 0x097A64 */
        r->d[2] = set_word(r->d[2], (uint16_t)d2w);
        r->d[3] = set_word(r->d[3], (uint16_t)d3w);
        if (d0w > d2w && d1w > d3w) {           /* 0x097A66..0x097A6C */
            d2w = (int16_t)(-(int16_t)rd16(m, r->a[6] + 0x16u)); /* 0x097A6E..0x097A72 */
            r->d[2] = set_word(r->d[2], (uint16_t)d2w);
            push_word(m, r, (uint16_t)d2w);     /* 0x097A74 */
            push_word(m, r, rd16(m, r->a[6] + 0x14u)); /* 0x097A76 */
            push_word(m, r, rd16(m, r->a[6] + 0x12u)); /* 0x097A7A */
            push_word(m, r, rd16(m, r->a[6] + 0x10u)); /* 0x097A7E */
            push_word(m, r, (uint16_t)d1w);     /* 0x097A82 */
            push_word(m, r, (uint16_t)d0w);     /* 0x097A84 */
            push_long(m, r, a0);                /* 0x097A86 */
            push_long(m, r, 0x00097A8Eu);       /* 0x097A88 jsr $8a5e2.l */
            rc = Pb_08A5E2(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 16u;                     /* 0x097A8E lea.l $10(a7), a7 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x097A92 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] = r->a[6];                          /* 0x097A96 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x097A98 rts */
    return 0;
}

/* ROM 0x0974DC: clamp camera Y A5+0x3068 and camera X A5+0x3064 to stage bounds. */
static int sub_0974DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d0w = (int16_t)rd16(m, a5 + 0x3068u); /* 0x0974DC move.w $3068(a5), d0 */

    if (d0w > 0x0148) {                         /* 0x0974E0..0x0974E4 */
        d0w = 0x0148;                           /* 0x0974E6 */
        wr16(m, a5 + 0x306Au, 0u);              /* 0x0974EA clr.w $306a(a5) */
    }
    if (d0w < (int16_t)0xFFE0u) {               /* 0x0974EE..0x0974F2 */
        d0w = (int16_t)0xFFE0u;                 /* 0x0974F4 */
        wr16(m, a5 + 0x306Au, 0u);              /* 0x0974F8 clr.w $306a(a5) */
    }
    wr16(m, a5 + 0x3068u, (uint16_t)d0w);       /* 0x0974FC move.w d0, $3068(a5) */

    d0w = (int16_t)rd16(m, a5 + 0x3064u);       /* 0x097500 move.w $3064(a5), d0 */
    if (d0w < (int16_t)rd16(m, a5 + 0x306Cu)) { /* 0x097504..0x097508 */
        d0w = (int16_t)rd16(m, a5 + 0x306Cu);   /* 0x09750A */
    }
    if (d0w > (int16_t)rd16(m, a5 + 0x306Eu)) { /* 0x09750E..0x097512 */
        d0w = (int16_t)rd16(m, a5 + 0x306Eu);   /* 0x097514 */
    }
    wr16(m, a5 + 0x3064u, (uint16_t)d0w);       /* 0x097518 move.w d0, $3064(a5) */

    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->a[7] += 4u;                              /* 0x09751C rts */
    return 0;
}

/* ROM 0x0974C0: copy camera X/Y A5+0x3064/0x3068 to playfield scroll A5-0x650/-0x648. */
static int sub_0974C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    d0w = (uint16_t)(rd16(m, a5 + 0x3064u) - 0x00A0u); /* 0x0974C0..0x0974C4 */
    wr16(m, a5 - 0x0650u, d0w);                 /* 0x0974C8 move.w d0, -$650(a5) */

    d0w = (uint16_t)(-(int16_t)rd16(m, a5 + 0x3068u)); /* 0x0974CC..0x0974D0 */
    d0w = (uint16_t)(d0w - 0x0100u);            /* 0x0974D2 subi.w #$100, d0 */
    wr16(m, a5 - 0x0648u, d0w);                 /* 0x0974D6 move.w d0, -$648(a5) */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                              /* 0x0974DA rts */
    return 0;
}

/* ROM 0x0973AC: load stage node-type table pointer for A5+0x305C into A0. */
static int sub_0973AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, r->d[0]);                   /* 0x0973AC movem.l d0, -(a7) */
    d0w = rd16(m, a5 + 0x305Cu);                /* 0x0973B6 move.w $305c(a5), d0 */
    r->a[0] = rd32(m, 0x00098768u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0973B0..0x0973BA */
    r->d[0] = rd32(m, r->a[7]);                 /* 0x0973BE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0973C2 rts */
    return 0;
}

/* ROM 0x0973C4: load stage node-icon table pointer for A5+0x305C into A0. */
static int sub_0973C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, r->d[0]);                   /* 0x0973C4 movem.l d0, -(a7) */
    d0w = rd16(m, a5 + 0x305Cu);                /* 0x0973CE move.w $305c(a5), d0 */
    r->a[0] = rd32(m, 0x000987ACu + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0973C8..0x0973D2 */
    r->d[0] = rd32(m, r->a[7]);                 /* 0x0973D6 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0973DA rts */
    return 0;
}

/* ROM 0x096DA0: draw cleared-stage node markers from A5+0x3074.. list. */
static int sub_096DA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, d6;
    int16_t d7w;
    int rc;

    push_long(m, r, 0x00096DA4u);               /* 0x096DA0 bsr.w $973c4 */
    rc = sub_0973C4(m, r);
    if (rc < 0) {
        return rc;
    }

    a1 = a5 + 0x3074u;                          /* 0x096DA4 lea.l $3074(a5), a1 */
    d6 = 0u;                                    /* 0x096DA8 moveq #$0, d6 */
    for (;;) {
        d7w = (int16_t)rd16(m, a1);             /* 0x096DAA move.w (a1)+, d7 */
        a1 += 2u;
        r->a[1] = a1;
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        if (d7w < 0) {                          /* 0x096DAC bmi.b $96dde */
            break;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)d7w); /* 0x096DAE move.w d7, d0 */
        push_long(m, r, 0x00096DB4u);           /* 0x096DB0 bsr.w $9743e */
        rc = sub_09743E(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u)); /* 0x096DB4 subi.w #$18, d1 */
        d6 = (d6 & 0xFFFFFF00u) | rd8(m, r->a[0] + (uint32_t)(int32_t)d7w); /* 0x096DB8 move.b (a0, d7.w), d6 */
        r->d[6] = d6;
        push_word(m, r, 0x01A2u);               /* 0x096DBC move.w #$1a2, -(a7) */
        push_word(m, r, 0u);                    /* 0x096DC0 move.w #$0, -(a7) */
        push_word(m, r, 0u);                    /* 0x096DC4 move.w #$0, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x096DC8 move.w d1, -(a7) */
        push_word(m, r, (uint16_t)r->d[0]);     /* 0x096DCA move.w d0, -(a7) */
        push_long(m, r, rd32(m, 0x00096DE0u + (uint32_t)((int32_t)(int16_t)d6 * 4))); /* 0x096DCC move.l $96de0(pc, d6.w*4), -(a7) */
        push_long(m, r, 0x00096DD8u);           /* 0x096DD4 bsr.w $979a2 */
        rc = sub_0979A2(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                         /* 0x096DD8 lea.l $e(a7), a7 */
    }
    r->d[6] = d6;
    r->a[7] += 4u;                              /* 0x096DDE rts */
    return 0;
}

/* ROM 0x096CAE: draw current destination cursor / flag marker at A5+0x3072. */
static int sub_096CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w, d6w, d3w;
    uint32_t d2;
    int rc;

    r->a[0] = 0x00096D10u;                      /* 0x096CAE lea.l $96d10(pc), a0 */
    d7w = rd16(m, a5 + 0x3070u);                /* 0x096CB2 move.w $3070(a5), d7 */
    d7w = (uint16_t)(d7w << 1);                 /* 0x096CB6 lsl.w #$1, d7 */
    d7w = (uint16_t)(d7w + rd16(m, a5 + 0x3086u)); /* 0x096CB8 add.w $3086(a5), d7 */
    r->d[7] = set_word(r->d[7], d7w);
    d6w = (uint16_t)rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d7w); /* 0x096CBC..0x096CBE */
    r->d[6] = (uint32_t)d6w;
    wr16(m, a5 + 0x3072u, d6w);                 /* 0x096CC2 move.w d6, $3072(a5) */
    r->d[2] = 0u;                               /* 0x096CC6 moveq #$0, d2 */
    push_long(m, r, 0x00096CCCu);               /* 0x096CC8 bsr.w $973c4 */
    rc = sub_0973C4(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[1] = r->a[0];                          /* 0x096CCC movea.l a0, a1 */
    r->a[2] = 0x00096D9Au;                      /* 0x096CCE lea.l $96d9a(pc), a2 */
    r->d[0] = set_word(r->d[0], d6w);           /* 0x096CD2 move.w d6, d0 */
    d2 = (uint32_t)rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d6w); /* 0x096CD4 move.b (a1, d0.w), d2 */
    r->d[2] = d2;
    d3w = rd16(m, r->a[2] + (uint32_t)((int32_t)(int16_t)d2 * 2)); /* 0x096CD8 move.w (a2, d2.w*2), d3 */
    r->d[3] = set_word(r->d[3], d3w);

    if (rd8(m, a5 + 0x308Bu) == 0u) {           /* 0x096CDC..0x096CE0 tst.b $308b(a5) ; bne.b $96ce8 */
        /* 0x096CE2 bsr.w $96d48 */
        push_long(m, r, 0x00096CE6u);
        /* 0x096D48 (inlined callee with own frame) */
        r->a[0] = 0x00096D8Eu;                  /* 0x096D48 lea.l $96d8e(pc), a0 */
        push_long(m, r, 0x00096D50u);           /* 0x096D4C bsr.w $9743e */
        rc = sub_09743E(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u)); /* 0x096D50 subi.w #$18, d1 */
        push_word(m, r, 0x01A2u);               /* 0x096D54 */
        push_word(m, r, 0u);                    /* 0x096D58 */
        push_word(m, r, 0u);                    /* 0x096D5C */
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x096D60 */
        push_word(m, r, (uint16_t)r->d[0]);     /* 0x096D62 */
        push_long(m, r, 0x00015FE4u);           /* 0x096D64 */
        push_long(m, r, 0x00096D6Eu);           /* 0x096D6A bsr.w $979a2 */
        rc = sub_0979A2(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                         /* 0x096D6E lea.l $e(a7), a7 */
        push_word(m, r, (uint16_t)r->d[3]);     /* 0x096D72 move.w d3, -(a7) */
        push_word(m, r, 0u);                    /* 0x096D74 */
        push_word(m, r, 0u);                    /* 0x096D78 */
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x096D7C */
        push_word(m, r, (uint16_t)r->d[0]);     /* 0x096D7E */
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[2] * 4))); /* 0x096D80 */
        push_long(m, r, 0x00096D88u);           /* 0x096D84 bsr.w $979a2 */
        rc = sub_0979A2(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                         /* 0x096D88 lea.l $e(a7), a7 */
        r->a[7] += 4u;                          /* 0x096D8C rts */
        r->a[7] += 4u;                          /* 0x096CE6 rts */
        return 0;
    }

    push_long(m, r, 0x00096CECu);               /* 0x096CE8 bsr.w $9743e */
    rc = sub_09743E(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u)); /* 0x096CEC subi.w #$18, d1 */
    push_word(m, r, 0x01A2u);                   /* 0x096CF0 */
    push_word(m, r, 0u);                        /* 0x096CF4 */
    push_word(m, r, 0u);                        /* 0x096CF8 */
    push_word(m, r, (uint16_t)r->d[1]);         /* 0x096CFC */
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x096CFE */
    push_long(m, r, 0x00016060u);               /* 0x096D00 */
    push_long(m, r, 0x00096D0Au);               /* 0x096D06 bsr.w $979a2 */
    rc = sub_0979A2(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x096D0A lea.l $e(a7), a7 */
    r->a[7] += 4u;                              /* 0x096D0E rts */
    return 0;
}

/* ROM 0x096C62: draw player signpost/arrow at current node A5+0x3070 with direction A5+0x3086. */
static int sub_096C62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3070u)); /* 0x096C62 move.w $3070(a5), d0 */
    push_long(m, r, 0x00096C6Au);               /* 0x096C66 bsr.w $9743e */
    rc = sub_09743E(m, r);
    if (rc < 0) {
        return rc;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x20u)); /* 0x096C6A subi.w #$20, d1 */
    push_word(m, r, 0x01A2u);                   /* 0x096C6E */
    push_word(m, r, rd16(m, a5 + 0x3086u));     /* 0x096C72 */
    push_word(m, r, 0u);                        /* 0x096C76 */
    push_word(m, r, (uint16_t)r->d[1]);         /* 0x096C7A */
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x096C7C */
    push_long(m, r, 0x00016272u);               /* 0x096C7E */
    push_long(m, r, 0x00096C88u);               /* 0x096C84 bsr.w $979a2 */
    rc = sub_0979A2(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x096C88 lea.l $e(a7), a7 */

    r->d[2] = set_word(r->d[2], 0x01A3u);       /* 0x096C8C move.w #$1a3, d2 */
    push_word(m, r, 0x01A3u);                   /* 0x096C90 */
    push_word(m, r, rd16(m, a5 + 0x3086u));     /* 0x096C92 */
    push_word(m, r, 0u);                        /* 0x096C96 */
    push_word(m, r, (uint16_t)r->d[1]);         /* 0x096C9A */
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x096C9C */
    push_long(m, r, 0x00015EF2u);               /* 0x096C9E */
    push_long(m, r, 0x00096CA8u);               /* 0x096CA4 bsr.w $979a2 */
    rc = sub_0979A2(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x096CA8 lea.l $e(a7), a7 */
    r->a[7] += 4u;                              /* 0x096CAC rts */
    return 0;
}

/* ROM 0x096E32: draw 8 orbiting background sprites around (D0.w, D1.w) for a map node. */
static int sub_096E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d4w, d5w, d6w;
    uint32_t d3;
    int16_t d7w;
    int rc;

    r->a[7] -= 32u;                             /* 0x096E32 movem.l d0-d7, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);

    d6w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0622u)) & 0x00FFu; /* 0x096E36..0x096E3C */
    r->d[6] = set_word(r->d[6], d6w);
    d7w = 7;                                    /* 0x096E40 move.w #$7, d7 */
    do {
        d5w = rd16(m, 0x00096E8Eu + (uint32_t)d6w * 4u); /* 0x096E44 move.w $96e8e(pc, d6.w*4), d5 */
        d4w = rd16(m, 0x00096E8Cu + (uint32_t)d6w * 4u); /* 0x096E4C move.w $96e8c(pc, d6.w*4), d4 */
        d3 = ((uint32_t)d6w) << 9;              /* 0x096E54..0x096E5A */
        d3 = (d3 >> 16) | (d3 << 16);           /* 0x096E5C swap d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 ^ 1u); /* 0x096E5E eori.w #$1, d3 */
        d4w = (uint16_t)(d4w + d0w);            /* 0x096E62 add.w d0, d4 */
        d5w = (uint16_t)(d5w + d1w);            /* 0x096E64 add.w d1, d5 */
        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);

        push_word(m, r, d5w);                   /* 0x096E66 */
        push_word(m, r, d2w);                   /* 0x096E68 */
        push_word(m, r, (uint16_t)d3);          /* 0x096E6A */
        push_word(m, r, 0u);                    /* 0x096E6C */
        push_word(m, r, d5w);                   /* 0x096E70 */
        push_word(m, r, d4w);                   /* 0x096E72 */
        push_long(m, r, r->a[0]);               /* 0x096E74 */
        push_long(m, r, 0x00096E7Au);           /* 0x096E76 bsr.w $97a1a */
        rc = sub_097A1A(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 16u;                         /* 0x096E7A lea.l $10(a7), a7 */
        d6w = (d6w & 0xFF00u) | (uint8_t)(d6w + 0x20u); /* 0x096E7E addi.b #$20, d6 */
        r->d[6] = set_word(r->d[6], d6w);
        d7w--;
    } while (d7w >= 0);                         /* 0x096E82 dbra d7, $96e44 */

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x096E86 movem.l (a7)+, d0-d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                              /* 0x096E8A rts */
    return 0;
}

/* ROM 0x096DEC: draw animated decorative sprite rings for all 28 map nodes. */
static int sub_096DEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, a2, a3, a4, target, q;
    uint32_t d6 = 0u, d7 = 0u, d0;
    uint8_t b;
    int rc;

    a1 = 0x00097308u;                           /* 0x096DEC lea.l $97308(pc), a1 */
    a2 = 0x000972B8u;                           /* 0x096DF0 lea.l $972b8(pc), a2 */
    a3 = 0x000972E0u;                           /* 0x096DF4 lea.l $972e0(pc), a3 */
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    push_long(m, r, 0x00096DFCu);               /* 0x096DF8 bsr.w $973ac */
    rc = sub_0973AC(m, r);
    if (rc < 0) {
        return rc;
    }
    a4 = r->a[0];                               /* 0x096DFC movea.l a0, a4 */
    r->a[4] = a4;

    do {
        b = rd8(m, a4);                         /* 0x096E02 move.b (a4)+, d6 */
        a4 += 1u;
        r->a[4] = a4;
        d6 = (d6 & 0xFFFFFF00u) | b;
        r->d[6] = d6;
        if ((int8_t)b >= 0) {                   /* 0x096E04 bmi.w $96e28 */
            r->a[0] = rd32(m, a3 + (uint32_t)((int32_t)(int16_t)d6 * 4)); /* 0x096E08 */
            d0 = (uint32_t)rd16(m, a5 - 0x0622u) >> 2; /* 0x096E0C..0x096E12 */
            r->d[0] = d0;
            target = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d6 * 4)); /* 0x096E14 jsr ([a2, d6.w*4]) */
            push_long(m, r, 0x00096E18u);
            if (target == 0x0009728Cu) {
                /* 0x09728C */
                d0 = set_word(d0, (uint16_t)(d0 & 1u));
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x00097296u) {
                /* 0x097296 */
                d0 = set_word(d0, (uint16_t)(d0 & 3u));
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x000972A0u) {
                /* 0x0972A0 */
                q = d0 / 5u;
                d0 = ((d0 % 5u) << 16) | q;
                d0 = (d0 >> 16) | (d0 << 16);
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x000972ACu) {
                /* 0x0972AC */
                q = d0 / 7u;
                d0 = ((d0 % 7u) << 16) | q;
                d0 = (d0 >> 16) | (d0 << 16);
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else {
                return -1;
            }
            r->d[0] = d0;
            r->a[0] = d0;                       /* 0x096E18 movea.l d0, a0 */
            r->d[0] = set_word(d0, (uint16_t)d7); /* 0x096E1A move.w d7, d0 */
            push_long(m, r, 0x00096E20u);       /* 0x096E1C bsr.w $9743e */
            rc = sub_09743E(m, r);
            if (rc < 0) {
                return rc;
            }
            r->d[2] = set_word(r->d[2], rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d6 * 2))); /* 0x096E20 */
            push_long(m, r, 0x00096E28u);       /* 0x096E24 bsr.w $96e32 */
            rc = sub_096E32(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u)); /* 0x096E28 addq.w #$1, d7 */
        r->d[7] = d7;
    } while ((int16_t)d7 <= 0x001B);            /* 0x096E2A..0x096E2E */

    r->a[7] += 4u;                              /* 0x096E30 rts */
    return 0;
}

/* ROM 0x096B92: draw 27 static map node labels/tiles via sub_097A1A. */
static int sub_096B92(const f3mem_t *m, f3regs_t *r)
{
    int16_t d7w = 0x1A;                         /* 0x096B92 moveq #$1a, d7 */
    int rc;

    do {
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        r->d[0] = set_word(r->d[0], (uint16_t)(d7w + 1)); /* 0x096B94..0x096B96 */
        push_long(m, r, 0x00096B9Cu);           /* 0x096B98 bsr.w $9743e */
        rc = sub_09743E(m, r);
        if (rc < 0) {
            return rc;
        }
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x096B9C */
        push_word(m, r, 0x01A1u);               /* 0x096B9E */
        push_word(m, r, 0u);                    /* 0x096BA2 */
        push_word(m, r, 0u);                    /* 0x096BA6 */
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x096BAA */
        push_word(m, r, (uint16_t)r->d[0]);     /* 0x096BAC */
        push_long(m, r, rd32(m, 0x00096BC4u + (uint32_t)(int32_t)d7w * 4u)); /* 0x096BAE */
        push_long(m, r, 0x00096BBAu);           /* 0x096BB6 bsr.w $97a1a */
        rc = sub_097A1A(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 16u;                         /* 0x096BBA lea.l $10(a7), a7 */
        d7w--;
    } while (d7w >= 0);                         /* 0x096BBE dbra d7, $96b94 */
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                              /* 0x096BC2 rts */
    return 0;
}

/* ROM 0x096C30: draw start node plaque when A5+0x3070 == 0. */
static int sub_096C30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, a5 + 0x3070u) == 0u) {          /* 0x096C30..0x096C34 */
        r->d[0] = 0u;                           /* 0x096C36 moveq #$0, d0 */
        push_long(m, r, 0x00096C3Cu);           /* 0x096C38 bsr.w $9743e */
        rc = sub_09743E(m, r);
        if (rc < 0) {
            return rc;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x20u)); /* 0x096C3C subi.w #$20, d1 */
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x096C40 */
        push_word(m, r, 0x01A1u);               /* 0x096C42 */
        push_word(m, r, 0u);                    /* 0x096C46 */
        push_word(m, r, 0u);                    /* 0x096C4A */
        push_word(m, r, (uint16_t)r->d[1]);     /* 0x096C4E */
        push_word(m, r, (uint16_t)r->d[0]);     /* 0x096C50 */
        push_long(m, r, 0x00015F6Cu);           /* 0x096C52 */
        push_long(m, r, 0x00096C5Cu);           /* 0x096C58 bsr.w $97a1a */
        rc = sub_097A1A(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 16u;                         /* 0x096C5C lea.l $10(a7), a7 */
    }
    r->a[7] += 4u;                              /* 0x096C60 rts */
    return 0;
}

/* ROM 0x096AA2: draw active player character sprite on the map. */
static int sub_096AA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t ptr;
    int rc;

    r->a[0] = 0x00097C84u;                      /* 0x096AA2 lea.l $97c84(pc), a0 */
    r->a[1] = 0x00097C74u;                      /* 0x096AA6 lea.l $97c74(pc), a1 */
    r->a[2] = 0x00097CA4u;                      /* 0x096AAA lea.l $97ca4(pc), a2 */
    r->a[3] = 0x00096AFCu;                      /* 0x096AAE lea.l $96afc(pc), a3 */
    d0w = (uint16_t)rd8(m, a5 + 0x308Au);       /* 0x096AB2..0x096AB4 */
    ptr = rd32(m, r->a[3] + (uint32_t)d0w * 4u); /* 0x096AB8 move.b ([a3, d0.w*4]), d0 */
    d0w = (uint16_t)rd8(m, ptr);
    r->d[0] = (uint32_t)d0w;
    d1w = (uint16_t)(rd16(m, a5 + 0x3090u) - 1u); /* 0x096ABC..0x096AC0 */
    r->d[1] = set_word(r->d[1], d1w);
    d2w = rd16(m, a5 + 0x3086u);                /* 0x096AC2 move.w $3086(a5), d2 */
    d3w = rd16(m, r->a[2] + (uint32_t)d0w * 2u); /* 0x096AC6 move.w (a2, d0.w*2), d3 */
    d2w ^= d3w;                                 /* 0x096ACA eor.w d3, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = rd16(m, a5 + 0x308Eu);                /* 0x096ACC move.w $308e(a5), d3 */
    r->a[3] = 0x00097CB4u + (uint32_t)d0w * 4u; /* 0x096AD0..0x096AD6 */
    d3w = (uint16_t)(d3w + rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)d2w * 2))); /* 0x096ADA */
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, d1w);                       /* 0x096ADE */
    push_word(m, r, rd16(m, r->a[1] + (uint32_t)d0w * 2u)); /* 0x096AE0 */
    push_word(m, r, d2w);                       /* 0x096AE4 */
    push_word(m, r, 0u);                        /* 0x096AE6 */
    push_word(m, r, d1w);                       /* 0x096AEA */
    push_word(m, r, d3w);                       /* 0x096AEC */
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)d0w * 4u)); /* 0x096AEE */
    push_long(m, r, 0x00096AF6u);               /* 0x096AF2 bsr.w $97a1a */
    rc = sub_097A1A(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;                             /* 0x096AF6 lea.l $10(a7), a7 */
    r->a[7] += 4u;                              /* 0x096AFA rts */
    return 0;
}

/* ROM 0x096B74: draw entire stage-select map scene (nodes, cursor, signpost, rings, plaques, player). */
static int sub_096B74(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00096B78u);               /* 0x096B74 bsr.w $96da0 */
    if ((rc = sub_096DA0(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096B7Cu);               /* 0x096B78 bsr.w $96cae */
    if ((rc = sub_096CAE(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096B80u);               /* 0x096B7C bsr.w $96c62 */
    if ((rc = sub_096C62(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096B84u);               /* 0x096B80 bsr.w $96dec */
    if ((rc = sub_096DEC(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096B88u);               /* 0x096B84 bsr.w $96b92 */
    if ((rc = sub_096B92(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096B8Cu);               /* 0x096B88 bsr.w $96c30 */
    if ((rc = sub_096C30(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096B90u);               /* 0x096B8C bsr.w $96aa2 */
    if ((rc = sub_096AA2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                              /* 0x096B90 rts */
    return 0;
}

/* ROM 0x0977CC: scroll map sky tilemap layer at 0x613000 and update A5-0x638. */
static int sub_0977CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t v30bc = rd32(m, a5 + 0x30BCu) - 0x4000u; /* 0x0977CC subi.l #$4000, $30bc(a5) */
    int32_t v30c0 = (int32_t)(rd32(m, a5 + 0x30C0u) - 0x4000u); /* 0x0977D4 subi.l #$4000, $30c0(a5) */
    uint16_t d1w, d2w;
    uint32_t d0;
    int rc;

    wr32(m, a5 + 0x30BCu, v30bc);
    wr32(m, a5 + 0x30C0u, (uint32_t)v30c0);
    if (v30c0 < 0) {                            /* 0x0977DC bpl.w $9783c */
        wr32(m, a5 + 0x30C0u, (uint32_t)v30c0 + 0x00200000u); /* 0x0977E0 */
        wr16(m, a5 + 0x30C4u, (uint16_t)(rd16(m, a5 + 0x30C4u) - 2u)); /* 0x0977E8 */
        d0 = 0u;                                /* 0x0977EC moveq #$0, d0 */
        d1w = rd16(m, a5 + 0x30C4u) & 0x001Fu;  /* 0x0977EE..0x0977F2 */
        d2w = rd16(m, a5 + 0x30C6u);            /* 0x0977F6 */
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);

        r->a[7] -= 8u;                          /* 0x0977FA movem.l d0-d1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        push_word(m, r, 0u);                    /* 0x0977FE */
        push_word(m, r, 0u);                    /* 0x097800 */
        push_word(m, r, 0u);                    /* 0x097802 */
        push_word(m, r, 0x0020u);               /* 0x097804 */
        d0 = (uint32_t)(int32_t)(int16_t)((uint16_t)(d1w << 7)); /* 0x097808..0x09780E */
        d0 += 0x00613000u;                      /* 0x097810 */
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], (uint16_t)(d1w << 7));
        push_long(m, r, d0);                    /* 0x097816 move.l d0, -(a7) */
        push_long(m, r, rd32(m, 0x00097844u + (uint32_t)((int32_t)(int16_t)d2w * 4))); /* 0x097818 */
        push_long(m, r, 0x00097826u);           /* 0x097820 jsr $53a0.l */
        rc = Pb_0053A0(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 16u;                         /* 0x097826 lea.l $10(a7), a7 */

        r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x09782A movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d2w = (uint16_t)(d2w + 1u);             /* 0x09782E addq.w #$1, d2 */
        if ((int16_t)d2w < 0x15) {              /* 0x097830..0x097834 */
            r->d[2] = set_word(r->d[2], d2w);
        } else {
            d2w = 0u;                           /* 0x097836 moveq #$0, d2 */
            r->d[2] = 0u;
        }
        wr16(m, a5 + 0x30C6u, d2w);             /* 0x097838 move.w d2, $30c6(a5) */
    }
    wr32(m, a5 - 0x0638u, v30bc);               /* 0x09783C move.l $30bc(a5), -$638(a5) */
    r->a[7] += 4u;                              /* 0x097842 rts */
    return 0;
}

/* ROM 0x097B06: draw character name panel and portrait for A5+0x308A. */
static int sub_097B06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d5w, d6w, d7w;
    uint32_t d1, ptr;
    int rc;

    d7w = (uint16_t)rd8(m, a5 + 0x308Au);       /* 0x097B06..0x097B08 */
    r->d[7] = (uint32_t)d7w;
    r->a[0] = 0x00096AFCu;                      /* 0x097B0C lea.l $96afc(pc), a0 */
    ptr = rd32(m, r->a[0] + (uint32_t)d7w * 4u); /* 0x097B10 move.b ([a0, d7.w*4]), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, ptr);
    d0w = (uint16_t)r->d[0];
    r->a[0] = 0x00097B7Eu;                      /* 0x097B14 lea.l $97b7e(pc), a0 */
    d1 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x097B18 move.l (a0, d0.w*4), d1 */
    r->d[1] = d1;
    r->a[0] = 0x00097B76u;                      /* 0x097B1C lea.l $97b76(pc), a0 */
    d5w = rd16(m, r->a[0] + (uint32_t)d7w * 4u); /* 0x097B20 move.w (a0, d7.w*4), d5 */
    d6w = rd16(m, r->a[0] + 2u + (uint32_t)d7w * 4u); /* 0x097B24 move.w $2(a0, d7.w*4), d6 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);

    r->a[7] -= 8u;                              /* 0x097B28 movem.l d5-d6, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);

    d5w = (uint16_t)(d5w - 8u);                 /* 0x097B2C */
    d6w = (uint16_t)(d6w - 8u);                 /* 0x097B2E */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);

    push_word(m, r, 0u);                        /* 0x097B30 */
    push_word(m, r, 0x01B1u);                   /* 0x097B34 */
    push_word(m, r, d6w);                       /* 0x097B38 */
    push_word(m, r, d5w);                       /* 0x097B3A */
    push_word(m, r, 0u);                        /* 0x097B3C */
    push_long(m, r, 0x0001F06Au);               /* 0x097B40 */
    push_long(m, r, 0x00097B4Cu);               /* 0x097B46 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x097B4C lea.l $e(a7), a7 */

    r->d[5] = rd32(m, r->a[7] + 0u);            /* 0x097B50 movem.l (a7)+, d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[0] = 0x00097B9Eu;                      /* 0x097B54 lea.l $97b9e(pc), a0 */
    push_word(m, r, 0u);                        /* 0x097B58 */
    push_word(m, r, rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 2))); /* 0x097B5C */
    push_word(m, r, (uint16_t)r->d[6]);         /* 0x097B60 */
    push_word(m, r, (uint16_t)r->d[5]);         /* 0x097B62 */
    push_word(m, r, 0u);                        /* 0x097B64 */
    push_long(m, r, d1);                        /* 0x097B68 */
    push_long(m, r, 0x00097B70u);               /* 0x097B6A jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x097B70 lea.l $e(a7), a7 */
    r->a[7] += 4u;                              /* 0x097B74 rts */
    return 0;
}

/* ROM 0x097BAE: draw "TIME" label and 1- or 2-digit countdown D0.w for stage select. */
static int sub_097BAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w, d2w, tens;
    uint32_t d0, q;
    int rc;

    d2w = (uint16_t)rd8(m, a5 + 0x308Au);       /* 0x097BAE..0x097BB0 */
    r->a[0] = 0x00097B76u;                      /* 0x097BB4 lea.l $97b76(pc), a0 */
    d1w = rd16(m, r->a[0] + (uint32_t)d2w * 4u); /* 0x097BB8 move.w (a0, d2.w*4), d1 */
    d2w = (uint16_t)(rd16(m, r->a[0] + 2u + (uint32_t)d2w * 4u) - 0x28u); /* 0x097BBC..0x097BC0 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (uint32_t)d2w;

    r->a[7] -= 12u;                             /* 0x097BC4 movem.l d0-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);

    r->a[0] = 0x00097C6Cu;                      /* 0x097BC8 lea.l $97c6c.l, a0 */
    r->d[0] = set_word(r->d[0], d1w);           /* 0x097BCE move.w d1, d0 */
    r->d[1] = set_word(r->d[1], d2w);           /* 0x097BD0 move.w d2, d1 */
    r->d[2] = set_word(r->d[2], 0x01A0u);       /* 0x097BD2 move.w #$1a0, d2 */
    push_long(m, r, 0x00097BDCu);               /* 0x097BD6 jsr $8a8a8.l */
    rc = Pb_08A8A8(m, r);
    if (rc < 0) {
        return rc;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x097BDC movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d1w = (uint16_t)((uint16_t)r->d[1] + 0x10u - 4u); /* 0x097BE0, 0x097BEE */
    d2w = (uint16_t)((uint16_t)r->d[2] + 0x10u); /* 0x097BE4 */
    r->a[0] = 0x00097C44u;                      /* 0x097BE8 lea.l $97c44.l, a0 */

    d0 = (uint32_t)(int32_t)(int16_t)r->d[0];   /* 0x097BF0 ext.l d0 */
    q = d0 / 0x3Cu;                             /* 0x097BF2 divu.w #$3c, d0 */
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0x3Cu) << 16) | q;
    }
    d0 = (uint32_t)(int32_t)(int16_t)d0;        /* 0x097BF6 ext.l d0 */
    q = d0 / 0xAu;                              /* 0x097BF8 divu.w #$a, d0 */
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0xAu) << 16) | q;
    }
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    tens = (uint16_t)d0;
    if (tens != 0u) {                           /* 0x097BFC..0x097BFE */
        d1w = (uint16_t)(d1w - 4u);             /* 0x097C00 subq.w #$4, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        push_word(m, r, 0u);                    /* 0x097C02 */
        push_word(m, r, 0x01A0u);               /* 0x097C06 */
        push_word(m, r, d2w);                   /* 0x097C0A */
        push_word(m, r, d1w);                   /* 0x097C0C */
        push_word(m, r, 0u);                    /* 0x097C0E */
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)tens * 4))); /* 0x097C12 */
        push_long(m, r, 0x00097C1Cu);           /* 0x097C16 jsr $2a70.l */
        rc = Pb_002A70(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                         /* 0x097C1C lea.l $e(a7), a7 */
        d1w = (uint16_t)(d1w + 8u);             /* 0x097C20 addq.w #$8, d1 */
        r->d[1] = set_word(r->d[1], d1w);
    }

    d0 = (d0 >> 16) | (d0 << 16);               /* 0x097C22 swap d0 */
    r->d[0] = d0;
    push_word(m, r, 0u);                        /* 0x097C24 */
    push_word(m, r, 0x01A0u);                   /* 0x097C28 */
    push_word(m, r, d2w);                       /* 0x097C2C */
    push_word(m, r, d1w);                       /* 0x097C2E */
    push_word(m, r, 0u);                        /* 0x097C30 */
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x097C34 */
    push_long(m, r, 0x00097C3Eu);               /* 0x097C38 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                             /* 0x097C3E lea.l $e(a7), a7 */
    r->a[7] += 4u;                              /* 0x097C42 rts */
    return 0;
}

int Pb_096866(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t timer;
    int rc;

    push_long(m, r, 0x0009686Au);               /* 0x096866 bsr.w $974dc */
    if ((rc = sub_0974DC(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009686Eu);               /* 0x09686A bsr.w $974c0 */
    if ((rc = sub_0974C0(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096872u);               /* 0x09686E bsr.w $96b74 */
    if ((rc = sub_096B74(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096876u);               /* 0x096872 bsr.w $977cc */
    if ((rc = sub_0977CC(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009687Cu);               /* 0x096876 jsr $8a51c.l */
    if ((rc = Pb_08A51C(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x00096880u);               /* 0x09687C bsr.w $97b06 */
    if ((rc = sub_097B06(m, r)) < 0) {
        return rc;
    }
    r->d[0] = set_word(r->d[0], 0x0293u);       /* 0x096880 move.w #$293, d0 */
    push_long(m, r, 0x00096888u);               /* 0x096884 bsr.w $97bae */
    if ((rc = sub_097BAE(m, r)) < 0) {
        return rc;
    }
    timer = (int16_t)(rd16(m, a5 + 0x3088u) - 1u); /* 0x096888 subq.w #$1, $3088(a5) */
    wr16(m, a5 + 0x3088u, (uint16_t)timer);
    if (timer < 0) {                            /* 0x09688C bpl.b $96898 */
        wr16(m, a5 + 0x3088u, 0x0293u);         /* 0x09688E move.w #$293, $3088(a5) */
        wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096894 addq.w #$1, $3084(a5) */
    }
    r->a[7] += 4u;                              /* 0x096898 rts */
    return 0;
}
