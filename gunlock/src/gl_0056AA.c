/* ROM 0x0056AA: Animate a vertical wipe with two moving scanline boundaries. */
#include "gl_auto.h"

/* ROM 0x009D88: fill the 256 line-control words in display order. */
static int sub_009D88(const f3mem_t *m, f3regs_t *r)
{
    if (!rd8(m, r->a[5] - 0x5CCEu))                 /* 0x009D88..0x009D94 */
        r->d[0] |= r->d[6] & 0xF0u;
    int reverse = rd8(m, r->a[5] - 0x5D51u) != 0;  /* 0x009D96..0x009D9A */
    uint32_t base = r->a[0];
    uint16_t edge = r->d[0] | 15u;
    uint16_t body = (edge & 0xFFF0u) | (~r->d[6] & 15u);
    /* 0x009D9C..0x009DC8 forward, 0x009DCA..0x009DFA reverse */
    for (unsigned i = 0; i < 256; ++i)
        wr16(m, base + 2u * (reverse ? 255 - i : i), i < 32 || i == 255 ? edge : body);
    r->a[0] = base + (reverse ? 0u : 510u);
    r->d[0] = set_word(r->d[0], edge);
    r->d[1] |= 0xFFFFu;
    r->a[7] += 4u;
    return 0;
}

int Gl_0056AA(const f3mem_t *m, f3regs_t *r)
{
    /* Resume at a saved task PC or object update callback. */
    if (r->pc == 0x00571Cu) goto L00571C;

    /* 0x0056AA st.b -$7f13(a5) */
    wr8(m, r->a[5] - 0x7F13u, 0xFFu);
    /* 0x0056AE lea.l $62623e.l, a0 */
    r->a[0] = 0x62623Eu;
    /* 0x0056B4 tst.b -$5d51(a5) */
    /* 0x0056B8 beq.b $56c0 */
    if ((uint8_t)rd8(m, r->a[5] - 0x5D51u) == 0) goto L0056C0;
    /* 0x0056BA lea.l $626202.l, a0 */
    r->a[0] = 0x626202u;
L0056C0:
    /* 0x0056C0 move.w -$7f2a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F2Au));
    /* 0x0056C4 tst.b -$7f14(a5) */
    /* 0x0056C8 bpl.b $56ce */
    if ((int8_t)rd8(m, r->a[5] - 0x7F14u) >= 0) goto L0056CE;
    /* 0x0056CA move.w -$7f16(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F16u));
L0056CE:
    /* 0x0056CE move.w #$df, d7 */
    r->d[7] = set_word(r->d[7], 0xDFu);
L0056D2:
    /* 0x0056D2 move.w d0, (a0)+ */
    wr16(m, r->a[0], r->d[0]);
    r->a[0] += 2u;
    /* 0x0056D4 dbra d7, $56d2 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L0056D2;
    /* 0x0056D8 move.w #$1800, d0 */
    r->d[0] = set_word(r->d[0], 0x1800u);
    /* 0x0056DC move.b #$d, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)(0xDu);
    /* 0x0056E0 lea.l $620400.l, a0 */
    r->a[0] = 0x620400u;
    /* 0x0056E6 jsr $9d88.l */
    push_long(m, r, 0x0056ECu);
    if (sub_009D88(m, r) < 0) return -1;
    /* 0x0056EC link.w a6, #$ffe0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 0x20u;
    /* 0x0056F0 move.l #$ffd08000, -$20(a6) */
    wr32(m, r->a[6] - 0x20u, 0xFFD08000u);
    /* 0x0056F8 move.l #$1108000, -$1c(a6) */
    wr32(m, r->a[6] - 0x1Cu, 0x1108000u);
    /* 0x005700 lea.l $62623e.l, a4 */
    r->a[4] = 0x62623Eu;
    /* 0x005706 tst.b -$5d51(a5) */
    /* 0x00570A beq.b $5712 */
    if ((uint8_t)rd8(m, r->a[5] - 0x5D51u) == 0) goto L005712;
    /* 0x00570C lea.l $626202.l, a4 */
    r->a[4] = 0x626202u;
L005712:
    /* 0x005712 move.w #$1, -(a7) */
    push_word(m, r, 0x1u);
    /* 0x005716 jsr $14f2.l */
    push_long(m, r, 0x00571Cu);
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x00571Cu) return 0;
L00571C:
    /* 0x00571C addq.l #$2, a7 */
    r->a[7] = r->a[7] + 0x2u;
    /* 0x00571E move.w -$7f2a(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F2Au));
    /* 0x005722 tst.b -$7f14(a5) */
    /* 0x005726 bpl.b $572c */
    if ((int8_t)rd8(m, r->a[5] - 0x7F14u) >= 0) goto L00572C;
    /* 0x005728 move.w -$7f16(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F16u));
L00572C:
    /* 0x00572C move.w -$20(a6), d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] - 0x20u));
    /* 0x005730 addi.w #$2f, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x2Fu);
    /* 0x005734 cmpi.w #$e0, d1 */
    /* 0x005738 bcs.b $573c */
    if ((uint16_t)r->d[1] < (uint16_t)0xE0u) goto L00573C;
    /* 0x00573A moveq #$0, d1 */
    r->d[1] = 0x0u;
L00573C:
    /* 0x00573C move.w -$1c(a6), d2 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] - 0x1Cu));
    /* 0x005740 subi.w #$2f, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] - 0x2Fu);
    /* 0x005744 cmpi.w #$e0, d2 */
    /* 0x005748 bls.b $574e */
    if ((uint16_t)r->d[2] <= (uint16_t)0xE0u) goto L00574E;
    /* 0x00574A move.w #$e0, d2 */
    r->d[2] = set_word(r->d[2], 0xE0u);
L00574E:
    /* 0x00574E cmp.w d2, d1 */
    /* 0x005750 bge.b $575c */
    if ((int16_t)r->d[1] >= (int16_t)r->d[2]) goto L00575C;
L005752:
    /* 0x005752 move.w d0, (a4, d1.w * 2) */
    wr16(m, r->a[4] + (int16_t)r->d[1] * 2, r->d[0]);
    /* 0x005756 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], r->d[1] + 0x1u);
    /* 0x005758 cmp.w d2, d1 */
    /* 0x00575A blt.b $5752 */
    if ((int16_t)r->d[1] < (int16_t)r->d[2]) goto L005752;
L00575C:
    /* 0x00575C move.w #$ffff, (a4) */
    wr16(m, r->a[4], 0xFFFFu);
    /* 0x005760 move.w #$ffff, $1be(a4) */
    wr16(m, r->a[4] + 0x1BEu, 0xFFFFu);
    /* 0x005766 moveq #$1, d2 */
    r->d[2] = 0x1u;
    /* 0x005768 lea.l -$18(a6), a0 */
    r->a[0] = r->a[6] - 0x18u;
L00576C:
    /* 0x00576C jsr $57fc(pc) */
    push_long(m, r, 0x005770u);
    if (Gl_0057FC(m, r) < 0) return -1;
    /* 0x005770 move.w d0, (a0)+ */
    wr16(m, r->a[0], r->d[0]);
    r->a[0] += 2u;
    /* 0x005772 addq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], r->d[2] + 0x1u);
    /* 0x005774 cmpi.w #$8, d2 */
    /* 0x005778 bls.b $576c */
    if ((uint16_t)r->d[2] <= (uint16_t)0x8u) goto L00576C;
    /* 0x00577A moveq #$7, d7 */
    r->d[7] = 0x7u;
    /* 0x00577C lea.l -$8(a6), a3 */
    r->a[3] = r->a[6] - 0x8u;
    /* 0x005780 move.w -$20(a6), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] - 0x20u));
L005784:
    /* 0x005784 move.w -(a3), d0 */
    r->a[3] -= 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));
    /* 0x005786 moveq #$5, d5 */
    r->d[5] = 0x5u;
L005788:
    /* 0x005788 cmpi.w #$70, d6 */
    /* 0x00578C bhi.b $5792 */
    if ((uint16_t)r->d[6] > (uint16_t)0x70u) goto L005792;
    /* 0x00578E move.w d0, (a4, d6.w * 2) */
    wr16(m, r->a[4] + (int16_t)r->d[6] * 2, r->d[0]);
L005792:
    /* 0x005792 addq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] + 0x1u);
    /* 0x005794 dbra d5, $5788 */
    r->d[5] = set_word(r->d[5], r->d[5] - 1u);
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L005788;
    /* 0x005798 dbra d7, $5784 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L005784;
    /* 0x00579C moveq #$7, d7 */
    r->d[7] = 0x7u;
    /* 0x00579E lea.l -$8(a6), a3 */
    r->a[3] = r->a[6] - 0x8u;
    /* 0x0057A2 move.w -$1c(a6), d6 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[6] - 0x1Cu));
L0057A6:
    /* 0x0057A6 move.w -(a3), d0 */
    r->a[3] -= 2u;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));
    /* 0x0057A8 moveq #$5, d5 */
    r->d[5] = 0x5u;
L0057AA:
    /* 0x0057AA cmpi.w #$70, d6 */
    /* 0x0057AE bcs.b $57ba */
    if ((uint16_t)r->d[6] < (uint16_t)0x70u) goto L0057BA;
    /* 0x0057B0 cmpi.w #$df, d6 */
    /* 0x0057B4 bhi.b $57ba */
    if ((uint16_t)r->d[6] > (uint16_t)0xDFu) goto L0057BA;
    /* 0x0057B6 move.w d0, (a4, d6.w * 2) */
    wr16(m, r->a[4] + (int16_t)r->d[6] * 2, r->d[0]);
L0057BA:
    /* 0x0057BA subq.w #$1, d6 */
    r->d[6] = set_word(r->d[6], r->d[6] - 0x1u);
    /* 0x0057BC dbra d5, $57aa */
    r->d[5] = set_word(r->d[5], r->d[5] - 1u);
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L0057AA;
    /* 0x0057C0 dbra d7, $57a6 */
    r->d[7] = set_word(r->d[7], r->d[7] - 1u);
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L0057A6;
    /* 0x0057C4 move.l #$b00000, d0 */
    r->d[0] = 0xB00000u;
    /* 0x0057CA sub.l -$20(a6), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[6] - 0x20u);
    /* 0x0057CE asr.l #$5, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x5u;
    /* 0x0057D0 add.l d0, -$20(a6) */
    wr32(m, r->a[6] - 0x20u, rd32(m, r->a[6] - 0x20u) + r->d[0]);
    /* 0x0057D4 move.l #$300000, d0 */
    r->d[0] = 0x300000u;
    /* 0x0057DA sub.l -$1c(a6), d0 */
    r->d[0] = r->d[0] - rd32(m, r->a[6] - 0x1Cu);
    /* 0x0057DE asr.l #$5, d0 */
    r->d[0] = (int32_t)r->d[0] >> 0x5u;
    /* 0x0057E0 add.l d0, -$1c(a6) */
    wr32(m, r->a[6] - 0x1Cu, rd32(m, r->a[6] - 0x1Cu) + r->d[0]);
    /* 0x0057E4 cmpi.w #$70, -$20(a6) */
    /* 0x0057EA bls.w $5712 */
    if ((uint16_t)rd16(m, r->a[6] - 0x20u) <= (uint16_t)0x70u) goto L005712;
    /* 0x0057EE cmpi.w #$70, -$1c(a6) */
    /* 0x0057F4 bcc.w $5712 */
    if ((uint16_t)rd16(m, r->a[6] - 0x1Cu) >= (uint16_t)0x70u) goto L005712;
    /* 0x0057F8 unlk a6 */
    r->a[7] = r->a[6] + 4u;
    r->a[6] = rd32(m, r->a[6]);
    /* 0x0057FA rts */
    r->a[7] += 4u;
    return 0;
}
