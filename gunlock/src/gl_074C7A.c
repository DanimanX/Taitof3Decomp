/* ROM 0x074C7A: spawn a 0x80-byte "burst" record from the pool 0x418A08 /
 * 0x419A08 (kind 7) when the level is armed (A5-0x34EF != 0) and gameplay is
 * running (A5-0x5CE4 == 0). The record gets A0 (the direction table entry) at
 * +0x70, the offset position A0-relative at +0x74, the D5 orientation byte at
 * +0x38, the distance 2*(A5-0x5CF0)+0x2C0 at +0x68, and the projection of
 * D0/D1 through 0x04B638 at +0x18. */
#include "gl_auto.h"

/* 0x03A51A: allocate one of the 0x20 0x80-byte records of the 0x418A08 pool
 * (walking up) or the 0x419A08 pool (walking down) according to the toggled
 * byte at A5+0x620A; D3 selects the 4-byte-entry table at 0x039434. Returns
 * with A1 = the record (Z clear) or A1 = 0 (Z set); D7 preserved. */
static int s03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);                     /* 0x03A51A move.l d7,-(a7) */
    /* 0x03A51C not.b $620a(a5) ; 0x03A520 bmi.b $3a540 */
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);
    wr8(m, a5 + 0x620Au, nb);
    if ((nb & 0x80u) != 0u) {
        /* 0x03A540 lea.l $419a08.l,a1 ; 0x03A546 move.w #$1f,d7 */
        r->a[1] = 0x00419A08u;
        d7 = 0x001Fu;
        for (;;) {
            r->a[1] -= 0x80u;                     /* 0x03A54A lea.l -$80(a1),a1 */
            if (rd16(m, r->a[1]) == 0u)           /* 0x03A54E tst.w (a1) ; beq */
                goto found;
            d7 = (uint16_t)(d7 - 1u);             /* 0x03A552 dbra d7,$3a54a */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        /* 0x03A522 lea.l $418a08.l,a1 ; 0x03A528 move.w #$1f,d7 */
        r->a[1] = 0x00418A08u;
        d7 = 0x001Fu;
        for (;;) {
            if (rd16(m, r->a[1]) == 0u)           /* 0x03A52C tst.w (a1) ; beq */
                goto found;
            r->a[1] += 0x80u;                     /* 0x03A530 lea.l $80(a1),a1 */
            d7 = (uint16_t)(d7 - 1u);             /* 0x03A534 dbra d7,$3a52c */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    /* 0x03A538 / 0x03A556 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

found:
    /* 0x03A55E move.w d3,(a1) */
    wr16(m, r->a[1], (uint16_t)r->d[3]);
    /* 0x03A560 move.l $eed2(a16,d3.w*4),$4(a1)  (long table at 0x039434) */
    wr32(m, r->a[1] + 4u,
         rd32(m, 0x039434u + (uint32_t)(uint16_t)r->d[3] * 4u));
    /* 0x03A568 movem.l d0-d2,$8(a1) ; 0x03A56E move.l d4,$40(a1) */
    wr32(m, r->a[1] + 0x08u, r->d[0]);
    wr32(m, r->a[1] + 0x0Cu, r->d[1]);
    wr32(m, r->a[1] + 0x10u, r->d[2]);
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 0x03A572 clr.l $3c(a1) ; 0x03A576 clr.w $34(a1) ; 0x03A57A clr.w $3a(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    wr16(m, r->a[1] + 0x34u, 0u);
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A57E move.w #$7ff,$24(a1) ; 0x03A584 move.w #$7ff,$26(a1) */
    wr16(m, r->a[1] + 0x24u, 0x07FFu);
    wr16(m, r->a[1] + 0x26u, 0x07FFu);
    /* 0x03A58A move.l (a7)+,d7 ; 0x03A58C tst.l a1 ; 0x03A58E rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 1;
}

/* 0x04B638 leaves D2.b = D0.b and D3.w = D1.w; the accepted gl_04B638.c zeroes
 * those upper bits, so the call is wrapped here to keep the ROM's move.b /
 * move.w semantics. */
static int s04B638(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t d2 = r->d[2], d3 = r->d[3];

    push_long(m, r, ret);
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[2] = (d2 & 0xFFFFFF00u) | (r->d[2] & 0x000000FFu);
    r->d[3] = (d3 & 0xFFFF0000u) | (r->d[3] & 0x0000FFFFu);
    return 0;
}

int Gl_074C7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1, a0, d1;

    /* 0x074C7A tst.b -$34ef(a5) ; 0x074C7E beq.w $74cc8 */
    if (rd8(m, a5 - 0x34EFu) == 0u)
        goto done;
    /* 0x074C82 tst.b -$5ce4(a5) ; 0x074C86 bne.w $74cc8 */
    if (rd8(m, a5 - 0x5CE4u) != 0u)
        goto done;
    /* 0x074C8A moveq #$7,d3 ; 0x074C8C jsr $3a51a.l ; 0x074C92 beq.w $74cc8 */
    r->d[3] = 7u;
    push_long(m, r, 0x074C92u);
    if (s03A51A(m, r) == 0)
        goto done;
    a1 = r->a[1];
    a0 = r->a[0];

    /* 0x074C96 move.l a0,$70(a1) */
    wr32(m, a1 + 0x0070u, a0);
    /* 0x074C9A sub.l (a0)+,d0 ; 0x074C9C sub.l (a0),d1 */
    r->d[0] = r->d[0] - rd32(m, a0);
    a0 += 4u;
    r->d[1] = r->d[1] - rd32(m, a0);
    r->a[0] = a0;
    /* 0x074C9E movem.l d0-d1,$74(a1) */
    wr32(m, a1 + 0x0074u, r->d[0]);
    wr32(m, a1 + 0x0078u, r->d[1]);
    /* 0x074CA4 clr.w $38(a1) ; 0x074CA8 move.b d5,$38(a1) */
    wr16(m, a1 + 0x0038u, 0u);
    wr8(m, a1 + 0x0038u, (uint8_t)r->d[5]);
    /* 0x074CAC move.b d5,d0 ; 0x074CAE move.w -$5cf0(a5),d1 ;
     * 0x074CB2 add.w d1,d1 ; 0x074CB4 addi.w #$2c0,d1 ; 0x074CB8 move.w d1,$68(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu);
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x5CF0u);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)d1);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x02C0u);
    r->d[1] = d1;
    wr16(m, a1 + 0x0068u, (uint16_t)d1);
    /* 0x074CBC jsr $4b638.l ; 0x074CC2 movem.l d0-d1,$18(a1) */
    if (s04B638(m, r, 0x074CC2u) < 0)
        return -1;
    wr32(m, a1 + 0x0018u, r->d[0]);
    wr32(m, a1 + 0x001Cu, r->d[1]);

done:
    /* 0x074CC8 rts */
    r->a[7] = sp + 4u;
    return 0;
}
