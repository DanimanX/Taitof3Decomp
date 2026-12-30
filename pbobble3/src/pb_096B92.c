/* ROM 0x096B92: draw 27 board frame/border sprite pieces using table 0x096BC4 and coord table 0x09743E. */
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

int Pb_096B92(const f3mem_t *m, f3regs_t *r)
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
