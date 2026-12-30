/* ROM 0x0968FE: run stage-select confirm flash state 8, toggling A5+0x308B and waiting for join or timer. */
#include "pb_auto.h"

/* ROM 0x09743E: look up board slot D0.w position (X -> D0.w, Y -> D1.w) from table at 0x097450. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int32_t idx = (int32_t)(int16_t)r->d[0] * 4;
    r->d[1] = set_word(r->d[1], rd16(m, (uint32_t)(0x00097452 + idx))); /* 0x09743E */
    r->d[0] = set_word(r->d[0], rd16(m, (uint32_t)(0x00097450 + idx))); /* 0x097446 */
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

    a0 = rd32(m, r->a[6] + 0x08u);              /* 0x0979AA */
    d0w = (int16_t)(rd16(m, r->a[6] + 0x0Cu) + 0x00A0u);
    d1w = (int16_t)(0x0098u - rd16(m, r->a[6] + 0x0Eu));
    d2w = (int16_t)rd8(m, a0 + 1u);
    d3w = (int16_t)rd8(m, a0);
    d2w = (int16_t)((d2w + 1) << 3);
    d3w = (int16_t)((d3w + 1) << 4);
    d0w = (int16_t)(d0w - d2w);
    d1w = (int16_t)(d1w - d3w);
    d0w = (int16_t)(d0w - (int16_t)rd16(m, a5 + 0x3064u));
    d1w = (int16_t)(d1w + (int16_t)rd16(m, a5 + 0x3068u));

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = (uint32_t)(uint16_t)d2w;
    r->d[3] = (uint32_t)(uint16_t)d3w;

    if (d0w <= 0x0140 && d1w <= 0x00E8) {       /* 0x0979DC..0x0979E6 */
        d2w = (int16_t)(-(int16_t)((uint16_t)d2w << 1));
        d3w = (int16_t)(-d3w);
        r->d[2] = set_word(r->d[2], (uint16_t)d2w);
        r->d[3] = set_word(r->d[3], (uint16_t)d3w);
        if (d0w > d2w && d1w > d3w) {           /* 0x0979EE..0x0979F4 */
            push_word(m, r, rd16(m, r->a[6] + 0x12u));
            push_word(m, r, rd16(m, r->a[6] + 0x14u));
            push_word(m, r, (uint16_t)d1w);
            push_word(m, r, (uint16_t)d0w);
            push_word(m, r, rd16(m, r->a[6] + 0x10u));
            push_long(m, r, a0);
            push_long(m, r, 0x00097A0Eu);       /* 0x097A08 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 14u;                     /* 0x097A0E */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x097A12 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] = r->a[6];                          /* 0x097A16 */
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
    r->a[7] -= 28u;                             /* 0x097A1E */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, r->a[6] + 0x08u);              /* 0x097A22 */
    d0w = (int16_t)(rd16(m, r->a[6] + 0x0Cu) + 0x00A0u);
    d1w = (int16_t)(0x0098u - rd16(m, r->a[6] + 0x0Eu));
    d2w = (int16_t)rd8(m, a0 + 1u);
    d3w = (int16_t)rd8(m, a0);
    d2w = (int16_t)((d2w + 1) << 3);
    d3w = (int16_t)((d3w + 1) << 4);
    d0w = (int16_t)(d0w - d2w);
    d1w = (int16_t)(d1w - d3w);
    d0w = (int16_t)(d0w - (int16_t)rd16(m, a5 + 0x3064u));
    d1w = (int16_t)(d1w + (int16_t)rd16(m, a5 + 0x3068u));

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->d[1] = set_word(r->d[1], (uint16_t)d1w);
    r->d[2] = (uint32_t)(uint16_t)d2w;
    r->d[3] = (uint32_t)(uint16_t)d3w;

    if (d0w <= 0x0140 && d1w <= 0x00E8) {       /* 0x097A54..0x097A5E */
        d2w = (int16_t)(-(int16_t)((uint16_t)d2w << 1));
        d3w = (int16_t)(-d3w);
        r->d[2] = set_word(r->d[2], (uint16_t)d2w);
        r->d[3] = set_word(r->d[3], (uint16_t)d3w);
        if (d0w > d2w && d1w > d3w) {           /* 0x097A66..0x097A6C */
            d2w = (int16_t)(-(int16_t)rd16(m, r->a[6] + 0x16u));
            r->d[2] = set_word(r->d[2], (uint16_t)d2w);
            push_word(m, r, (uint16_t)d2w);
            push_word(m, r, rd16(m, r->a[6] + 0x14u));
            push_word(m, r, rd16(m, r->a[6] + 0x12u));
            push_word(m, r, rd16(m, r->a[6] + 0x10u));
            push_word(m, r, (uint16_t)d1w);
            push_word(m, r, (uint16_t)d0w);
            push_long(m, r, a0);
            push_long(m, r, 0x00097A8Eu);       /* 0x097A88 jsr $8a5e2.l */
            if ((rc = Pb_08A5E2(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 16u;                     /* 0x097A8E */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x097A92 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[7] += 28u;
    r->a[7] = r->a[6];                          /* 0x097A96 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x097A98 rts */
    return 0;
}

/* ROM 0x0978D4: step 3 background palette cycling slots at A5+0x3092 via Pb_002E0E. */
static int sub_0978D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = a5 + 0x3092u;
    int16_t d7w = 2;
    int16_t cnt;
    uint16_t d0w;
    uint32_t a0;
    int rc;

    r->a[7] -= 16u;                             /* 0x0978D4 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[7]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[4]);

    r->a[4] = a4;                               /* 0x0978D8 */
    do {
        r->d[7] = set_word(r->d[7], (uint16_t)d7w); /* 0x0978DC */
        cnt = (int16_t)(rd16(m, a4 + 2u) - 1u); /* 0x0978E0 */
        wr16(m, a4 + 2u, (uint16_t)cnt);
        if (cnt <= 0) {                         /* 0x0978E4 */
            wr16(m, a4 + 2u, rd16(m, a4));      /* 0x0978E6 */
            d0w = (uint16_t)(rd16(m, a4 + 6u) + 1u); /* 0x0978EA..0x0978EE */
            if ((int16_t)d0w >= (int16_t)rd16(m, a4 + 4u)) { /* 0x0978F0..0x0978F4 */
                d0w = 0u;
            }
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a4 + 6u, d0w);              /* 0x0978F8 */
            a0 = rd32(m, a4 + 0x0Au);           /* 0x0978FC */
            a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x097900 */
            r->a[0] = a0;
            push_word(m, r, 0x0010u);           /* 0x097904 */
            push_word(m, r, rd16(m, a4 + 8u));  /* 0x097908 */
            push_long(m, r, a0);                /* 0x09790C */
            push_long(m, r, 0x00097914u);       /* 0x09790E jsr $2e0e.l */
            if ((rc = Pb_002E0E(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 8u;                      /* 0x097914 */
        }
        a4 += 0x0Eu;                            /* 0x097918 */
        r->a[4] = a4;
        d7w--;
    } while (d7w >= 0);                         /* 0x09791C */

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x097920 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[4] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                              /* 0x097924 rts */
    return 0;
}

/* ROM 0x0974DC: clamp camera Y A5+0x3068 and camera X A5+0x3064 to stage bounds. */
static int sub_0974DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t d0w = (int16_t)rd16(m, a5 + 0x3068u); /* 0x0974DC */

    if (d0w > 0x0148) {
        d0w = 0x0148;
        wr16(m, a5 + 0x306Au, 0u);
    }
    if (d0w < (int16_t)0xFFE0u) {
        d0w = (int16_t)0xFFE0u;
        wr16(m, a5 + 0x306Au, 0u);
    }
    wr16(m, a5 + 0x3068u, (uint16_t)d0w);

    d0w = (int16_t)rd16(m, a5 + 0x3064u);
    if (d0w < (int16_t)rd16(m, a5 + 0x306Cu)) {
        d0w = (int16_t)rd16(m, a5 + 0x306Cu);
    }
    if (d0w > (int16_t)rd16(m, a5 + 0x306Eu)) {
        d0w = (int16_t)rd16(m, a5 + 0x306Eu);
    }
    wr16(m, a5 + 0x3064u, (uint16_t)d0w);

    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    r->a[7] += 4u;                              /* 0x09751C rts */
    return 0;
}

/* ROM 0x0974C0: copy camera X/Y A5+0x3064/0x3068 to playfield scroll A5-0x650/-0x648. */
static int sub_0974C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    d0w = (uint16_t)(rd16(m, a5 + 0x3064u) - 0x00A0u);
    wr16(m, a5 - 0x0650u, d0w);
    d0w = (uint16_t)(-(int16_t)rd16(m, a5 + 0x3068u) - 0x0100u);
    wr16(m, a5 - 0x0648u, d0w);
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                              /* 0x0974DA rts */
    return 0;
}

/* ROM 0x0973AC: load stage node-type table pointer for A5+0x305C into A0. */
static int sub_0973AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, r->d[0]);                   /* 0x0973AC */
    d0w = rd16(m, a5 + 0x305Cu);
    r->a[0] = rd32(m, 0x00098768u + (uint32_t)((int32_t)(int16_t)d0w * 4));
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0973C2 rts */
    return 0;
}

/* ROM 0x0973C4: load stage node-icon table pointer for A5+0x305C into A0. */
static int sub_0973C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, r->d[0]);                   /* 0x0973C4 */
    d0w = rd16(m, a5 + 0x305Cu);
    r->a[0] = rd32(m, 0x000987ACu + (uint32_t)((int32_t)(int16_t)d0w * 4));
    r->d[0] = rd32(m, r->a[7]);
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
    if ((rc = sub_0973C4(m, r)) < 0) return rc;

    a1 = a5 + 0x3074u;                          /* 0x096DA4 */
    d6 = 0u;
    for (;;) {
        d7w = (int16_t)rd16(m, a1);             /* 0x096DAA */
        a1 += 2u;
        r->a[1] = a1;
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        if (d7w < 0) break;
        r->d[0] = set_word(r->d[0], (uint16_t)d7w);
        push_long(m, r, 0x00096DB4u);           /* 0x096DB0 bsr.w $9743e */
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u));
        d6 = (d6 & 0xFFFFFF00u) | rd8(m, r->a[0] + (uint32_t)(int32_t)d7w);
        r->d[6] = d6;
        push_word(m, r, 0x01A2u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, rd32(m, 0x00096DE0u + (uint32_t)((int32_t)(int16_t)d6 * 4)));
        push_long(m, r, 0x00096DD8u);           /* 0x096DD4 bsr.w $979a2 */
        if ((rc = sub_0979A2(m, r)) < 0) return rc;
        r->a[7] += 14u;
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

    r->a[0] = 0x00096D10u;                      /* 0x096CAE */
    d7w = (uint16_t)((rd16(m, a5 + 0x3070u) << 1) + rd16(m, a5 + 0x3086u));
    r->d[7] = set_word(r->d[7], d7w);
    d6w = (uint16_t)rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d7w);
    r->d[6] = (uint32_t)d6w;
    wr16(m, a5 + 0x3072u, d6w);
    r->d[2] = 0u;
    push_long(m, r, 0x00096CCCu);               /* 0x096CC8 bsr.w $973c4 */
    if ((rc = sub_0973C4(m, r)) < 0) return rc;
    r->a[1] = r->a[0];
    r->a[2] = 0x00096D9Au;
    r->d[0] = set_word(r->d[0], d6w);
    d2 = (uint32_t)rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d6w);
    r->d[2] = d2;
    d3w = rd16(m, r->a[2] + (uint32_t)((int32_t)(int16_t)d2 * 2));
    r->d[3] = set_word(r->d[3], d3w);

    if (rd8(m, a5 + 0x308Bu) == 0u) {           /* 0x096CDC..0x096CE0 */
        push_long(m, r, 0x00096CE6u);           /* 0x096CE2 bsr.w $96d48 */
        r->a[0] = 0x00096D8Eu;                  /* 0x096D48 */
        push_long(m, r, 0x00096D50u);           /* 0x096D4C bsr.w $9743e */
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u));
        push_word(m, r, 0x01A2u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00015FE4u);
        push_long(m, r, 0x00096D6Eu);           /* 0x096D6A bsr.w $979a2 */
        if ((rc = sub_0979A2(m, r)) < 0) return rc;
        r->a[7] += 14u;
        push_word(m, r, (uint16_t)r->d[3]);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)r->d[2] * 4)));
        push_long(m, r, 0x00096D88u);           /* 0x096D84 bsr.w $979a2 */
        if ((rc = sub_0979A2(m, r)) < 0) return rc;
        r->a[7] += 14u;
        r->a[7] += 4u;                          /* 0x096D8C rts */
        r->a[7] += 4u;                          /* 0x096CE6 rts */
        return 0;
    }

    push_long(m, r, 0x00096CECu);               /* 0x096CE8 bsr.w $9743e */
    if ((rc = sub_09743E(m, r)) < 0) return rc;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x18u));
    push_word(m, r, 0x01A2u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00016060u);
    push_long(m, r, 0x00096D0Au);               /* 0x096D06 bsr.w $979a2 */
    if ((rc = sub_0979A2(m, r)) < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;                              /* 0x096D0E rts */
    return 0;
}

/* ROM 0x096C62: draw player signpost/arrow at current node A5+0x3070 with direction A5+0x3086. */
static int sub_096C62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3070u)); /* 0x096C62 */
    push_long(m, r, 0x00096C6Au);               /* 0x096C66 bsr.w $9743e */
    if ((rc = sub_09743E(m, r)) < 0) return rc;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x20u));
    push_word(m, r, 0x01A2u);
    push_word(m, r, rd16(m, a5 + 0x3086u));
    push_word(m, r, 0u);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00016272u);
    push_long(m, r, 0x00096C88u);               /* 0x096C84 bsr.w $979a2 */
    if ((rc = sub_0979A2(m, r)) < 0) return rc;
    r->a[7] += 14u;

    r->d[2] = set_word(r->d[2], 0x01A3u);
    push_word(m, r, 0x01A3u);
    push_word(m, r, rd16(m, a5 + 0x3086u));
    push_word(m, r, 0u);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00015EF2u);
    push_long(m, r, 0x00096CA8u);               /* 0x096CA4 bsr.w $979a2 */
    if ((rc = sub_0979A2(m, r)) < 0) return rc;
    r->a[7] += 14u;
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

    r->a[7] -= 32u;                             /* 0x096E32 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);

    d6w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x0622u)) & 0x00FFu;
    r->d[6] = set_word(r->d[6], d6w);
    d7w = 7;
    do {
        d5w = rd16(m, 0x00096E8Eu + (uint32_t)d6w * 4u);
        d4w = rd16(m, 0x00096E8Cu + (uint32_t)d6w * 4u);
        d3 = ((uint32_t)d6w) << 9;
        d3 = (d3 >> 16) | (d3 << 16);
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 ^ 1u);
        d4w = (uint16_t)(d4w + d0w);
        d5w = (uint16_t)(d5w + d1w);
        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);

        push_word(m, r, d5w);
        push_word(m, r, d2w);
        push_word(m, r, (uint16_t)d3);
        push_word(m, r, 0u);
        push_word(m, r, d5w);
        push_word(m, r, d4w);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x00096E7Au);           /* 0x096E76 bsr.w $97a1a */
        if ((rc = sub_097A1A(m, r)) < 0) return rc;
        r->a[7] += 16u;
        d6w = (d6w & 0xFF00u) | (uint8_t)(d6w + 0x20u);
        r->d[6] = set_word(r->d[6], d6w);
        d7w--;
    } while (d7w >= 0);

    r->d[0] = rd32(m, r->a[7] + 0u);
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
    uint32_t a1 = 0x00097308u, a2 = 0x000972B8u, a3 = 0x000972E0u, a4, target, q;
    uint32_t d6 = 0u, d7 = 0u, d0;
    uint8_t b;
    int rc;

    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    push_long(m, r, 0x00096DFCu);               /* 0x096DF8 bsr.w $973ac */
    if ((rc = sub_0973AC(m, r)) < 0) return rc;
    a4 = r->a[0];
    r->a[4] = a4;

    do {
        b = rd8(m, a4);                         /* 0x096E02 */
        a4 += 1u;
        r->a[4] = a4;
        d6 = (d6 & 0xFFFFFF00u) | b;
        r->d[6] = d6;
        if ((int8_t)b >= 0) {
            r->a[0] = rd32(m, a3 + (uint32_t)((int32_t)(int16_t)d6 * 4));
            d0 = (uint32_t)rd16(m, a5 - 0x0622u) >> 2;
            r->d[0] = d0;
            target = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d6 * 4));
            push_long(m, r, 0x00096E18u);
            if (target == 0x0009728Cu) {
                d0 = set_word(d0, (uint16_t)(d0 & 1u));
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x00097296u) {
                d0 = set_word(d0, (uint16_t)(d0 & 3u));
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x000972A0u) {
                q = d0 / 5u;
                d0 = ((d0 % 5u) << 16) | q;
                d0 = (d0 >> 16) | (d0 << 16);
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else if (target == 0x000972ACu) {
                q = d0 / 7u;
                d0 = ((d0 % 7u) << 16) | q;
                d0 = (d0 >> 16) | (d0 << 16);
                d0 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4));
                r->a[7] += 4u;
            } else {
                return -1;
            }
            r->d[0] = d0;
            r->a[0] = d0;
            r->d[0] = set_word(d0, (uint16_t)d7);
            push_long(m, r, 0x00096E20u);       /* 0x096E1C bsr.w $9743e */
            if ((rc = sub_09743E(m, r)) < 0) return rc;
            r->d[2] = set_word(r->d[2], rd16(m, a1 + (uint32_t)((int32_t)(int16_t)d6 * 2)));
            push_long(m, r, 0x00096E28u);       /* 0x096E24 bsr.w $96e32 */
            if ((rc = sub_096E32(m, r)) < 0) return rc;
        }
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u));
        r->d[7] = d7;
    } while ((int16_t)d7 <= 0x001B);

    r->a[7] += 4u;                              /* 0x096E30 rts */
    return 0;
}

/* ROM 0x096B92: draw 27 static map node labels/tiles via sub_097A1A. */
static int sub_096B92(const f3mem_t *m, f3regs_t *r)
{
    int16_t d7w = 0x1A;
    int rc;

    do {
        r->d[7] = set_word(r->d[7], (uint16_t)d7w);
        r->d[0] = set_word(r->d[0], (uint16_t)(d7w + 1));
        push_long(m, r, 0x00096B9Cu);           /* 0x096B98 bsr.w $9743e */
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, rd32(m, 0x00096BC4u + (uint32_t)(int32_t)d7w * 4u));
        push_long(m, r, 0x00096BBAu);           /* 0x096BB6 bsr.w $97a1a */
        if ((rc = sub_097A1A(m, r)) < 0) return rc;
        r->a[7] += 16u;
        d7w--;
    } while (d7w >= 0);
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[7] += 4u;                              /* 0x096BC2 rts */
    return 0;
}

/* ROM 0x096C30: draw start node plaque when A5+0x3070 == 0. */
static int sub_096C30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, a5 + 0x3070u) == 0u) {
        r->d[0] = 0u;
        push_long(m, r, 0x00096C3Cu);           /* 0x096C38 bsr.w $9743e */
        if ((rc = sub_09743E(m, r)) < 0) return rc;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x20u));
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00015F6Cu);
        push_long(m, r, 0x00096C5Cu);           /* 0x096C58 bsr.w $97a1a */
        if ((rc = sub_097A1A(m, r)) < 0) return rc;
        r->a[7] += 16u;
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

    r->a[0] = 0x00097C84u;                      /* 0x096AA2 */
    r->a[1] = 0x00097C74u;
    r->a[2] = 0x00097CA4u;
    r->a[3] = 0x00096AFCu;
    d0w = (uint16_t)rd8(m, a5 + 0x308Au);
    ptr = rd32(m, r->a[3] + (uint32_t)d0w * 4u);
    d0w = (uint16_t)rd8(m, ptr);
    r->d[0] = (uint32_t)d0w;
    d1w = (uint16_t)(rd16(m, a5 + 0x3090u) - 1u);
    r->d[1] = set_word(r->d[1], d1w);
    d2w = rd16(m, a5 + 0x3086u);
    d3w = rd16(m, r->a[2] + (uint32_t)d0w * 2u);
    d2w ^= d3w;
    r->d[2] = set_word(r->d[2], d2w);
    d3w = rd16(m, a5 + 0x308Eu);
    r->a[3] = 0x00097CB4u + (uint32_t)d0w * 4u;
    d3w = (uint16_t)(d3w + rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)d2w * 2)));
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, d1w);
    push_word(m, r, rd16(m, r->a[1] + (uint32_t)d0w * 2u));
    push_word(m, r, d2w);
    push_word(m, r, 0u);
    push_word(m, r, d1w);
    push_word(m, r, d3w);
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)d0w * 4u));
    push_long(m, r, 0x00096AF6u);               /* 0x096AF2 bsr.w $97a1a */
    if ((rc = sub_097A1A(m, r)) < 0) return rc;
    r->a[7] += 16u;
    r->a[7] += 4u;                              /* 0x096AFA rts */
    return 0;
}

/* ROM 0x096B74: draw entire stage-select map scene. */
static int sub_096B74(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00096B78u);               /* 0x096B74 bsr.w $96da0 */
    if ((rc = sub_096DA0(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B7Cu);               /* 0x096B78 bsr.w $96cae */
    if ((rc = sub_096CAE(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B80u);               /* 0x096B7C bsr.w $96c62 */
    if ((rc = sub_096C62(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B84u);               /* 0x096B80 bsr.w $96dec */
    if ((rc = sub_096DEC(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B88u);               /* 0x096B84 bsr.w $96b92 */
    if ((rc = sub_096B92(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B8Cu);               /* 0x096B88 bsr.w $96c30 */
    if ((rc = sub_096C30(m, r)) < 0) return rc;
    push_long(m, r, 0x00096B90u);               /* 0x096B8C bsr.w $96aa2 */
    if ((rc = sub_096AA2(m, r)) < 0) return rc;
    r->a[7] += 4u;                              /* 0x096B90 rts */
    return 0;
}

/* ROM 0x0977CC: scroll map sky tilemap layer at 0x613000 and update A5-0x638. */
static int sub_0977CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t v30bc = rd32(m, a5 + 0x30BCu) - 0x4000u;
    int32_t v30c0 = (int32_t)(rd32(m, a5 + 0x30C0u) - 0x4000u);
    uint16_t d1w, d2w;
    uint32_t d0;
    int rc;

    wr32(m, a5 + 0x30BCu, v30bc);
    wr32(m, a5 + 0x30C0u, (uint32_t)v30c0);
    if (v30c0 < 0) {                            /* 0x0977DC */
        wr32(m, a5 + 0x30C0u, (uint32_t)v30c0 + 0x00200000u);
        wr16(m, a5 + 0x30C4u, (uint16_t)(rd16(m, a5 + 0x30C4u) - 2u));
        d0 = 0u;
        d1w = rd16(m, a5 + 0x30C4u) & 0x001Fu;
        d2w = rd16(m, a5 + 0x30C6u);
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);

        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0u);
        push_word(m, r, 0x0020u);
        d0 = (uint32_t)(int32_t)(int16_t)((uint16_t)(d1w << 7));
        d0 += 0x00613000u;
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], (uint16_t)(d1w << 7));
        push_long(m, r, d0);
        push_long(m, r, rd32(m, 0x00097844u + (uint32_t)((int32_t)(int16_t)d2w * 4)));
        push_long(m, r, 0x00097826u);           /* 0x097820 jsr $53a0.l */
        if ((rc = Pb_0053A0(m, r)) < 0) return rc;
        r->a[7] += 16u;

        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        d2w = (uint16_t)(d2w + 1u);
        if ((int16_t)d2w < 0x15) {
            r->d[2] = set_word(r->d[2], d2w);
        } else {
            d2w = 0u;
            r->d[2] = 0u;
        }
        wr16(m, a5 + 0x30C6u, d2w);
    }
    wr32(m, a5 - 0x0638u, v30bc);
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

    d7w = (uint16_t)rd8(m, a5 + 0x308Au);
    r->d[7] = (uint32_t)d7w;
    r->a[0] = 0x00096AFCu;
    ptr = rd32(m, r->a[0] + (uint32_t)d7w * 4u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, ptr);
    d0w = (uint16_t)r->d[0];
    r->a[0] = 0x00097B7Eu;
    d1 = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 4));
    r->d[1] = d1;
    r->a[0] = 0x00097B76u;
    d5w = rd16(m, r->a[0] + (uint32_t)d7w * 4u);
    d6w = rd16(m, r->a[0] + 2u + (uint32_t)d7w * 4u);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);

    d5w = (uint16_t)(d5w - 8u);
    d6w = (uint16_t)(d6w - 8u);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);

    push_word(m, r, 0u);
    push_word(m, r, 0x01B1u);
    push_word(m, r, d6w);
    push_word(m, r, d5w);
    push_word(m, r, 0u);
    push_long(m, r, 0x0001F06Au);
    push_long(m, r, 0x00097B4Cu);               /* 0x097B46 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;

    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[0] = 0x00097B9Eu;
    push_word(m, r, 0u);
    push_word(m, r, rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0w * 2)));
    push_word(m, r, (uint16_t)r->d[6]);
    push_word(m, r, (uint16_t)r->d[5]);
    push_word(m, r, 0u);
    push_long(m, r, d1);
    push_long(m, r, 0x00097B70u);               /* 0x097B6A jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;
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

    d2w = (uint16_t)rd8(m, a5 + 0x308Au);
    r->a[0] = 0x00097B76u;
    d1w = rd16(m, r->a[0] + (uint32_t)d2w * 4u);
    d2w = (uint16_t)(rd16(m, r->a[0] + 2u + (uint32_t)d2w * 4u) - 0x28u);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (uint32_t)d2w;

    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);

    r->a[0] = 0x00097C6Cu;
    r->d[0] = set_word(r->d[0], d1w);
    r->d[1] = set_word(r->d[1], d2w);
    r->d[2] = set_word(r->d[2], 0x01A0u);
    push_long(m, r, 0x00097BDCu);               /* 0x097BD6 jsr $8a8a8.l */
    if ((rc = Pb_08A8A8(m, r)) < 0) return rc;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    d1w = (uint16_t)((uint16_t)r->d[1] + 0x10u - 4u);
    d2w = (uint16_t)((uint16_t)r->d[2] + 0x10u);
    r->a[0] = 0x00097C44u;

    d0 = (uint32_t)(int32_t)(int16_t)r->d[0];
    q = d0 / 0x3Cu;
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0x3Cu) << 16) | q;
    }
    d0 = (uint32_t)(int32_t)(int16_t)d0;
    q = d0 / 0xAu;
    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0xAu) << 16) | q;
    }
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    tens = (uint16_t)d0;
    if (tens != 0u) {
        d1w = (uint16_t)(d1w - 4u);
        r->d[1] = set_word(r->d[1], d1w);
        push_word(m, r, 0u);
        push_word(m, r, 0x01A0u);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)tens * 4)));
        push_long(m, r, 0x00097C1Cu);           /* 0x097C16 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;
        d1w = (uint16_t)(d1w + 8u);
        r->d[1] = set_word(r->d[1], d1w);
    }

    d0 = (d0 >> 16) | (d0 << 16);
    r->d[0] = d0;
    push_word(m, r, 0u);
    push_word(m, r, 0x01A0u);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_word(m, r, 0u);
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d0 * 4)));
    push_long(m, r, 0x00097C3Eu);               /* 0x097C38 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;
    r->a[7] += 4u;                              /* 0x097C42 rts */
    return 0;
}

/* ROM 0x098920: poll start buttons for inactive players and store mask in A5+0x30CF. */
static int sub_098920(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b = 0u;
    uint8_t mode = rd8(m, 0x0041F85Eu);

    push_long(m, r, r->d[0]);                   /* 0x098920 movem.l d0, -(a7) */
    if ((mode & 0x01u) != 0u && (rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) { /* 0x098926..0x098938 */
        d0b |= 0x01u;
    }
    if ((mode & 0x02u) != 0u && (rd8(m, a5 - 0x06A7u) & 0x10u) != 0u) { /* 0x09893C..0x09894E */
        d0b |= 0x02u;
    }
    wr8(m, a5 + 0x30CFu, d0b);                  /* 0x098952 move.b d0, $30cf(a5) */
    r->d[0] = rd32(m, r->a[7]);                 /* 0x098956 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x09895A rts */
    return 0;
}

int Pb_0968FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b, join;
    int16_t timer;
    int rc;

    push_long(m, r, 0x00096902u);               /* 0x0968FE bsr.w $978d4 */
    if ((rc = sub_0978D4(m, r)) < 0) return rc;
    push_long(m, r, 0x00096906u);               /* 0x096902 bsr.w $974dc */
    if ((rc = sub_0974DC(m, r)) < 0) return rc;
    push_long(m, r, 0x0009690Au);               /* 0x096906 bsr.w $974c0 */
    if ((rc = sub_0974C0(m, r)) < 0) return rc;
    push_long(m, r, 0x0009690Eu);               /* 0x09690A bsr.w $96b74 */
    if ((rc = sub_096B74(m, r)) < 0) return rc;
    push_long(m, r, 0x00096912u);               /* 0x09690E bsr.w $977cc */
    if ((rc = sub_0977CC(m, r)) < 0) return rc;
    push_long(m, r, 0x00096918u);               /* 0x096912 jsr $8a51c.l */
    if ((rc = Pb_08A51C(m, r)) < 0) return rc;
    push_long(m, r, 0x0009691Cu);               /* 0x096918 bsr.w $97b06 */
    if ((rc = sub_097B06(m, r)) < 0) return rc;

    r->d[0] = 0u;                               /* 0x09691C moveq #$0, d0 */
    push_long(m, r, 0x00096922u);               /* 0x09691E bsr.w $97bae */
    if ((rc = sub_097BAE(m, r)) < 0) return rc;

    d0b = (uint8_t)(rd8(m, a5 + 0x308Bu) ^ 1u); /* 0x096922..0x096926 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    wr8(m, a5 + 0x308Bu, d0b);                  /* 0x09692A move.b d0, $308b(a5) */

    push_long(m, r, 0x00096934u);               /* 0x09692E jsr $98920.l */
    if ((rc = sub_098920(m, r)) < 0) return rc;

    join = rd8(m, a5 + 0x30CFu);                /* 0x096934 move.b $30cf(a5), $30c8(a5) */
    wr8(m, a5 + 0x30C8u, join);
    if (join == 0u) {                           /* 0x09693A bne.b $96942 */
        timer = (int16_t)(rd16(m, a5 + 0x3088u) - 1u); /* 0x09693C subq.w #$1, $3088(a5) */
        wr16(m, a5 + 0x3088u, (uint16_t)timer);
        if (timer >= 0) {                       /* 0x096940 bpl.b $96946 */
            r->a[7] += 4u;
            return 0;
        }
    }
    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096942 addq.w #$1, $3084(a5) */
    r->a[7] += 4u;                              /* 0x096946 rts */
    return 0;
}
