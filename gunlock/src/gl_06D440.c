/* ROM 0x06D440: initialize stage mid-boss "core" object fields from A4+0x40..0x43 and dispatch via 0x06D530 table. */
#include "gl_auto.h"

int Gl_06D440(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint8_t b;
    uint16_t w;

    wr16(m, a4 + 0x36u, 0x00DFu);                      /* 0x06D440 move.w #$df, $36(a4) */
    wr16(m, a4 + 0x82u, 0x00DFu);                      /* 0x06D446 move.w #$df, $82(a4) */
    wr16(m, a4 + 0x8Eu, 0u);                           /* 0x06D44C clr.w $8e(a4) */

    d0 = rd32(m, a4 + 0x0Cu);                          /* 0x06D450 move.l $c(a4), d0 */
    wr32(m, a4 + 0x14u, d0);                           /* 0x06D454 move.l d0, $14(a4) */
    d0 -= rd32(m, a5 - 0x2964u);                       /* 0x06D458 sub.l -$2964(a5), d0 */
    wr32(m, a4 + 0x0Cu, d0);                           /* 0x06D45C move.l d0, $c(a4) */

    wr16(m, a4 + 0x38u, 0u);                           /* 0x06D460 clr.w $38(a4) */
    wr16(m, a4 + 0x88u, 0u);                           /* 0x06D464 clr.w $88(a4) */
    wr16(m, a4 + 0x8Au, 0u);                           /* 0x06D468 clr.w $8a(a4) */
    wr16(m, a4 + 0x8Cu, 0u);                           /* 0x06D46C clr.w $8c(a4) */

    b = rd8(m, a4 + 0x42u);                            /* 0x06D470 move.b $42(a4), d0 */
    d0 = (d0 & 0xFFFFFF00u) | b;
    d1 = (r->d[1] & 0xFFFFFF00u) | b;                  /* 0x06D474 move.b d0, d1 */
    d0 = set_word(d0, (uint16_t)d0 & 0x00F0u);         /* 0x06D476 andi.w #$f0, d0 */
    wr8(m, a4 + 0x38u, (uint8_t)d0);                   /* 0x06D47A move.b d0, $38(a4) */
    b = (uint8_t)((b & 0x0Fu) << 4);                   /* 0x06D47E..0x06D482 */
    d1 = (d1 & 0xFFFFFF00u) | b;
    wr8(m, a4 + 0x88u, b);                             /* 0x06D484 move.b d1, $88(a4) */
    wr8(m, a4 + 0x8Au, b);                             /* 0x06D488 move.b d1, $8a(a4) */
    wr8(m, a4 + 0x8Cu, b);                             /* 0x06D48C move.b d1, $8c(a4) */

    d0 = (uint32_t)rd8(m, a4 + 0x40u);                 /* 0x06D490..0x06D492 moveq #$0, d0 ; move.b $40(a4), d0 */
    wr16(m, a4 + 0x84u, (uint16_t)d0);                 /* 0x06D496 move.w d0, $84(a4) */
    wr16(m, a4 + 0x6Au, 0u);                           /* 0x06D49A clr.w $6a(a4) */
    wr8(m, a4 + 0x7Au, 0u);                            /* 0x06D49E sf.b $7a(a4) */
    wr8(m, a4 + 0x78u, 0xFFu);                         /* 0x06D4A2 st.b $78(a4) */

    d0 = rd32(m, a4 + 0x08u);                          /* 0x06D4A6 movem.l $8(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x0Cu);
    d2 = rd32(m, a4 + 0x10u);
    d2 -= rd32(m, a5 - 0x2960u);                       /* 0x06D4AC sub.l -$2960(a5), d2 */
    wr32(m, a4 + 0x94u, d0);                           /* 0x06D4B0 movem.l d0-d2, $94(a4) */
    wr32(m, a4 + 0x98u, d1);
    wr32(m, a4 + 0x9Cu, d2);

    d0 = (uint32_t)rd8(m, a4 + 0x43u);                 /* 0x06D4B6..0x06D4B8 moveq #$0, d0 ; move.b $43(a4), d0 */
    wr32(m, a4 + 0x14Cu, rd32(m, 0x0006D550u + d0 * 4u)); /* 0x06D4BC move.l $92(pc, d0.w*4), $14c(a4) */
    wr16(m, a4 + 0x144u, 0u);                          /* 0x06D4C4 clr.w $144(a4) */
    wr16(m, a4 + 0x148u, 0u);                          /* 0x06D4C8 clr.w $148(a4) */

    b = rd8(m, a4 + 0x41u);                            /* 0x06D4CC move.b $41(a4), d0 */
    d1 = (d1 & 0xFFFFFF00u) | b;                       /* 0x06D4D0 move.b d0, d1 */
    d0 = set_word(d0, (uint16_t)b & 0x0007u);          /* 0x06D4D2 andi.w #$7, d0 */
    wr16(m, a4 + 0x68u, (uint16_t)d0);                 /* 0x06D4D6 move.w d0, $68(a4) */
    wr32(m, a4 + 0x74u, rd32(m, 0x0006D500u + (uint32_t)(uint16_t)d0 * 4u)); /* 0x06D4DA */
    w = (uint16_t)(rd16(m, 0x0006D520u + (uint32_t)(uint16_t)d0 * 2u) + 0x0024u); /* 0x06D4E2..0x06D4E8 */
    d0 = set_word(d0, w);
    wr16(m, a4 + 0x46u, w);                            /* 0x06D4EC move.w d0, $46(a4) */

    w = (uint16_t)((b >> 4) & 0x000Fu);                /* 0x06D4F0..0x06D4F2 lsr.b #$4, d1 ; andi.w #$f, d1 */
    d1 = set_word(d1, w);
    wr16(m, a4 + 0x80u, w);                            /* 0x06D4F6 move.w d1, $80(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    switch (w) {                                       /* 0x06D4FA jmp ([$6d530, pc, d1.w*4]) */
    case 0u:
    case 1u:
    case 6u:
    case 7u:
        return Gl_06D590(m, r);
    case 2u:
        return Gl_06D5D6(m, r);
    case 3u:
        return Gl_06D618(m, r);
    case 4u:
        return Gl_06D6C0(m, r);
    case 5u: {
        int res = Gl_06D5D6(m, r);
        if (res < 0)
            return -1;
        /* 0x06D5CC sets $90(a4)=0x6DE92 then shares 0x06D5DE.. with 0x06D5D6 */
        wr32(m, a4 + 0x90u, 0x0006DE92u);
        return res;
    }
    default:
        return -1;
    }
}
