/* ROM 0x0979A2: transform world coordinates, cull against viewport bounds, and draw a sprite via Pb_002A70. */
#include "pb_auto.h"

int Pb_0979A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6_frame;
    uint32_t a0;
    uint16_t d0, d1, d2, d3;

    push_long(m, r, r->a[6]);                       /* 0x0979A2 link.w a6, #$0 */
    a6_frame = r->a[7];
    r->a[6] = a6_frame;

    r->a[7] -= 28u;                                 /* 0x0979A6 movem.l d0-d5/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);

    a0 = rd32(m, a6_frame + 0x08u);                 /* 0x0979AA movea.l $8(a6), a0 */
    d0 = (uint16_t)(rd16(m, a6_frame + 0x0Cu) + 0x00A0u); /* 0x0979AE-0x0979B2 move.w $c(a6), d0 ; addi.w #$a0, d0 */
    d1 = (uint16_t)(0x0098u - rd16(m, a6_frame + 0x0Eu)); /* 0x0979B6-0x0979BA move.w #$98, d1 ; sub.w $e(a6), d1 */

    d2 = (uint16_t)rd8(m, a0 + 1u);                 /* 0x0979BE-0x0979C2 moveq #0, d2 ; move.b $1(a0), d2 */
    d3 = (uint16_t)rd8(m, a0);                      /* 0x0979C0-0x0979C6 moveq #0, d3 ; move.b (a0), d3 */
    d2 = (uint16_t)((d2 + 1u) << 3);                /* 0x0979C8, 0x0979CC addq.w #1, d2 ; lsl.w #3, d2 */
    d3 = (uint16_t)((d3 + 1u) << 4);                /* 0x0979CA, 0x0979CE addq.w #1, d3 ; lsl.w #4, d3 */

    d0 = (uint16_t)(d0 - d2);                       /* 0x0979D0 sub.w d2, d0 */
    d1 = (uint16_t)(d1 - d3);                       /* 0x0979D2 sub.w d3, d1 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x3064u));    /* 0x0979D4 sub.w $3064(a5), d0 */
    d1 = (uint16_t)(d1 + rd16(m, a5 + 0x3068u));    /* 0x0979D8 add.w $3068(a5), d1 */

    if ((int16_t)d0 <= 0x0140 && (int16_t)d1 <= 0x00E8) { /* 0x0979DC-0x0979E6 */
        d2 = (uint16_t)(-(int16_t)(d2 << 1));       /* 0x0979E8-0x0979EA lsl.w #1, d2 ; neg.w d2 */
        d3 = (uint16_t)(-(int16_t)d3);              /* 0x0979EC neg.w d3 */
        if ((int16_t)d0 > (int16_t)d2 && (int16_t)d1 > (int16_t)d3) { /* 0x0979EE-0x0979F4 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], d0);
            r->d[1] = set_word(r->d[1], d1);
            r->d[2] = (uint32_t)d2;
            r->d[3] = (uint32_t)d3;

            push_word(m, r, rd16(m, a6_frame + 0x12u)); /* 0x0979F6 move.w $12(a6), -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x14u)); /* 0x0979FA move.w $14(a6), -(a7) */
            push_word(m, r, d1);                    /* 0x0979FE move.w d1, -(a7) */
            push_word(m, r, d0);                    /* 0x097A00 move.w d0, -(a7) */
            push_word(m, r, rd16(m, a6_frame + 0x10u)); /* 0x097A02 move.w $10(a6), -(a7) */
            push_long(m, r, a0);                    /* 0x097A06 move.l a0, -(a7) */
            push_long(m, r, 0x00097A0Eu);           /* 0x097A08 jsr $2a70.l */
            if (Pb_002A70(m, r) != 0)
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

    r->a[7] = a6_frame;                             /* 0x097A16 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x097A18 rts */
    return 0;
}
