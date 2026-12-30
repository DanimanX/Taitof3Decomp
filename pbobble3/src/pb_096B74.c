/* ROM 0x096B74: draw the full map screen (completed markers, next target, player, paths, border, start, hero). */
#include "pb_auto.h"

/* ROM 0x0973AC: load path layout pointer from 0x098768[A5+0x305C] into A0. */
static int sub_0973AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    push_long(m, r, r->d[0]);                       /* 0x0973AC movem.l d0, -(a7) */
    d0 = rd16(m, a5 + 0x305Cu);                     /* 0x0973B6 move.w $305c(a5), d0 */
    r->a[0] = rd32(m, 0x098768u + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0973B0..0x0973BA */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0973BE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0973C2 rts */
    return 0;
}

/* ROM 0x0973C4: load stage marker table pointer from 0x0987AC[A5+0x305C] into A0. */
static int sub_0973C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    push_long(m, r, r->d[0]);                       /* 0x0973C4 movem.l d0, -(a7) */
    d0 = rd16(m, a5 + 0x305Cu);                     /* 0x0973CE move.w $305c(a5), d0 */
    r->a[0] = rd32(m, 0x0987ACu + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0973C8..0x0973D2 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0973D6 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0973DA rts */
    return 0;
}

/* ROM 0x09743E: look up board grid (X, Y) in (D0, D1) from table at 0x097450 indexed by D0.w * 4. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int32_t off = (int32_t)(int16_t)r->d[0] * 4;
    uint16_t y = rd16(m, 0x097452u + (uint32_t)off); /* 0x09743E move.w $97452(pc, d0.w*4), d1 */
    uint16_t x = rd16(m, 0x097450u + (uint32_t)off); /* 0x097446 move.w $97450(pc, d0.w*4), d0 */

    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);
    r->a[7] += 4u;                                  /* 0x09744E rts */
    return 0;
}

/* ROM 0x0979A2: transform world coordinates to screen space, clip, and push sprite via 0x002A70. */
static int sub_0979A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int16_t d0, d1, d2, d3;

    push_long(m, r, r->a[6]);                       /* 0x0979A2 link.w a6, #$0 */
    r->a[6] = r->a[7];

    r->a[7] -= 28u;                                 /* 0x0979A6 movem.l d0-d5/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, r->a[6] + 0x0008u);                /* 0x0979AA movea.l $8(a6), a0 */
    r->a[0] = a0;
    d0 = (int16_t)(rd16(m, r->a[6] + 0x000Cu) + 0x00A0); /* 0x0979AE..0x0979B2 */
    d1 = (int16_t)(0x0098 - (int16_t)rd16(m, r->a[6] + 0x000Eu)); /* 0x0979B6..0x0979BA */
    d2 = (int16_t)(((uint16_t)rd8(m, a0 + 1u) + 1u) << 3); /* 0x0979BE..0x0979CC */
    d3 = (int16_t)(((uint16_t)rd8(m, a0) + 1u) << 4);
    d0 = (int16_t)(d0 - d2 - (int16_t)rd16(m, a5 + 0x3064u)); /* 0x0979D0..0x0979D4 */
    d1 = (int16_t)(d1 - d3 + (int16_t)rd16(m, a5 + 0x3068u)); /* 0x0979D2..0x0979D8 */

    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    r->d[2] = (uint32_t)(uint16_t)d2;
    r->d[3] = (uint32_t)(uint16_t)d3;

    if (d0 <= 0x0140 && d1 <= 0x00E8) {             /* 0x0979DC..0x0979E6 */
        d2 = (int16_t)(-(int16_t)(d2 << 1));        /* 0x0979E8..0x0979EA */
        d3 = (int16_t)(-d3);                        /* 0x0979EC */
        r->d[2] = set_word(r->d[2], (uint16_t)d2);
        r->d[3] = set_word(r->d[3], (uint16_t)d3);
        if (d0 > d2 && d1 > d3) {                   /* 0x0979EE..0x0979F4 */
            push_word(m, r, rd16(m, r->a[6] + 0x0012u)); /* 0x0979F6 */
            push_word(m, r, rd16(m, r->a[6] + 0x0014u)); /* 0x0979FA */
            push_word(m, r, (uint16_t)d1);          /* 0x0979FE */
            push_word(m, r, (uint16_t)d0);          /* 0x097A00 */
            push_word(m, r, rd16(m, r->a[6] + 0x0010u)); /* 0x097A02 */
            push_long(m, r, a0);                    /* 0x097A06 */
            push_long(m, r, 0x097A0Eu);             /* 0x097A08 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0)
                return -1;
            r->a[7] += 14u;                         /* 0x097A0E lea.l $e(a7), a7 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x097A12 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;

    r->a[7] = r->a[6];                              /* 0x097A16 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x097A18 rts */
    return 0;
}

/* ROM 0x097A1A: transform world coordinates to screen space, clip, and push sprite via 0x08A5E2. */
static int sub_097A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int16_t d0, d1, d2, d3;

    push_long(m, r, r->a[6]);                       /* 0x097A1A link.w a6, #$0 */
    r->a[6] = r->a[7];

    r->a[7] -= 28u;                                 /* 0x097A1E movem.l d0-d5/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, r->a[6] + 0x0008u);                /* 0x097A22 movea.l $8(a6), a0 */
    r->a[0] = a0;
    d0 = (int16_t)(rd16(m, r->a[6] + 0x000Cu) + 0x00A0); /* 0x097A26..0x097A2A */
    d1 = (int16_t)(0x0098 - (int16_t)rd16(m, r->a[6] + 0x000Eu)); /* 0x097A2E..0x097A32 */
    d2 = (int16_t)(((uint16_t)rd8(m, a0 + 1u) + 1u) << 3); /* 0x097A36..0x097A44 */
    d3 = (int16_t)(((uint16_t)rd8(m, a0) + 1u) << 4);
    d0 = (int16_t)(d0 - d2 - (int16_t)rd16(m, a5 + 0x3064u)); /* 0x097A48..0x097A4C */
    d1 = (int16_t)(d1 - d3 + (int16_t)rd16(m, a5 + 0x3068u)); /* 0x097A4A..0x097A50 */

    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    r->d[2] = (uint32_t)(uint16_t)d2;
    r->d[3] = (uint32_t)(uint16_t)d3;

    if (d0 <= 0x0140 && d1 <= 0x00E8) {             /* 0x097A54..0x097A5E */
        d2 = (int16_t)(-(int16_t)(d2 << 1));        /* 0x097A60..0x097A62 */
        d3 = (int16_t)(-d3);                        /* 0x097A64 */
        r->d[2] = set_word(r->d[2], (uint16_t)d2);
        r->d[3] = set_word(r->d[3], (uint16_t)d3);
        if (d0 > d2 && d1 > d3) {                   /* 0x097A66..0x097A6C */
            d2 = (int16_t)(-(int16_t)rd16(m, r->a[6] + 0x0016u)); /* 0x097A6E..0x097A72 */
            r->d[2] = set_word(r->d[2], (uint16_t)d2);
            push_word(m, r, (uint16_t)d2);          /* 0x097A74 */
            push_word(m, r, rd16(m, r->a[6] + 0x0014u)); /* 0x097A76 */
            push_word(m, r, rd16(m, r->a[6] + 0x0012u)); /* 0x097A7A */
            push_word(m, r, rd16(m, r->a[6] + 0x0010u)); /* 0x097A7E */
            push_word(m, r, (uint16_t)d1);          /* 0x097A82 */
            push_word(m, r, (uint16_t)d0);          /* 0x097A84 */
            push_long(m, r, a0);                    /* 0x097A86 */
            push_long(m, r, 0x097A8Eu);             /* 0x097A88 jsr $8a5e2.l */
            if (Pb_08A5E2(m, r) < 0)
                return -1;
            r->a[7] += 16u;                         /* 0x097A8E lea.l $10(a7), a7 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x097A92 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;

    r->a[7] = r->a[6];                              /* 0x097A96 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x097A98 rts */
    return 0;
}

/* ROM 0x096DA0: draw visited/cleared stage marker sprites from list A5+0x3074.. until negative sentinel. */
static int sub_096DA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d6;

    push_long(m, r, 0x096DA4u);                     /* 0x096DA0 bsr.w $973c4 */
    sub_0973C4(m, r);
    a0 = r->a[0];

    a1 = a5 + 0x3074u;                              /* 0x096DA4 lea.l $3074(a5), a1 */
    d6 = 0u;                                        /* 0x096DA8 moveq #$0, d6 */
    r->a[1] = a1;
    r->d[6] = 0u;

    for (;;) {
        int16_t d7 = (int16_t)rd16(m, a1);          /* 0x096DAA move.w (a1)+, d7 */
        a1 += 2u;
        r->a[1] = a1;
        r->d[7] = set_word(r->d[7], (uint16_t)d7);
        if (d7 < 0)                                 /* 0x096DAC bmi.b $96dde */
            break;

        r->d[0] = set_word(r->d[0], (uint16_t)d7);  /* 0x096DAE move.w d7, d0 */
        push_long(m, r, 0x096DB4u);                 /* 0x096DB0 bsr.w $9743e */
        sub_09743E(m, r);

        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 0x0018u)); /* 0x096DB4 subi.w #$18, d1 */
        d6 = (d6 & 0xFFFFFF00u) | rd8(m, a0 + (int32_t)d7); /* 0x096DB8 move.b (a0, d7.w), d6 */
        r->d[6] = d6;

        push_word(m, r, 0x01A2u);                   /* 0x096DBC */
        push_word(m, r, 0u);                        /* 0x096DC0 */
        push_word(m, r, 0u);                        /* 0x096DC4 */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x096DC8 */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x096DCA */
        push_long(m, r, rd32(m, 0x096DE0u + (uint32_t)((int32_t)(int16_t)d6 * 4))); /* 0x096DCC */
        push_long(m, r, 0x096DD8u);                 /* 0x096DD4 bsr.w $979a2 */
        if (sub_0979A2(m, r) < 0)
            return -1;
        r->a[7] += 14u;                             /* 0x096DD8 lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x096DDE rts */
    return 0;
}

/* ROM 0x096D48: draw frame sprite 0x15FE4 and overlay sprite from table 0x096D8E at slot D0. */
static int sub_096D48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x096D8Eu;                        /* 0x096D48 lea.l $96d8e(pc), a0 */
    uint16_t y;

    r->a[0] = a0;
    push_long(m, r, 0x096D50u);                     /* 0x096D4C bsr.w $9743e */
    sub_09743E(m, r);

    y = (uint16_t)(r->d[1] - 0x0018u);              /* 0x096D50 subi.w #$18, d1 */
    r->d[1] = set_word(r->d[1], y);

    push_word(m, r, 0x01A2u);                       /* 0x096D54 */
    push_word(m, r, 0u);                            /* 0x096D58 */
    push_word(m, r, 0u);                            /* 0x096D5C */
    push_word(m, r, y);                             /* 0x096D60 */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x096D62 */
    push_long(m, r, 0x00015FE4u);                   /* 0x096D64 */
    push_long(m, r, 0x096D6Eu);                     /* 0x096D6A bsr.w $979a2 */
    if (sub_0979A2(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x096D6E lea.l $e(a7), a7 */

    push_word(m, r, (uint16_t)r->d[3]);             /* 0x096D72 */
    push_word(m, r, 0u);                            /* 0x096D74 */
    push_word(m, r, 0u);                            /* 0x096D78 */
    push_word(m, r, y);                             /* 0x096D7C */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x096D7E */
    push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)r->d[2] * 4))); /* 0x096D80 */
    push_long(m, r, 0x096D88u);                     /* 0x096D84 bsr.w $979a2 */
    if (sub_0979A2(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x096D88 lea.l $e(a7), a7 */

    r->a[7] += 4u;                                  /* 0x096D8C rts */
    return 0;
}

/* ROM 0x096CAE: select next-node index at A5+0x3072 and draw the target marker or call 0x096D48. */
static int sub_096CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x096D10u;                        /* 0x096CAE lea.l $96d10(pc), a0 */
    uint32_t a1, a2;
    uint16_t d7, d6, d2, d3;

    d7 = (uint16_t)((rd16(m, a5 + 0x3070u) << 1) + rd16(m, a5 + 0x3086u)); /* 0x096CB2..0x096CB8 */
    d6 = rd8(m, a0 + (int32_t)(int16_t)d7);         /* 0x096CBC..0x096CBE */
    wr16(m, a5 + 0x3072u, d6);                      /* 0x096CC2 move.w d6, $3072(a5) */

    r->d[7] = set_word(r->d[7], d7);
    r->d[6] = d6;
    r->d[2] = 0u;                                   /* 0x096CC6 moveq #$0, d2 */

    push_long(m, r, 0x096CCCu);                     /* 0x096CC8 bsr.w $973c4 */
    sub_0973C4(m, r);

    a1 = r->a[0];                                   /* 0x096CCC movea.l a0, a1 */
    a2 = 0x096D9Au;                                 /* 0x096CCE lea.l $96d9a(pc), a2 */
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], d6);                /* 0x096CD2 move.w d6, d0 */
    d2 = rd8(m, a1 + (int32_t)(int16_t)d6);         /* 0x096CD4 move.b (a1, d0.w), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d3 = rd16(m, a2 + (int32_t)(int16_t)d2 * 2);    /* 0x096CD8 move.w (a2, d2.w * 2), d3 */
    r->d[3] = set_word(r->d[3], d3);

    if (rd8(m, a5 + 0x308Bu) == 0u) {               /* 0x096CDC..0x096CE0 tst.b $308b(a5) ; bne.b */
        push_long(m, r, 0x096CE6u);                 /* 0x096CE2 bsr.w $96d48 */
        if (sub_096D48(m, r) < 0)
            return -1;
    } else {
        uint16_t y;
        push_long(m, r, 0x096CECu);                 /* 0x096CE8 bsr.w $9743e */
        sub_09743E(m, r);
        y = (uint16_t)(r->d[1] - 0x0018u);          /* 0x096CEC subi.w #$18, d1 */
        r->d[1] = set_word(r->d[1], y);
        push_word(m, r, 0x01A2u);                   /* 0x096CF0 */
        push_word(m, r, 0u);                        /* 0x096CF4 */
        push_word(m, r, 0u);                        /* 0x096CF8 */
        push_word(m, r, y);                         /* 0x096CFC */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x096CFE */
        push_long(m, r, 0x00016060u);               /* 0x096D00 */
        push_long(m, r, 0x096D0Au);                 /* 0x096D06 bsr.w $979a2 */
        if (sub_0979A2(m, r) < 0)
            return -1;
        r->a[7] += 14u;                             /* 0x096D0A lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x096CE6 / 0x096D0E rts */
    return 0;
}

/* ROM 0x096C62: draw player body/shadow sprites 0x16272 and 0x15EF2 at slot A5+0x3070. */
static int sub_096C62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t y;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3070u)); /* 0x096C62 */
    push_long(m, r, 0x096C6Au);                     /* 0x096C66 bsr.w $9743e */
    sub_09743E(m, r);

    y = (uint16_t)(r->d[1] - 0x0020u);              /* 0x096C6A subi.w #$20, d1 */
    r->d[1] = set_word(r->d[1], y);

    push_word(m, r, 0x01A2u);                       /* 0x096C6E */
    push_word(m, r, rd16(m, a5 + 0x3086u));         /* 0x096C72 */
    push_word(m, r, 0u);                            /* 0x096C76 */
    push_word(m, r, y);                             /* 0x096C7A */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x096C7C */
    push_long(m, r, 0x00016272u);                   /* 0x096C7E */
    push_long(m, r, 0x096C88u);                     /* 0x096C84 bsr.w $979a2 */
    if (sub_0979A2(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x096C88 lea.l $e(a7), a7 */

    r->d[2] = set_word(r->d[2], 0x01A3u);           /* 0x096C8C */
    push_word(m, r, 0x01A3u);                       /* 0x096C90 */
    push_word(m, r, rd16(m, a5 + 0x3086u));         /* 0x096C92 */
    push_word(m, r, 0u);                            /* 0x096C96 */
    push_word(m, r, y);                             /* 0x096C9A */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x096C9C */
    push_long(m, r, 0x00015EF2u);                   /* 0x096C9E */
    push_long(m, r, 0x096CA8u);                     /* 0x096CA4 bsr.w $979a2 */
    if (sub_0979A2(m, r) < 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x096CA8 lea.l $e(a7), a7 */

    r->a[7] += 4u;                                  /* 0x096CAC rts */
    return 0;
}

/* ROM 0x096E32: draw 8 orbiting path dots around (D0, D1) using A0/D2 and frame phase A5-0x622. */
static int sub_096E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t d6, d7;

    r->a[7] -= 32u;                                 /* 0x096E32 movem.l d0-d7, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);

    d6 = set_word(r->d[6], (uint16_t)(-(int16_t)rd16(m, a5 - 0x0622u)) & 0x00FFu); /* 0x096E36..0x096E3C */
    d7 = set_word(r->d[7], 7u);                     /* 0x096E40 move.w #$7, d7 */

    for (;;) {
        int32_t idx = (int32_t)(int16_t)d6 * 4;
        uint16_t d5 = rd16(m, 0x096E8Eu + (uint32_t)idx); /* 0x096E44 */
        uint16_t d4 = rd16(m, 0x096E8Cu + (uint32_t)idx); /* 0x096E4C */
        uint32_t d3 = (uint32_t)(uint16_t)d6 << 9;  /* 0x096E54..0x096E5A */

        d3 = (d3 >> 16) | (d3 << 16);               /* 0x096E5C swap d3 */
        d3 = set_word(d3, (uint16_t)(d3 ^ 1u));     /* 0x096E5E eori.w #$1, d3 */
        d4 = (uint16_t)(d4 + d0);                   /* 0x096E62 add.w d0, d4 */
        d5 = (uint16_t)(d5 + d1);                   /* 0x096E64 add.w d1, d5 */

        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], d4);
        r->d[5] = set_word(r->d[5], d5);
        r->d[6] = d6;
        r->d[7] = d7;

        push_word(m, r, d5);                        /* 0x096E66 */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x096E68 */
        push_word(m, r, (uint16_t)d3);              /* 0x096E6A */
        push_word(m, r, 0u);                        /* 0x096E6C */
        push_word(m, r, d5);                        /* 0x096E70 */
        push_word(m, r, d4);                        /* 0x096E72 */
        push_long(m, r, r->a[0]);                   /* 0x096E74 */
        push_long(m, r, 0x096E7Au);                 /* 0x096E76 bsr.w $97a1a */
        if (sub_097A1A(m, r) < 0)
            return -1;
        r->a[7] += 16u;                             /* 0x096E7A lea.l $10(a7), a7 */

        d6 = (d6 & 0xFFFFFF00u) | ((d6 + 0x20u) & 0xFFu); /* 0x096E7E addi.b #$20, d6 */
        d7 = set_word(d7, (uint16_t)(d7 - 1u));     /* 0x096E82 dbra d7, $96e44 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x096E86 movem.l (a7)+, d0-d7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                  /* 0x096E8A rts */
    return 0;
}

/* ROM 0x096DEC: draw animated path connectors for all active map edges (0..27). */
static int sub_096DEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x097308u;                        /* 0x096DEC lea.l $97308(pc), a1 */
    uint32_t a2 = 0x0972B8u;                        /* 0x096DF0 lea.l $972b8(pc), a2 */
    uint32_t a3 = 0x0972E0u;                        /* 0x096DF4 lea.l $972e0(pc), a3 */
    uint32_t a4;
    uint16_t d7 = 0u;
    uint8_t d6_b;

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    push_long(m, r, 0x096DFCu);                     /* 0x096DF8 bsr.w $973ac */
    sub_0973AC(m, r);

    a4 = r->a[0];                                   /* 0x096DFC movea.l a0, a4 */
    r->a[4] = a4;
    r->d[6] = 0u;                                   /* 0x096DFE moveq #$0, d6 */
    r->d[7] = 0u;                                   /* 0x096E00 moveq #$0, d7 */

    for (;;) {
        d6_b = rd8(m, a4);                          /* 0x096E02 move.b (a4)+, d6 */
        a4 += 1u;
        r->a[4] = a4;
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6_b;
        if ((int8_t)d6_b >= 0) {                    /* 0x096E04 bmi.w $96e28 */
            int32_t idx = (int32_t)(int16_t)r->d[6];
            uint32_t fn = rd32(m, a2 + (uint32_t)(idx * 4));
            uint32_t d0 = (uint32_t)(rd16(m, a5 - 0x0622u) >> 2); /* 0x096E0C..0x096E12 */

            r->a[0] = rd32(m, a3 + (uint32_t)(idx * 4)); /* 0x096E08 movea.l (a3, d6.w * 4), a0 */
            r->d[0] = d0;
            push_long(m, r, 0x096E18u);             /* 0x096E14 jsr ([a2, d6.w * 4]) */
            switch (fn) {
            case 0x09728Cu:                         /* ROM 0x09728C */
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(d0 & 1u) * 4));
                r->a[7] += 4u;
                break;
            case 0x097296u:                         /* ROM 0x097296 */
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(d0 & 3u) * 4));
                r->a[7] += 4u;
                break;
            case 0x0972A0u: {                       /* ROM 0x0972A0 */
                uint32_t q = d0 / 5u;
                uint32_t rem = d0 % 5u;
                uint32_t sw = (q << 16) | rem;
                (void)sw;
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)rem * 4));
                r->a[7] += 4u;
                break;
            }
            case 0x0972ACu: {                       /* ROM 0x0972AC */
                uint32_t rem = d0 % 7u;
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)rem * 4));
                r->a[7] += 4u;
                break;
            }
            default:
                return -1;
            }
            r->d[0] = d0;
            r->a[0] = d0;                           /* 0x096E18 movea.l d0, a0 */
            r->d[0] = set_word(r->d[0], d7);        /* 0x096E1A move.w d7, d0 */
            push_long(m, r, 0x096E20u);             /* 0x096E1C bsr.w $9743e */
            sub_09743E(m, r);
            r->d[2] = set_word(r->d[2], rd16(m, a1 + (uint32_t)(idx * 2))); /* 0x096E20 */
            push_long(m, r, 0x096E28u);             /* 0x096E24 bsr.w $96e32 */
            if (sub_096E32(m, r) < 0)
                return -1;
        }
        d7 = (uint16_t)(d7 + 1u);                   /* 0x096E28 addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7);
        if ((int16_t)d7 > 0x001B)                   /* 0x096E2A..0x096E2E cmpi.w #$1b, d7 ; ble.b */
            break;
    }

    r->a[7] += 4u;                                  /* 0x096E30 rts */
    return 0;
}

/* ROM 0x096B92: draw 27 board frame/border sprite pieces using table 0x096BC4 and coord table 0x09743E. */
static int sub_096B92(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7 = 0x001Au;                          /* 0x096B92 moveq #$1a, d7 */
    r->d[7] = 0x1Au;

    for (;;) {
        r->d[0] = set_word(r->d[0], (uint16_t)(d7 + 1u)); /* 0x096B94..0x096B96 */
        push_long(m, r, 0x096B9Cu);                 /* 0x096B98 bsr.w $9743e */
        sub_09743E(m, r);

        push_word(m, r, (uint16_t)r->d[1]);         /* 0x096B9C */
        push_word(m, r, 0x01A1u);                   /* 0x096B9E */
        push_word(m, r, 0u);                        /* 0x096BA2 */
        push_word(m, r, 0u);                        /* 0x096BA6 */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x096BAA */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x096BAC */
        push_long(m, r, rd32(m, 0x096BC4u + (uint32_t)((int32_t)(int16_t)d7 * 4))); /* 0x096BAE */
        push_long(m, r, 0x096BBAu);                 /* 0x096BB6 bsr.w $97a1a */
        if (sub_097A1A(m, r) < 0)
            return -1;
        r->a[7] += 16u;                             /* 0x096BBA lea.l $10(a7), a7 */

        d7 = (uint16_t)(d7 - 1u);                   /* 0x096BBE dbra d7, $96b94 */
        r->d[7] = set_word(r->d[7], d7);
        if (d7 == 0xFFFFu)
            break;
    }

    r->a[7] += 4u;                                  /* 0x096BC2 rts */
    return 0;
}

/* ROM 0x096C30: draw start-slot sprite 0x15F6C when A5+0x3070 is zero. */
static int sub_096C30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x3070u) == 0u) {              /* 0x096C30..0x096C34 */
        uint16_t y;
        r->d[0] = 0u;                               /* 0x096C36 moveq #$0, d0 */
        push_long(m, r, 0x096C3Cu);                 /* 0x096C38 bsr.w $9743e */
        sub_09743E(m, r);

        y = (uint16_t)(r->d[1] - 0x0020u);          /* 0x096C3C subi.w #$20, d1 */
        r->d[1] = set_word(r->d[1], y);
        push_word(m, r, y);                         /* 0x096C40 */
        push_word(m, r, 0x01A1u);                   /* 0x096C42 */
        push_word(m, r, 0u);                        /* 0x096C46 */
        push_word(m, r, 0u);                        /* 0x096C4A */
        push_word(m, r, y);                         /* 0x096C4E */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x096C50 */
        push_long(m, r, 0x00015F6Cu);               /* 0x096C52 */
        push_long(m, r, 0x096C5Cu);                 /* 0x096C58 bsr.w $97a1a */
        if (sub_097A1A(m, r) < 0)
            return -1;
        r->a[7] += 16u;                             /* 0x096C5C lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x096C60 rts */
    return 0;
}

/* ROM 0x096AA2: draw the active player/character sprite using lookup tables at 0x097C74..0x097CB4. */
static int sub_096AA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x097C84u;                        /* 0x096AA2 */
    uint32_t a1 = 0x097C74u;                        /* 0x096AA6 */
    uint32_t a2 = 0x097CA4u;                        /* 0x096AAA */
    uint32_t a3 = 0x096AFCu;                        /* 0x096AAE */
    uint32_t d0;
    uint16_t d1, d2, d3;

    d0 = rd8(m, a5 + 0x308Au);                      /* 0x096AB2..0x096AB4 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, rd32(m, a3 + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x096AB8 */
    d1 = (uint16_t)(rd16(m, a5 + 0x3090u) - 1u);    /* 0x096ABC..0x096AC0 */
    d2 = (uint16_t)(rd16(m, a5 + 0x3086u) ^ rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x096AC2..0x096ACA */
    d3 = rd16(m, a5 + 0x308Eu);                     /* 0x096ACC */
    a3 = 0x097CB4u + (uint32_t)((int32_t)(int16_t)d0 * 4); /* 0x096AD0..0x096AD6 */
    d3 = (uint16_t)(d3 + rd16(m, a3 + (uint32_t)((int32_t)(int16_t)d2 * 2))); /* 0x096ADA */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);

    push_word(m, r, d1);                            /* 0x096ADE */
    push_word(m, r, rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x096AE0 */
    push_word(m, r, d2);                            /* 0x096AE4 */
    push_word(m, r, 0u);                            /* 0x096AE6 */
    push_word(m, r, d1);                            /* 0x096AEA */
    push_word(m, r, d3);                            /* 0x096AEC */
    push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x096AEE */
    push_long(m, r, 0x096AF6u);                     /* 0x096AF2 bsr.w $97a1a */
    if (sub_097A1A(m, r) < 0)
        return -1;
    r->a[7] += 16u;                                 /* 0x096AF6 lea.l $10(a7), a7 */
    r->a[7] += 4u;                                  /* 0x096AFA rts */
    return 0;
}

int Pb_096B74(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x096B78u);                     /* 0x096B74 bsr.w $96da0 */
    if (sub_096DA0(m, r) < 0)
        return -1;
    push_long(m, r, 0x096B7Cu);                     /* 0x096B78 bsr.w $96cae */
    if (sub_096CAE(m, r) < 0)
        return -1;
    push_long(m, r, 0x096B80u);                     /* 0x096B7C bsr.w $96c62 */
    if (sub_096C62(m, r) < 0)
        return -1;
    push_long(m, r, 0x096B84u);                     /* 0x096B80 bsr.w $96dec */
    if (sub_096DEC(m, r) < 0)
        return -1;
    push_long(m, r, 0x096B88u);                     /* 0x096B84 bsr.w $96b92 */
    if (sub_096B92(m, r) < 0)
        return -1;
    push_long(m, r, 0x096B8Cu);                     /* 0x096B88 bsr.w $96c30 */
    if (sub_096C30(m, r) < 0)
        return -1;
    push_long(m, r, 0x096B90u);                     /* 0x096B8C bsr.w $96aa2 */
    if (sub_096AA2(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                  /* 0x096B90 rts */
    return 0;
}
