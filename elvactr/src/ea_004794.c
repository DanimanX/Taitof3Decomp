/* ROM 0x004794: pick the floor record near (word[A4+0x46], word[A4+0x4A])
 * out of the 0x10-byte record list at (A5-0x866).  The list is walked while
 * the record's aligned +4 word differs from A4+0x4A; records whose +4 word
 * still matches are then stepped through while (A4+0x46 - record+2) stays
 * within the +-0x20 window at 0x4852.  On a hit whose A5-0x84E bit 7 is set,
 * D0/D1 become the record's +2/+4 words and its +0xA word is stored to
 * A4+0x5C; anything else returns the untouched A4+0x46/+0x4A pair with A0=0. */
#include "ea_auto.h"

int Ea_004794(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1, d2, d3, d4, a0;
    uint16_t w;

    /* 0x004794 movem.l d2-d4,-(a7) */
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    wr32(m, r->a[7] + 8u, d4);

    /* 0x004798 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    /* 0x00479C */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);

    /* 0x0047A0 move.w d1,d2 ; andi.w #7,d2 ; 0x0047A6 bne.w 0x4840 */
    d2 = (d2 & 0xFFFF0000u) | ((uint16_t)d1 & 7u);
    if ((uint16_t)d2 != 0u)
        goto l4840;

    /* 0x0047AA andi.w #0xFFF0,d1 ; 0x0047AE clr.w d2 */
    d1 = (d1 & 0xFFFF0000u) | ((uint16_t)d1 & 0xFFF0u);
    d2 = d2 & 0xFFFF0000u;
    /* 0x0047B0 movea.l -0x866(a5),a0 */
    a0 = rd32(m, a5 - 0x866u);

l47B4:                                          /* 0x0047B4 */
    if ((int16_t)rd16(m, a0) < 0)                /* tst.w (a0) ; blt 0x47D6 */
        goto l47D6;
    /* 0x0047B8 move.w 4(a0),d3 ; andi.w #0xFFF0,d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(rd16(m, a0 + 4u) & 0xFFF0u);
    /* 0x0047C0 cmp.w d3,d1 */
    if ((uint16_t)d1 == (uint16_t)d3)            /* 0x0047C2 beq 0x47E6 */
        goto l47E6;
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)  /* 0x0047C4 blt 0x47D6 */
        goto l47D6;
    /* 0x0047C6 tst.w d2 ; 0x0047C8 blt.w 0x4840 */
    if ((int16_t)d2 < 0)
        goto l4840;
    /* 0x0047CC move.w #1,d2 ; 0x0047D0 lea 0x10(a0),a0 ; 0x0047D4 bra */
    d2 = (d2 & 0xFFFF0000u) | 1u;
    a0 += 0x10u;
    goto l47B4;

l47D6:                                          /* 0x0047D6 */
    /* 0x0047D6 tst.w d2 ; 0x0047D8 bgt.w 0x4840 */
    if ((int16_t)d2 > 0)
        goto l4840;
    /* 0x0047DC move.w #0xFFFF,d2 ; 0x0047E0 lea -0x10(a0),a0 ; 0x0047E4 bra */
    d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;
    a0 -= 0x10u;
    goto l47B4;

l47E6:                                          /* 0x0047E6 move.w #1,d2 */
    d2 = (d2 & 0xFFFF0000u) | 1u;

l47EA:                                          /* 0x0047EA */
    /* 0x0047EA move.w d0,d3 ; sub.w 2(a0),d3 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a0 + 2u));
    /* 0x0047F0 cmp2.w 0x4852(pc),d3 -- bounds 0xFFE0..0x0020; 'bcc' at
     * 0x0047F8 branches while D3 is not below the low bound (signed). */
    if ((int16_t)d3 >= (int16_t)rd16(m, 0x004852u) && (int16_t)d3 <= (int16_t)rd16(m, 0x004854u)) /* bcc: inside both bounds */
        goto l481E;
    /* 0x0047FA move.w #0x10,d3 ; 0x0047FE tst.w d2 ; 0x004800 bgt 0x4804
     * 0x004802 neg.w d3 */
    d3 = (d3 & 0xFFFF0000u) | 0x10u;
    if (!((int16_t)d2 > 0))
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d3);
    /* 0x004804 adda.w d3,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d3;
    /* 0x004806 tst.w (a0) ; 0x004808 blt.b 0x481C */
    if ((int16_t)rd16(m, a0) < 0)
        goto l481C;
    /* 0x00480A move.w d1,d4 ; andi.w #0xFFF0,d4 */
    d4 = (d4 & 0xFFFF0000u) | ((uint16_t)d1 & 0xFFF0u);
    /* 0x004810 move.w 4(a0),d3 ; andi.w #0xFFF0,d3 ; 0x004818 sub.w d3,d4 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(rd16(m, a0 + 4u) & 0xFFF0u);
    if ((uint16_t)d4 == (uint16_t)d3)             /* 0x00481A beq 0x47EA */
        goto l47EA;

l481C:                                          /* 0x00481C suba.w d3,a0 */
    a0 -= (uint32_t)(int32_t)(int16_t)(uint16_t)d3;

l481E:                                          /* 0x00481E moveq #0,d0 */
    d0 = (d0 & 0xFFFF0000u) | 0u;
    d0 = 0u;
    /* 0x004820 move.w 0xE(a0),d0 */
    d0 = rd16(m, a0 + 0xEu);
    /* 0x004824 bftst -0x84E(a5){0:1} ; 0x00482A beq 0x4840 */
    /* extension 0x0801: the bit offset is D0, counted from the MSB of the byte at -0x84E(a5) */
    if ((rd8(m, a5 - 0x84Eu + (d0 >> 3)) & (0x80u >> (d0 & 7u))) == 0u)
        goto l4840;
    /* 0x00482C move.w 2(a0),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0 + 2u);
    /* 0x004830 move.w 4(a0),d1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0 + 4u);
    /* 0x004834 move.w 0xA(a0),0x5C(a4) */
    w = rd16(m, a0 + 0xAu);
    wr16(m, a4 + 0x5Cu, w);
    goto lRet;

l4840:                                          /* 0x004840 */
    /* 0x004840 move.w 0x46(a4),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    /* 0x004844 move.w 0x4A(a4),d1 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    /* 0x004848 movea.w #0,a0 */
    a0 = 0u;

lRet:                                           /* 0x00483A..0x00483E movem/rts */
    r->d[2] = rd32(m, sp - 12u + 0u);
    r->d[3] = rd32(m, sp - 12u + 4u);
    r->d[4] = rd32(m, sp - 12u + 8u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                          /* the rts pops the return address */
    return 0;
}
