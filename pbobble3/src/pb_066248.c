/* ROM 0x066248: sum (count/2 - 1) words of array at SP+4 (count at SP+8), store -sum at the last slot, and return (total & 0xFFFF) in D0. */
#include "pb_auto.h"

int Pb_066248(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1, a0;
    uint32_t d0, d1, d2, d3;

    push_long(m, r, r->d[3]);                       /* 0x066248 move.l d3, -(a7) */
    push_long(m, r, r->d[2]);                       /* 0x06624A move.l d2, -(a7) */

    a1 = rd32(m, r->a[7] + 0x0Cu);                  /* 0x06624C movea.l $c(a7), a1 */
    d3 = 0u;                                        /* 0x066250 moveq #$0, d3 */
    d2 = 0u;                                        /* 0x066252 moveq #$0, d2 */

    for (;;) {
        d0 = rd32(m, r->a[7] + 0x10u);              /* 0x06625C move.l $10(a7), d0 */
        if ((int32_t)d0 < 0) {                      /* 0x066260 bpl.b $66264 */
            d0 += 1u;                               /* 0x066262 addq.l #$1, d0 */
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);          /* 0x066264 asr.l #$1, d0 */
        d0 -= 1u;                                   /* 0x066266 subq.l #$1, d0 */
        if ((int32_t)d2 >= (int32_t)d0) {           /* 0x066268..0x06626A cmp.l d0, d2 ; blt.b $66256 */
            break;
        }
        d3 = set_word(d3, (uint16_t)(d3 + rd16(m, a1 + (uint32_t)((int32_t)d2 * 2)))); /* 0x066256 add.w (a1, d2.l * 2), d3 */
        d2 += 1u;                                   /* 0x06625A addq.l #$1, d2 */
    }

    a0 = (uint32_t)(int32_t)(int16_t)d3;            /* 0x06626C movea.w d3, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + (uint32_t)((int32_t)d2 * 2)); /* 0x06626E adda.w (a1, d2.l * 2), a0 */
    d1 = a0;                                        /* 0x066272 move.l a0, d1 */
    d0 = d1 & 0xFFFFu;                              /* 0x066274..0x066276 moveq #$0, d0 ; move.w d1, d0 */
    d1 = set_word(d1, (uint16_t)d3);                /* 0x066278 move.w d3, d1 */
    d1 = (uint32_t)(int32_t)(int16_t)d1;            /* 0x06627A ext.l d1 */
    d1 = (uint32_t)(-(int32_t)d1);                  /* 0x06627C neg.l d1 */
    wr16(m, a1 + (uint32_t)((int32_t)d2 * 2), (uint16_t)d1); /* 0x06627E move.w d1, (a1, d2.l * 2) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x066282 move.l (a7)+, d2 */
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);                     /* 0x066284 move.l (a7)+, d3 */
    r->a[7] = sp + 4u;                              /* 0x066286 rts */
    return 0;
}
