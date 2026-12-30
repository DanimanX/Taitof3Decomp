/* ROM 0x096C62: draw player body/shadow sprites 0x16272 and 0x15EF2 at slot A5+0x3070. */
#include "pb_auto.h"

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

int Pb_096C62(const f3mem_t *m, f3regs_t *r)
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
