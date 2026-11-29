/* ROM 0x155406: per-frame step of the object at A4 while it is entering the
 * screen.  With the A5+0x3790 gate set it re-arms the object onto its +0x1C
 * script (0x1553A2) and finishes through the 0x3B96 tail (clr.l (A4) ; rts).
 * Otherwise it tests the object's +0xDA axis against the camera at A5+0x1BC6:
 * 0 <= d < 0xE8 continues in the shared box update at 0x3AAC, anything else
 * erases the object's tile row (0x155630) and kills the task via 0x3B96. */
#include "ea_auto.h"

/* 0x155630: erase the object's footprint.  x = +0xDA - cam(A5+0x1BC6) and
 * y = +0xDC - cam, both biased by the +0x376A input word (0x376C/0x376E/0x3770),
 * clamped to the ROM window {0xFF80, 0x168}, then the word span
 * A5+0x4A68[x..y] is filled with 0xBBBB by 0x1503C6 and, when the first cell
 * already held 0xBBBB, the gfx row at 0x626200 is cleared by 0x150DF0.
 * Finally the counter at A5+0x3792 is decremented. */
static void Sub_155630(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int16_t lo = (int16_t)rd16(m, 0x001556ECu);        /* 0xFF80 */
    int16_t hi = (int16_t)rd16(m, 0x001556EEu);        /* 0x0168 */

    /* 0x155630 move.w $da(a4),d0 ; 0x155634 move.w $dc(a4),d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00DAu));
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00DCu));
    /* 0x155638 / 0x15563C sub.w $1bc6(a5),d0 / d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x1BC6u)));

    /* 0x155640 moveq #0,d3 ; 0x155642 move.w $376a(a5),d1 */
    r->d[3] = 0u;
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x376Au));
    /* 0x155646 btst.b #1,d1 -> d3 = $376c(a5) */
    if ((r->d[1] & 0x0002u) != 0u)
        r->d[3] = set_word(r->d[3], rd16(m, a5 + 0x376Cu));
    /* 0x155652 btst.b #2,d1 -> d3 += $376e(a5) */
    if ((r->d[1] & 0x0004u) != 0u)
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 + 0x376Eu)));
    /* 0x15565E btst.b #3,d1 -> d3 += $3770(a5) */
    if ((r->d[1] & 0x0008u) != 0u)
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 + 0x3770u)));

    /* 0x15566A / 0x15566C add.w d3,d0 / d2 ; 0x15566E subq.w #2,d0 ; 0x155670 addq.w #4,d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[3]));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3]));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 2u));
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 4u));

    /* 0x155672 lea.l $4a68(a5),a0 */
    r->a[0] = a5 + 0x4A68u;

    /* 0x155676 cmp2.w {0xFF80,0x168},d0 ; bcc 0x15568E -> clamp to the window */
    if (!((int16_t)(uint16_t)r->d[0] >= lo && (int16_t)(uint16_t)r->d[0] <= hi))
        r->d[0] = set_word(r->d[0], ((int16_t)(uint16_t)r->d[0] > lo)
                                       ? (uint16_t)hi : (uint16_t)lo);
    /* 0x15568E cmp2.w {0xFF80,0x168},d2 ; bcc 0x1556A6 -> clamp to the window */
    if (!((int16_t)(uint16_t)r->d[2] >= lo && (int16_t)(uint16_t)r->d[2] <= hi))
        r->d[2] = set_word(r->d[2], ((int16_t)(uint16_t)r->d[2] > lo)
                                       ? (uint16_t)hi : (uint16_t)lo);

    /* 0x1556A6 movem.l d0/d2,-(a7) : D2 lands at the lowest address */
    push_long(m, r, r->d[0]);
    push_long(m, r, r->d[2]);
    /* 0x1556AA move.w #$bbbb,-(a7) ; 0x1556AE move.w d2,-(a7) */
    push_word(m, r, 0xBBBBu);
    push_word(m, r, (uint16_t)r->d[2]);
    /* 0x1556B0 move.w d0,-(a7) ; 0x1556B2 move.l a0,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, r->a[0]);
    /* 0x1556B4 jsr $1503c6 : fill A5+0x4A68[d0..d2] with 0xBBBB */
    push_long(m, r, 0x001556BAu);
    Ea_1503C6(m, r);
    /* 0x1556BA lea.l $a(a7),a7 ; 0x1556BE movem.l (a7)+,d0/d2 */
    r->a[7] += 10u;
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    /* 0x1556C2 cmpi.w #$bbbb,(a0,d0.w*2) ; bne.w 0x1556e4 */
    if (rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)) == 0xBBBBu) {
        /* 0x1556CC move.w #$bbbb,-(a7) ; 0x1556D0 move.w d2,-(a7) */
        push_word(m, r, 0xBBBBu);
        push_word(m, r, (uint16_t)r->d[2]);
        /* 0x1556D2 move.w d0,-(a7) ; 0x1556D4 pea.l $626200.l */
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x00626200u);
        /* 0x1556DA jsr $150df0 : clear the gfx row at 0x626200 */
        push_long(m, r, 0x001556E0u);
        Ea_150DF0(m, r);
        /* 0x1556E0 lea.l $a(a7),a7 */
        r->a[7] += 10u;
    }

    /* 0x1556E4 subi.w #1,$3792(a5) */
    wr16(m, a5 + 0x3792u, (uint16_t)(rd16(m, a5 + 0x3792u) - 1u));

    /* 0x1556EA rts */
    r->a[7] += 4u;
}

int Ea_155406(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x155406 tst.w $3790(a5) ; 0x15540A beq.w 0x15543A */
    if (rd16(m, a5 + 0x3790u) == 0u)
        goto L_15543A;

    /* 0x15540E bsr.w $1556f0 */
    push_long(m, r, 0x00155412u);
    Ea_1556F0(m, r);
    /* 0x155412 move.l #$1553a2,$1c(a4) */
    wr32(m, a4 + 0x1Cu, 0x001553A2u);
    /* 0x15541A lea.l $34(a4),a0 ; 0x15541E move.l a0,$20(a4) */
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    /* 0x155422 clr.w $44(a4) ; 0x155426 move.l #$3b96,$c(a4) */
    wr16(m, a4 + 0x44u, 0u);
    wr32(m, a4 + 0x0Cu, 0x00003B96u);
    /* 0x15542E move.w #$1,$44(a4) */
    wr16(m, a4 + 0x44u, 1u);
    /* 0x155434 jmp $3b96.l : clr.l (A4) and return to the caller */
    return Ea_003B96(m, r);

L_15543A:
    /* 0x15543A move.w $da(a4),d0 ; 0x15543E sub.w $1bc6(a5),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00DAu));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)));
    /* 0x155442 tst.w d0 ; 0x155444 blt.w 0x15545E */
    if ((int16_t)(uint16_t)r->d[0] < 0)
        goto L_15545E;
    /* 0x155448 / 0x15544C the same difference again */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00DAu));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)));
    /* 0x155450 cmpi.w #$e8,d0 ; 0x155454 bge.w 0x15545E */
    if ((int16_t)(uint16_t)r->d[0] >= 0x00E8)
        goto L_15545E;
    /* 0x155458 jmp $3aac.l : shared box/sprite update, it returns to the caller */
    return Ea_003AAC(m, r);

L_15545E:
    /* 0x15545E bsr.w $155630 */
    push_long(m, r, 0x00155462u);
    Sub_155630(m, r);
    /* 0x155462 jmp $3b96.l : clr.l (A4) and return to the caller */
    return Ea_003B96(m, r);
}
