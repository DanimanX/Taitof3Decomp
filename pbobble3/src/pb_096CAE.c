/* ROM 0x096CAE: select next-node index at A5+0x3072 and draw the target marker or call 0x096D48. */
#include "pb_auto.h"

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

int Pb_096CAE(const f3mem_t *m, f3regs_t *r)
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
