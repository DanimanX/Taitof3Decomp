/* ROM 0x0D0D0E: gate test between the two actor records at A5+0x9A and
 * A5-0x842 (swapped by the low word of the stack argument, i.e. SP+6).  It
 * measures each record's field $66 against the level baseline $1BCA, and
 * writes the verdict (0 or -1) into the gate word A5+0x976 - or returns
 * without touching it when the argument's high word (SP+4) selects the other
 * direction and the pair is not in the required ordering.  D0/A3/A4 are
 * saved and restored, so only that one word can change. */
#include "ea_auto.h"

/* The ROM's "scc.b d0 ; ext.w d0" pair: the low byte becomes 0xFF (cond true)
 * or 0x00 (false), then sign-extends into the low word; the high word of D0
 * is untouched. */
static uint32_t scc_ext(uint32_t d0, int cond)
{
    return (d0 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(cond ? -1 : 0);
}

int Ea_0D0D0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp0 = r->a[7];      /* points at the return address */
    const uint32_t sp = sp0 - 12u;     /* after the prologue's movem */
    uint32_t d0 = r->d[0];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t t;

    /* 0x0D0D0E movem.l d0/a3-a4,-(a7): 12 bytes, D0 at the lowest address */
    wr32(m, sp + 0u, d0);
    wr32(m, sp + 4u, a3);
    wr32(m, sp + 8u, a4);

    /* 0x0D0D12 tst.w $976(a5) ; 0x0D0D16 bne.w $d0e58 (gate busy -> D0 = 0) */
    if (rd16(m, a5 + 0x0976u) != 0)
        goto L0E58;

    /* 0x0D0D1A lea.l -$842(a5),a4 ; 0x0D0D1E lea.l $9a(a5),a3 */
    a4 = a5 - 0x0842u;                              /* 0x4077BE */
    a3 = a5 + 0x009Au;                              /* 0x40809A */

    /* 0x0D0D22 tst.w $12(a7) ; 0x0D0D26 beq.b $d0d2a ; 0x0D0D28 exg.l a4,a3
     * (A7 = SP-12 here, so $12(a7)/$10(a7) are the argument words at SP+6/SP+4) */
    if (rd16(m, sp0 + 6u) != 0) {
        t = a3; a3 = a4; a4 = t;
    }

    /* 0x0D0D2A move.w $1bd4(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x1BD4u);

    /* 0x0D0D2E tst.w $10(a7) ; 0x0D0D32 bpl.w $d0de6 */
    if ((int16_t)rd16(m, sp0 + 4u) >= 0)
        goto L0DE6;

    /* 0x0D0D36 btst.b #$0,d0 ; 0x0D0D3A bne.b $d0d46 */
    if (d0 & 1u)
        goto L0D46;

    /* 0x0D0D3C tst.b $1bd9(a5) ; 0x0D0D40 beq.b $d0da8 ; 0x0D0D42 bra.w $d0e60 */
    if (rd8(m, a5 + 0x1BD9u) == 0)
        goto L0DA8;
    goto L0E60;

L0D46:
    /* 0x0D0D46 move.w $66(a3),d0 ; 0x0D0D4A tst.l $42(a3) ; beq.b $d0d58
     * 0x0D0D50 tst.w $46(a3) ; bne.b $d0d58 ; 0x0D0D56 subq.w #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0066u);
    if (rd32(m, a3 + 0x0042u) != 0 && rd16(m, a3 + 0x0046u) == 0)
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 2u);

    /* 0x0D0D58 sub.w $1bca(a5),d0 ; 0x0D0D5C cmpi.w #$a8,d0
     * 0x0D0D60 bgt.w $d0e58 ; 0x0D0D64 bne.b $d0d94 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    if ((int16_t)(d0 & 0xFFFFu) > 0xA8)
        goto L0E58;
    if ((uint16_t)d0 != 0xA8u)
        goto L0D94;

    /* 0x0D0D66 move.l $42(a3),d0 ; 0x0D0D6A cmp.l $42(a4),d0 ; bne.w $d0e58 */
    d0 = rd32(m, a3 + 0x0042u);
    if (d0 != rd32(m, a4 + 0x0042u))
        goto L0E58;

    /* 0x0D0D72 move.w $66(a4),d0 ; 0x0D0D76 tst.w $46(a4) ; bne.b $d0d7e
     * 0x0D0D7C subq.w #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0066u);
    if (rd16(m, a4 + 0x0046u) == 0)
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 2u);

    /* 0x0D0D7E sub.w $1bca(a5),d0 ; 0x0D0D82 cmpi.w #$a8,d0
     * 0x0D0D86 sle.b d0 ; 0x0D0D88 ext.w d0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    d0 = scc_ext(d0, (int16_t)(d0 & 0xFFFFu) <= 0xA8);
    /* 0x0D0D8A move.w d0,$976(a5) ; 0x0D0D8E movem.l (a7)+,d0/a3-a4 ; rts */
    wr16(m, a5 + 0x0976u, (uint16_t)d0);
    goto restore;

L0D94:
    /* 0x0D0D94 move.w $66(a4),d0 ; 0x0D0D98 sub.w $1bca(a5),d0
     * 0x0D0D9C cmpi.w #$a8,d0 ; 0x0D0DA0 seq.b d0 ; 0x0D0DA2 ext.w d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0066u);
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    d0 = scc_ext(d0, (uint16_t)d0 == 0xA8u);
    /* 0x0D0DA4 move.w d0,$976(a5) ; falls into 0x0D0DA8 */
    wr16(m, a5 + 0x0976u, (uint16_t)d0);

L0DA8:
    /* 0x0D0DA8 movem.l (a7)+,d0/a3-a4 ; rts */
    goto restore;

L0E58:
    /* 0x0D0E58 moveq #$0,d0 ; 0x0D0E5A movem.l (a7)+,d0/a3-a4 ; rts */
    d0 = 0u;
    goto restore;

L0DE6:
    /* 0x0D0DE6 btst.b #$1,d0 ; 0x0D0DEA bne.b $d0df4
     * 0x0D0DEC tst.b $1bd9(a5) ; 0x0D0DF0 beq.b $d0e52 ; 0x0D0DF2 bra.b $d0dae */
    if (d0 & 2u)
        goto L0DF4;
    if (rd8(m, a5 + 0x1BD9u) == 0)
        goto restore;                               /* 0x0D0E52 */
    goto L0DAE;

L0DAE:
    /* 0x0D0DAE move.w $66(a3),d0 ; 0x0D0DB2 tst.l $42(a3) ; beq.b $d0dc0
     * 0x0D0DB8 tst.w $46(a3) ; bne.b $d0dc0 ; 0x0D0DBE subq.w #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0066u);
    if (rd32(m, a3 + 0x0042u) != 0 && rd16(m, a3 + 0x0046u) == 0)
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 2u);
    /* 0x0D0DC0 sub.w $1bca(a5),d0 ; 0x0D0DC4 cmpi.w #$a8,d0
     * 0x0D0DC8 blt.w $d0e58 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    if ((int16_t)(d0 & 0xFFFFu) < 0xA8)
        goto L0E58;
    /* 0x0D0DCC move.w $66(a4),d0 ; 0x0D0DD0 sub.w $1bca(a5),d0
     * 0x0D0DD4 cmpi.w #$a8,d0 ; 0x0D0DD8 seq.b d0 ; 0x0D0DDA ext.w d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0066u);
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    d0 = scc_ext(d0, (uint16_t)d0 == 0xA8u);
    /* 0x0D0DDC move.w d0,$976(a5) ; 0x0D0DE0 movem.l (a7)+ ; 0x0D0DE4 rts */
    wr16(m, a5 + 0x0976u, (uint16_t)d0);
    goto restore;

L0DF4:
    /* 0x0D0DF4 move.w $66(a3),d0 ; 0x0D0DF8 tst.l $42(a3) ; beq.b $d0e06
     * 0x0D0DFE tst.w $46(a3) ; bne.b $d0e06 ; 0x0D0E04 subq.w #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0066u);
    if (rd32(m, a3 + 0x0042u) != 0 && rd16(m, a3 + 0x0046u) == 0)
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 2u);
    /* 0x0D0E06 sub.w $1bca(a5),d0 ; 0x0D0E0A cmpi.w #$70,d0
     * 0x0D0E0E blt.b $d0e58 ; 0x0D0E10 bne.b $d0e3e */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    if ((int16_t)(d0 & 0xFFFFu) < 0x70)
        goto L0E58;
    if ((uint16_t)d0 != 0x70u)
        goto L0E3E;
    /* 0x0D0E12 move.l $42(a3),d0 ; 0x0D0E16 cmp.l $42(a4),d0 ; bne.b $d0e58 */
    d0 = rd32(m, a3 + 0x0042u);
    if (d0 != rd32(m, a4 + 0x0042u))
        goto L0E58;
    /* 0x0D0E1C move.w $66(a4),d0 ; 0x0D0E20 tst.w $46(a4) ; bne.b $d0e28
     * 0x0D0E26 subq.w #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0066u);
    if (rd16(m, a4 + 0x0046u) == 0)
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 2u);
    /* 0x0D0E28 sub.w $1bca(a5),d0 ; 0x0D0E2C cmpi.w #$70,d0
     * 0x0D0E30 sge.b d0 ; 0x0D0E32 ext.w d0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    d0 = scc_ext(d0, (int16_t)(d0 & 0xFFFFu) >= 0x70);
    /* 0x0D0E34 move.w d0,$976(a5) ; 0x0D0E38 movem.l (a7)+ ; 0x0D0E3C rts */
    wr16(m, a5 + 0x0976u, (uint16_t)d0);
    goto restore;

L0E3E:
    /* 0x0D0E3E move.w $66(a4),d0 ; 0x0D0E42 sub.w $1bca(a5),d0
     * 0x0D0E46 cmpi.w #$70,d0 ; 0x0D0E4A seq.b d0 ; 0x0D0E4C ext.w d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0066u);
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    d0 = scc_ext(d0, (uint16_t)d0 == 0x70u);
    /* 0x0D0E4E move.w d0,$976(a5) ; 0x0D0E52 movem.l (a7)+ ; 0x0D0E56 rts */
    wr16(m, a5 + 0x0976u, (uint16_t)d0);
    goto restore;

L0E60:
    /* 0x0D0E60 move.w $66(a3),d0 ; 0x0D0E64 tst.l $42(a3) ; beq.b $d0e72
     * 0x0D0E6A tst.w $46(a3) ; bne.b $d0e72 ; 0x0D0E70 subq.w #$2,d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 0x0066u);
    if (rd32(m, a3 + 0x0042u) != 0 && rd16(m, a3 + 0x0046u) == 0)
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - 2u);
    /* 0x0D0E72 sub.w $1bca(a5),d0 ; 0x0D0E76 cmpi.w #$72,d0
     * 0x0D0E7A bgt.b $d0e58 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    if ((int16_t)(d0 & 0xFFFFu) > 0x72)
        goto L0E58;
    /* 0x0D0E7C move.w $66(a4),d0 ; 0x0D0E80 sub.w $1bca(a5),d0
     * 0x0D0E84 cmpi.w #$70,d0 ; 0x0D0E88 seq.b d0 ; 0x0D0E8A ext.w d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0066u);
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x1BCAu));
    d0 = scc_ext(d0, (uint16_t)d0 == 0x70u);
    /* 0x0D0E8C move.w d0,$976(a5) ; 0x0D0E90 movem.l (a7)+ ; 0x0D0E94 rts */
    wr16(m, a5 + 0x0976u, (uint16_t)d0);

restore:
    /* 0x0D0D8E / 0x0D0DA8 / 0x0D0DAC / 0x0D0DE0 / 0x0D0E38 / 0x0D0E52 /
     * 0x0D0E56 / 0x0D0E5A / 0x0D0E90: movem.l (a7)+,d0/a3-a4 ; rts
     * (D0 ends as the entry D0, so the only visible effect is $976) */
    r->d[0] = rd32(m, sp + 0u);
    r->a[3] = rd32(m, sp + 4u);
    r->a[4] = rd32(m, sp + 8u);
    r->a[7] = sp0 + 4u;                 /* the rts pops the return address */
    return 0;
}
