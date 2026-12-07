/* ROM 0x009560: update hit-flash timer A6-0x32, queue sprite via 0x02EB26, and write 2 palette entries via Gl_002C50 */
#include "gl_auto.h"

/* ROM 0x02EB26: append sprite entry to display list at A5-0x2918 / A5-0x2914 (max 0x7F entries) */
static int sGl_02EB26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d6;
    int16_t d2 = (int16_t)r->d[2];
    uint32_t a1;

    push_long(m, r, r->d[6]);                           /* 0x02EB26 move.l d6, -(a7) */
    d6 = rd16(m, a5 - 0x291Au);                         /* 0x02EB28 move.w -$291a(a5), d6 */
    if ((int16_t)d6 >= 0x7F || d2 <= 0) {               /* 0x02EB2C..0x02EB36 (no capture reaches it yet, not counted) */
        r->d[6] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d6 = (uint16_t)(d6 + 1u);                           /* 0x02EB38 addq.w #$1, d6 */
    wr16(m, a5 - 0x291Au, d6);                          /* 0x02EB3A move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                         /* 0x02EB3E movea.l -$2918(a5), a1 */
    wr16(m, a1, d6); a1 += 2u;                          /* 0x02EB42 move.w d6, (a1)+ */
    wr16(m, a1, (uint16_t)d2); a1 += 2u;                /* 0x02EB44 move.w d2, (a1)+ */
    wr32(m, a5 - 0x2918u, a1);                          /* 0x02EB46 move.l a1, -$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                         /* 0x02EB4A movea.l -$2914(a5), a1 */
    wr16(m, a1, 0u); a1 += 2u;                          /* 0x02EB4E clr.w (a1)+ */
    wr16(m, a1, (uint16_t)r->d[4]); a1 += 2u;           /* 0x02EB50 move.w d4, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[3]); a1 += 2u;           /* 0x02EB52 move.w d3, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[0]); a1 += 2u;           /* 0x02EB54 move.w d0, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[1]); a1 += 2u;           /* 0x02EB56 move.w d1, (a1)+ */
    wr16(m, a1, (uint16_t)r->d[5]); a1 += 2u;           /* 0x02EB58 move.w d5, (a1)+ */
    wr32(m, a1, r->a[0]); a1 += 4u;                     /* 0x02EB5A move.l a0, (a1)+ */
    wr32(m, a1, 0x000326E4u); a1 += 4u;                 /* 0x02EB5C move.l #$326e4, (a1)+ */
    wr32(m, a5 - 0x2914u, a1);                          /* 0x02EB62 move.l a1, -$2914(a5) */

    r->a[1] = a1;
    r->d[6] = rd32(m, r->a[7]);                         /* 0x02EB66 move.l (a7)+, d6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x02EB68 rts */
    return 0;
}

int Gl_009560(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t t = rd16(m, a6 - 0x32u);
    uint16_t d2;
    uint32_t a0;

    if (t != 0u) {                                      /* 0x009560..0x009564 (no capture reaches it yet, not counted) */
        t = (uint16_t)(t - 1u);
        wr16(m, a6 - 0x32u, t);
    }
    if ((rd8(m, a5 - 0x7F64u) & 0x20u) == 0u) {         /* 0x00956A..0x009570 (no capture reaches it yet, not counted) */
        t = 0x003Bu;
        wr16(m, a6 - 0x32u, t);
    }

    r->d[0] = set_word(r->d[0], rd16(m, a6 - 0x36u));   /* 0x009578 move.w -$36(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6 - 0x34u));   /* 0x00957C move.w -$34(a6), d1 */
    r->d[2] = set_word(r->d[2], 0x0050u);               /* 0x009580 move.w #$50, d2 */
    r->d[4] = set_word(r->d[4], rd16(m, a6 - 0x38u));   /* 0x009584 move.w -$38(a6), d4 */
    a0 = 0x000C0554u;                                   /* 0x009588 lea.l $c0554.l, a0 */
    if (t != 0u) {                                      /* 0x00958E..0x009592 (no capture reaches it yet, not counted) */
        a0 = 0x000C055Au;
    }
    r->a[0] = a0;
    r->d[3] = set_word(r->d[3], 0x00A2u);               /* 0x00959A move.w #$a2, d3 */
    push_long(m, r, 0x000095A4u);                       /* 0x00959E jsr $2eb26.l */
    sGl_02EB26(m, r);

    r->d[1] = 0u;                                       /* 0x0095A4 moveq #$0, d1 */
    r->d[0] = set_word(r->d[0], 0x68B4u);               /* 0x0095A6 move.w #$68b4, d0 */
    d2 = rd16(m, a5 - 0x7F62u);                         /* 0x0095AA move.w -$7f62(a5), d2 */
    r->d[2] = set_word(r->d[2], d2);
    r->a[0] = 0x000095D2u + (uint32_t)((int32_t)(int16_t)d2 * 2); /* 0x0095AE lea.l $95d2(pc, d2.w*2), a0 */
                                                        /* 0x0095B2 nop */
    push_long(m, r, 0x000095B8u);                       /* 0x0095B4 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0) return -1;

    r->d[1] = 1u;                                       /* 0x0095B8 moveq #$1, d1 */
    r->d[0] = set_word(r->d[0], 0x68B8u);               /* 0x0095BA move.w #$68b8, d0 */
    a0 = 0x000095D6u;                                   /* 0x0095BE lea.l $95d6(pc), a0 */
    d2 = (uint16_t)(rd16(m, a6 - 0x32u) & 2u);          /* 0x0095C2..0x0095C6 move.w -$32(a6), d2 ; andi.w #2, d2 */
    r->d[2] = set_word(r->d[2], d2);
    if (d2 != 0u) {                                     /* 0x0095CA (no capture reaches it yet, not counted) */
        a0 += 4u;
    }
    r->a[0] = a0;
    return Gl_002C50(m, r);                             /* 0x0095CE jmp $2c50.w */
}
