/* ROM 0x097A1A: transform world coordinates, cull against viewport bounds, and queue a sorted sprite via Pb_08A5E2. */
#include "pb_auto.h"

int Pb_097A1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6_frame;
    uint32_t a0;
    uint16_t d0, d1, d2, d3;

    push_long(m, r, r->a[6]);                       /* 0x097A1A link.w a6, #$0 */
    a6_frame = r->a[7];
    r->a[6] = a6_frame;

    r->a[7] -= 28u;                                 /* 0x097A1E movem.l d0-d5/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, a6_frame + 0x08u);                 /* 0x097A22 movea.l $8(a6), a0 */
    d0 = (uint16_t)(rd16(m, a6_frame + 0x0Cu) + 0x00A0u); /* 0x097A26-0x097A2A move.w $c(a6), d0 ; addi.w #$a0, d0 */
    d1 = (uint16_t)(0x0098u - rd16(m, a6_frame + 0x0Eu)); /* 0x097A2E-0x097A32 move.w #$98, d1 ; sub.w $e(a6), d1 */

    d2 = (uint16_t)rd8(m, a0 + 1u);                 /* 0x097A36-0x097A3A moveq #0, d2 ; move.b $1(a0), d2 */
    d3 = (uint16_t)rd8(m, a0);                      /* 0x097A38-0x097A3E moveq #0, d3 ; move.b (a0), d3 */
    d2 = (uint16_t)((d2 + 1u) << 3);                /* 0x097A40, 0x097A44 addq.w #1, d2 ; lsl.w #3, d2 */
    d3 = (uint16_t)((d3 + 1u) << 4);                /* 0x097A42, 0x097A46 addq.w #1, d3 ; lsl.w #4, d3 */

    d0 = (uint16_t)(d0 - d2);                       /* 0x097A48 sub.w d2, d0 */
    d1 = (uint16_t)(d1 - d3);                       /* 0x097A4A sub.w d3, d1 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x3064u));    /* 0x097A4C sub.w $3064(a5), d0 */
    d1 = (uint16_t)(d1 + rd16(m, a5 + 0x3068u));    /* 0x097A50 add.w $3068(a5), d1 */

    if ((int16_t)d0 <= 0x0140 && (int16_t)d1 <= 0x00E8) { /* 0x097A54-0x097A5E */
        d2 = (uint16_t)(-(int16_t)(d2 << 1));       /* 0x097A60-0x097A62 lsl.w #1, d2 ; neg.w d2 */
        d3 = (uint16_t)(-(int16_t)d3);              /* 0x097A64 neg.w d3 */
        if ((int16_t)d0 > (int16_t)d2 && (int16_t)d1 > (int16_t)d3) { /* 0x097A66-0x097A6C */
            uint16_t prio = (uint16_t)(-(int16_t)rd16(m, a6_frame + 0x16u)); /* 0x097A6E-0x097A72 move.w $16(a6), d2 ; neg.w d2 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], d0);
            r->d[1] = set_word(r->d[1], d1);
            r->d[2] = (uint32_t)prio;
            r->d[3] = (uint32_t)d3;

            push_word(m, r, prio);                  /* 0x097A74 move.w d2, -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x14u)); /* 0x097A76 move.w $14(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x12u)); /* 0x097A7A move.w $12(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x10u)); /* 0x097A7E move.w $10(a6), -(a7) */
            push_word(m, r, d1);                    /* 0x097A82 move.w d1, -(a7) */
            push_word(m, r, d0);                    /* 0x097A84 move.w d0, -(a7) */
            push_long(m, r, a0);                    /* 0x097A86 move.l a0, -(a7) */
            push_long(m, r, 0x00097A8Eu);           /* 0x097A88 jsr $8a5e2.l */
            if (Pb_08A5E2(m, r) != 0)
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

    r->a[7] = a6_frame;                             /* 0x097A96 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x097A98 rts */
    return 0;
}
