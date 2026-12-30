/* ROM 0x0664FC: populate 6 header bytes at 0x4001F0 from ROM 0x175318/0x175CEC and compute 32-byte checksum via 0x066248. */
#include "pb_auto.h"

/* ROM 0x066248: sum (arg1/2 - 1) words at arg0, store negated sum at end word, and return total in D0.w. */
static int sub_066248(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a1 = rd32(m, save_sp + 0x0Cu);        /* 0x06624C movea.l $c(a7), a1 */
    uint32_t len = rd32(m, save_sp + 0x10u);        /* 0x06625C move.l $10(a7), d0 */
    uint32_t d0, d1, d2, d3, a0;
    int32_t cnt;

    r->a[7] = save_sp;
    wr32(m, save_sp + 4u, r->d[3]);                 /* 0x066248 move.l d3, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);                 /* 0x06624A move.l d2, -(a7) */

    d3 = 0u;                                        /* 0x066250 moveq #$0, d3 */
    d2 = 0u;                                        /* 0x066252 moveq #$0, d2 */
    d0 = len;
    if ((int32_t)d0 < 0) {                          /* 0x066260 bpl.b $66264 */
        d0 += 1u;                                   /* 0x066262 (no capture reaches it yet, not counted) */
    }
    cnt = ((int32_t)d0 >> 1) - 1;                   /* 0x066264..0x066266 asr.l #1, d0 ; subq.l #1, d0 */
    d0 = (uint32_t)cnt;

    while ((int32_t)d2 < (int32_t)d0) {             /* 0x066268..0x06626A cmp.l d0, d2 ; blt.b $66256 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a1 + d2 * 2u))); /* 0x066256 add.w (a1, d2.l*2), d3 */
        d2 += 1u;                                   /* 0x06625A addq.l #$1, d2 */
    }

    a0 = (uint32_t)(int32_t)(int16_t)d3;            /* 0x06626C movea.w d3, a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + d2 * 2u); /* 0x06626E adda.w (a1, d2.l*2), a0 */
    d1 = a0;                                        /* 0x066272 move.l a0, d1 */
    d0 = (uint16_t)d1;                              /* 0x066274..0x066276 moveq #0, d0 ; move.w d1, d0 */
    d1 = (uint32_t)(-(int32_t)(int16_t)d3);         /* 0x066278..0x06627C move.w d3, d1 ; ext.l d1 ; neg.l d1 */
    wr16(m, a1 + d2 * 2u, (uint16_t)d1);            /* 0x06627E move.w d1, (a1, d2.l*2) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x066282 move.l (a7)+, d2 */
    r->d[3] = rd32(m, save_sp + 4u);                /* 0x066284 move.l (a7)+, d3 */
    r->a[7] = sp + 4u;                              /* 0x066286 rts */
    return 0;
}

int Pb_0664FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x004001F0u;                      /* 0x0664FC movea.l #$4001f0, a0 */
    uint32_t a1 = 0x00175318u;                      /* 0x066502 movea.l #$175318, a1 */
    uint16_t d0w;

    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a0 + 0u, rd8(m, a1 + 0u));               /* 0x066508 move.b (a1), (a0) */
    wr8(m, a0 + 1u, rd8(m, a1 + 1u));               /* 0x06650A move.b $1(a1), $1(a0) */
    wr8(m, a0 + 2u, rd8(m, a1 + 2u));               /* 0x066510 move.b $2(a1), $2(a0) */
    wr8(m, a0 + 3u, rd8(m, a1 + 3u));               /* 0x066516 move.b $3(a1), $3(a0) */
    wr8(m, a0 + 4u, rd8(m, a1 + 4u));               /* 0x06651C move.b $4(a1), $4(a0) */
    d0w = rd16(m, 0x00175CECu);                     /* 0x066522 move.w $175cec.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a0 + 5u, (uint8_t)d0w);                  /* 0x066528 move.b d0, $5(a0) */

    push_long(m, r, 0x00000020u);                   /* 0x06652C pea.l $20.w */
    push_long(m, r, a0);                            /* 0x066530 move.l a0, -(a7) */
    push_long(m, r, 0x00066536u);                   /* 0x066532 jsr $66248(pc) */
    sub_066248(m, r);
    r->a[7] += 8u;                                  /* 0x066536 addq.l #$8, a7 */
    r->a[7] += 4u;                                  /* 0x066538 rts */
    return 0;
}
