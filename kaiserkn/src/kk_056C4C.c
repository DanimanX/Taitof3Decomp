/* ROM 0x056C4C: if A5+0x6364 is non-zero, update sound command parameters via 0x097068. */
#include "kk_auto.h"

/* ROM 0x096C5C: copy length-prefixed command packet from A5+0x76A2 into DPRAM ring buffer (A1 + D1.w & 0x3FF). */
static int helper_096C5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[5] + 0x76A2u;                               /* 0x096C5C lea.l $76a2(a5),a2 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a2);                           /* 0x096C60..0x096C62 moveq #0,d0 ; move.b (a2)+,d0 */
    a2 += 1u;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, (uint8_t)d0w);    /* 0x096C64 move.b d0,(a1,d1.w) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x096C68 subq.w #1,d0 */
    for (;;) {                                                     /* 0x096C6A bra.b $96c70 */
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096C70..0x096C72 addq.w #1,d1 ; andi.w #$3ff,d1 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C76 dbra d0,$96c6c */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a2));  /* 0x096C6C move.b (a2)+,(a1,d1.w) */
        a2 += 1u;
    }

    r->a[2] = a2;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096C7A rts */
    return 0;
}

/* ROM 0x097068: queue 0x0789 DPRAM sound modulation packet if channel slot at A5+0x7622 is active. */
static int helper_097068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, sp + 4u);                               /* 0x09706C move.w $18(a7),d0 (after 20-byte movem) */
    uint32_t tbl = rd32(m, a5 + 0x761Cu);                          /* 0x097070 movea.l $761c(a5),a0 */
    uint32_t a0 = rd32(m, tbl + (uint32_t)((int32_t)(int16_t)d0w * 4)) + 1u; /* 0x097074..0x097078 */
    uint16_t slot = (uint16_t)(rd8(m, a0) & 0x7Fu);                /* 0x09707C..0x097080 */

    r->a[7] = sp - 20u;                                            /* 0x097068 movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    if (rd8(m, a5 + 0x7622u + slot) != 0u) {                       /* 0x097084..0x09708C tst.b (a1,d0.w) ; beq.b $970d6 */
        uint32_t a1 = 0x00C00000u;                                 /* 0x09708E lea.l $c00000.l,a1 */
        uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);     /* 0x097094..0x097098 */
        uint32_t a2 = a5 + 0x76A2u;                                /* 0x0970B2 lea.l $76a2(a5),a2 */

        if ((rd8(m, r->a[7] + 0x1Du) & 0x80u) != 0u) {             /* 0x09709A..0x09709E tst.b $1d(a7) ; bpl.b $970a6 */
            /* 0x0970A0 (not run in this copy, not counted here: validated in another file) */
            wr8(m, r->a[7] + 0x1Du, rd8(m, a0 + 1u));
        }
        if ((rd8(m, r->a[7] + 0x1Fu) & 0x80u) != 0u) {             /* 0x0970A6..0x0970AA tst.b $1f(a7) ; bpl.b $970b2 */
            /* 0x0970AC (not run in this copy, not counted here: validated in another file) */
            wr8(m, r->a[7] + 0x1Fu, rd8(m, a0 + 1u));
        }

        wr16(m, a2 + 0u, 0x0789u);                                 /* 0x0970B6 move.w #$789,(a2)+ */
        wr8(m, a2 + 2u, rd8(m, a0));                               /* 0x0970BA move.b (a0),(a2)+ */
        wr8(m, a2 + 3u, rd8(m, r->a[7] + 0x1Du));                  /* 0x0970BC move.b $1d(a7),(a2)+ */
        wr8(m, a2 + 4u, rd8(m, r->a[7] + 0x1Fu));                  /* 0x0970C0 move.b $1f(a7),(a2)+ */
        wr8(m, a2 + 5u, rd8(m, r->a[7] + 0x1Bu));                  /* 0x0970C4 move.b $1b(a7),(a2)+ */
        wr8(m, a2 + 6u, 0u);                                       /* 0x0970C8 move.b #0,(a2)+ */

        r->d[0] = (uint32_t)slot;
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2 + 7u;
        push_long(m, r, 0x000970D0u);                              /* 0x0970CC bsr.w $96c5c */
        helper_096C5C(m, r);

        d1w = (uint16_t)((uint16_t)r->d[1] << 1);                  /* 0x0970D0 add.w d1,d1 */
        wr16(m, a1 + 0x0480u, d1w);                                /* 0x0970D2 move.w d1,$480(a1) */
    }

    r->d[0] = rd32(m, sp - 20u + 0u);                              /* 0x0970D6 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, sp - 20u + 4u);
    r->a[0] = rd32(m, sp - 20u + 8u);
    r->a[1] = rd32(m, sp - 20u + 12u);
    r->a[2] = rd32(m, sp - 20u + 16u);
    r->a[7] = sp + 4u;                                             /* 0x0970DA rts */
    return 0;
}

int Kk_056C4C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cmd = rd16(m, r->a[5] + 0x6364u);                     /* 0x056C4C tst.w $6364(a5) */

    if (cmd != 0u) {                                               /* 0x056C50 beq.b $56c6a */
        push_word(m, r, 0x0000u);                                  /* 0x056C52 move.w #0,-(a7) */
        push_word(m, r, 0x0068u);                                  /* 0x056C56 move.w #$68,-(a7) */
        push_word(m, r, 0x0030u);                                  /* 0x056C5A move.w #$30,-(a7) */
        push_word(m, r, cmd);                                      /* 0x056C5E move.w $6364(a5),-(a7) */
        push_long(m, r, 0x00056C68u);                              /* 0x056C62 jsr $97068.l */
        helper_097068(m, r);
        r->a[7] += 8u;                                             /* 0x056C68 addq.l #8,a7 */
    }

    r->a[7] += 4u;                                                 /* 0x056C6A rts */
    return 0;
}
