/* ROM 0x0970DC: send 4-byte command 0x0486 to sound DPRAM 0xC00000 via 0x096C5C when channel enable byte A5+0x7622[entry+1 & 0x7F] is non-zero (filling negative arg byte SP+9 from entry+2). */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5), a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);                           /* 0x096C60..0x096C62 moveq #$0, d0 ; move.b (a2)+, d0 */
    a2 += 1u;

    wr8(m, a1 + (int32_t)(int16_t)d1w, (uint8_t)d0w);              /* 0x096C64 move.b d0, (a1, d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #$1, d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #$1, d1 ; andi.w #$3ff, d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C76 dbra d0, $96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (int32_t)(int16_t)d1w, rd8(m, a2));            /* 0x096C6C move.b (a2)+, (a1, d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
    return 0;
}

int Kk_0970DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t idx;
    uint32_t a0, a1, a2;
    uint16_t ch, d1w;
    uint8_t argb;

    r->a[7] = sp - 20u;                                            /* 0x0970DC movem.l d0-d1/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    idx = rd16(m, r->a[7] + 0x18u);                                /* 0x0970E0 move.w $18(a7), d0 */
    a0 = rd32(m, a5 + 0x761Cu);                                    /* 0x0970E4 movea.l $761c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4));      /* 0x0970E8 movea.l (a0, d0.w*4), a0 */
    a0 += 1u;                                                      /* 0x0970EC adda.w #$1, a0 */

    ch = (uint16_t)rd8(m, a0) & 0x007Fu;                           /* 0x0970F0..0x0970F4 moveq #$0, d0 ; move.b (a0), d0 ; andi.w #$7f, d0 */
    a1 = a5 + 0x7622u;                                             /* 0x0970F8 lea.l $7622(a5), a1 */
    if (rd8(m, a1 + (uint32_t)(int16_t)ch) != 0u) {                /* 0x0970FC..0x097100 tst.b (a1, d0.w) ; beq.b $97132 */
        a1 = 0x00C00000u;                                          /* 0x097102 lea.l $c00000.l, a1 */
        d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);              /* 0x097108..0x09710C move.w $480(a1), d1 ; lsr.w #$1, d1 */
        if ((int8_t)rd8(m, r->a[7] + 0x1Du) < 0) {                 /* 0x09710E..0x097112 tst.b $1d(a7) ; bpl.b $9711a */
            wr8(m, r->a[7] + 0x1Du, rd8(m, a0 + 1u));              /* 0x097114 move.b $1(a0), $1d(a7) */
        }
        a2 = a5 + 0x76A2u;                                         /* 0x09711A lea.l $76a2(a5), a2 */
        wr16(m, a2 + 0u, 0x0486u);                                 /* 0x09711E move.w #$486, (a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                               /* 0x097122 move.b (a0), (a2)+ */
        argb = rd8(m, r->a[7] + 0x1Bu);                            /* 0x097124 move.b $1b(a7), (a2)+ */
        wr8(m, a2 + 3u, argb);

        r->d[0] = (uint32_t)ch;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x0009712Cu);                              /* 0x097128 bsr.w $96c5c */
        sKk_096C5C(m, r);

        d1w = (uint16_t)((uint16_t)r->d[1] << 1);                  /* 0x09712C add.w d1, d1 */
        wr16(m, a1 + 0x0480u, d1w);                                /* 0x09712E move.w d1, $480(a1) */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x097132 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                             /* 0x097136 rts */
    return 0;
}
