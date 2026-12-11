/* ROM 0x05911E: aim at nearest player and spawn a type-5 homing/beam shot linked to A4. */
#include "gl_auto.h"

/* ROM 0x03A8EA: pick nearest active player object into A1 (world-space coords). */
static int sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x0008u);                            /* 0x03A8EA movem.l $8(a4), d0-d1 */
    uint32_t d1 = rd32(m, a4 + 0x000Cu);
    r->d[0] = d0;
    r->d[1] = d1;

    uint8_t d4 = rd8(m, a5 - 0x34EEu);                              /* 0x03A8F0 move.b -$34ee(a5), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u || (d4 & 0x02u) == 0u) {                           /* 0x03A8F4..03A8FA */
        /* 0x03A92A (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((d4 & 0x01u) == 0u) {                                       /* 0x03A8FC..03A900 */
        /* 0x03A930 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, d1);                                            /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, d0);
    r->d[2] = rd32(m, a5 - 0x34E4u);                                /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                                   /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    uint16_t dist0 = (uint16_t)r->d[1];                             /* 0x03A912 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], dist0);

    r->d[0] = rd32(m, r->a[7]);                                     /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);                                /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                                   /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] <= dist0) {                               /* 0x03A924 cmp.w d4, d1 ; bls.b $3a930 */
        r->a[1] = a5 - 0x33ECu;                                     /* 0x03A930 lea.l -$33ec(a5), a1 */
        r->a[7] += 4u;                                              /* 0x03A934 rts */
        return 0;
    }
    r->d[1] = set_word(r->d[1], dist0);                             /* 0x03A928 move.w d4, d1 */
    r->a[1] = a5 - 0x34ECu;                                         /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                                  /* 0x03A92E rts */
    return 0;
}

/* ROM 0x03A51A: allocate a secondary slot in 0x418A08/0x419A08 and init type D3.w. */
static int sub_03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;

    push_long(m, r, r->d[7]);                                      /* 0x03A51A move.l d7, -(a7) */
    uint8_t tog = (uint8_t)(~rd8(m, a5 + 0x620Au));                 /* 0x03A51C not.b $620a(a5) */
    wr8(m, a5 + 0x620Au, tog);
    if ((int8_t)tog >= 0) {                                         /* 0x03A520 bmi.b $3a540 */
        a1 = 0x00418A08u;                                           /* 0x03A522 lea.l $418a08.l, a1 */
        d7 = 0x001Fu;                                               /* 0x03A528 move.w #$1f, d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) break;                           /* 0x03A52C tst.w (a1) ; beq.b $3a55e */
            a1 += 0x0080u;                                          /* 0x03A530 lea.l $80(a1), a1 */
            if (d7 == 0u) {                                         /* 0x03A534 dbra d7, $3a52c */
                /* 0x03A538 (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
            d7--;
        }
    } else {
        a1 = 0x00419A08u;                                           /* 0x03A540 lea.l $419a08.l, a1 */
        d7 = 0x001Fu;                                               /* 0x03A546 move.w #$1f, d7 */
        for (;;) {
            a1 -= 0x0080u;                                          /* 0x03A54A lea.l -$80(a1), a1 */
            if (rd16(m, a1) == 0u) break;                           /* 0x03A54E tst.w (a1) ; beq.b $3a55e */
            if (d7 == 0u) {                                         /* 0x03A552 dbra d7, $3a54a */
                /* 0x03A556 (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
            d7--;
        }
    }

    uint16_t d3 = (uint16_t)r->d[3];                                /* 0x03A55E */
    wr16(m, a1, d3);                                                /* 0x03A55E move.w d3, (a1) */
    wr32(m, a1 + 0x0004u, rd32(m, 0x00039434u + (uint32_t)(int16_t)d3 * 4u)); /* 0x03A560 */
    wr32(m, a1 + 0x0008u, r->d[0]);                                 /* 0x03A568 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 0x000Cu, r->d[1]);
    wr32(m, a1 + 0x0010u, r->d[2]);
    wr32(m, a1 + 0x0040u, r->d[4]);                                 /* 0x03A56E move.l d4, $40(a1) */
    wr32(m, a1 + 0x003Cu, 0u);                                      /* 0x03A572 clr.l $3c(a1) */
    wr16(m, a1 + 0x0034u, 0u);                                      /* 0x03A576 clr.w $34(a1) */
    wr16(m, a1 + 0x003Au, 0u);                                      /* 0x03A57A clr.w $3a(a1) */
    wr16(m, a1 + 0x0024u, 0x07FFu);                                 /* 0x03A57E move.w #$7ff, $24(a1) */
    wr16(m, a1 + 0x0026u, 0x07FFu);                                 /* 0x03A584 move.w #$7ff, $26(a1) */

    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]);                                     /* 0x03A58A move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                  /* 0x03A58E rts */
    return 0;
}

int Gl_05911E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x34EFu) == 0u) {                               /* 0x05911E tst.b -$34ef(a5) ; beq.b $59170 */
        /* 0x059170 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x0005912Au);                                   /* 0x059124 jsr $3a8ea.l */
    if (sub_03A8EA(m, r) < 0) return -1;

    uint32_t a1 = r->a[1];
    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05912A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu) + 0x1B00u;                      /* 0x05912E..059132 */
    r->d[2] = rd32(m, a1 + 0x0008u);                                /* 0x059138 move.l $8(a1), d2 */
    r->d[3] = rd32(m, a1 + 0x000Cu);                                /* 0x05913C move.l $c(a1), d3 */
    push_long(m, r, 0x00059146u);                                   /* 0x059140 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0) return -1;

    r->d[4] = (uint32_t)(uint8_t)r->d[0];                           /* 0x059146..059148 moveq #0,d4 ; move.b d0,d4 */
    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05914A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu) + 0x1B00u;                      /* 0x05914E..059152 */
    r->d[2] = rd32(m, a4 + 0x0010u) - 0x0200u;                      /* 0x059158..05915C */
    r->d[3] = 5u;                                                   /* 0x059162 moveq #$5, d3 */
    push_long(m, r, 0x0005916Au);                                   /* 0x059164 jsr $3a51a.l */
    if (sub_03A51A(m, r) < 0) return -1;

    if (r->a[1] != 0u) {                                            /* 0x05916A beq.b $59170 */
        wr32(m, r->a[1] + 0x007Cu, a4);                             /* 0x05916C move.l a4, $7c(a1) */
    }
    r->a[7] += 4u;                                                  /* 0x059170 rts */
    return 0;
}
