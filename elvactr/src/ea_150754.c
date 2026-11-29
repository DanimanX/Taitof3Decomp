/* ROM 0x150754: one frame of the background "elevator scrolling" driver.
 * Called once per frame from the object-run loop (jsr at 0x387E, after the
 * whole 0x403090 object chain has ticked).  The word at A5+0x3788 (0x40B788)
 * carries two handshake bits: bit15 must be SET and bit14 must be CLEAR, or the
 * routine falls straight through to its rts.  ROM producers of the pair:
 * 0x166FCC/0x166FF4 bfset {15:1} ("a scroll step is due"), 0x167458/0x167492
 * bfset {14:1} ("a batch is in flight") cleared again at 0x1675BA/0x1675D2;
 * 0x167596 resets the counter, 0x14F258 clears the whole word at stage init.
 *
 * The bit numbering is the one MAME implements, and a capture measured it:
 * pre word 0x0081 -> post 0x0080, so {15:1} is word mask 0x0001 and {14:1} is
 * 0x0002 (offset 15 = LSB of the big-endian word at the effective address).
 *
 *   150754  bftst (0x3788,A5){15:1} ; beq.w rts      (run only if bit15 set)
 *   15075E  bftst (0x3788,A5){14:1} ; bne.w rts      (skip while bit14 set)
 *   150768  A1 = 0x5CB8
 *   15076E  D1 = word counter ; counter++ ; D1 &= 0x1F
 *   15077A  four times: A2 = lea (d16,PC,D1.W*4) ; push #1,A1,A2 ; jsr 0xC58 ;
 *           lea 0xC(A7),A7 ; A1 += 4 (not after the last one)
 *   1507F0  bfclr (0x3788,A5){15:1} ; rts
 *
 * The four tables at ROM 0x150878/0x1508F8/0x150978/0x1509F8 are 32-longword
 * descriptor-pointer tables (0x00E81800, 0x00E01800, ... / 0x00F85800, ... /
 * 0x20..., 0x48...); only their slot ADDRESSES are handed on, as the long
 * middle field of a queue record.  The queue helper 0x000C58 stores
 * {word 1, long slot address, word 0x5CB8+4k} at 0x416000 + count*8 and bumps
 * the count at 0x417240 (flag 0x417242 = 2); once count >= 0x30 it stores
 * nothing and returns D0 = -1, which is what the fourth (or even first) call
 * of the frame then leaves in D0.
 *
 * Only Work RAM (counter word, hold word, queue at 0x416000/0x417240/0x417242,
 * the pushed stack frame) changes; A1/A2/D0/D1 are the only registers left
 * different, and D1 keeps its high word (andi.w only touches the low half). */
#include "ea_auto.h"

/* 0x000C58: append one record to the 0x30-entry queue at 0x416000.
 * Record = { word arg3, long arg1, word arg2 } at 0x416000 + count*8, then
 * flag word 0x417242 = 2 and count 0x417240++.  Returns D0 = 0, or D0 = -1
 * (queue full, nothing written) when the signed count is >= 0x30.
 * Saves/restores D1, D2, A0, A2; pushes its own 24-byte frame on the stack. */
static void ea_queue_record(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6, a0, d0, d1, d2, a2, sp;

    /* 0x000C58 ori.w #$700,sr : interrupt mask only, no architectural state */
    /* 0x000C5C link.w a6,#0 */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    a6 = r->a[6];

    /* 0x000C60 movem.l d1-d2/a0/a2,-(a7) : highest register first, so the
     * layout from SP up is D1, D2, A0, A2. */
    r->a[7] -= 16u;
    sp = r->a[7];
    wr32(m, sp + 0u, r->d[1]);
    wr32(m, sp + 4u, r->d[2]);
    wr32(m, sp + 8u, r->a[0]);
    wr32(m, sp + 12u, r->a[2]);

    a0 = rd32(m, a6 + 8u);                    /* 0x000C64 movea.l 8(A6),A0 */
    d0 = rd32(m, a6 + 12u);                   /* 0x000C68 move.l 12(A6),D0 */
    d1 = rd32(m, a6 + 16u);                   /* 0x000C6C move.l 16(A6),D1 */
    d2 = rd16(m, 0x00417240u);                /* 0x000C70 move.w $417240.l,D2 */

    if ((int16_t)d2 >= 0x30) {                /* 0x000C76/0x000C7A bge -> 0xCAC */
        d0 = 0xFFFFFFFFu;                     /* 0x000CAC moveq #$ff,D0 */
    } else {
        d2 = (uint16_t)(d2 << 3);             /* 0x000C7C lsl.w #3,D2 */
        a2 = 0x00416000u + (uint32_t)(int32_t)(int16_t)d2; /* 0x000C7E..0x000C84 */
        wr16(m, a2 + 0u, (uint16_t)(d1 & 0xFFFFu));        /* 0x000C86 move.w D1,(A2) */
        wr32(m, a2 + 2u, a0);                              /* 0x000C88 move.l A0,2(A2) */
        wr16(m, a2 + 6u, (uint16_t)(d0 & 0xFFFFu));        /* 0x000C8C move.w D0,6(A2) */
        wr16(m, 0x00417242u, 2u);                          /* 0x000C90 move.w #$2,$417242 */
        wr16(m, 0x00417240u,
             (uint16_t)(rd16(m, 0x00417240u) + 1u));       /* 0x000C98 addq.w #1,$417240 */
        d0 = 0u;                                           /* 0x000C9E moveq #0,D0 */
    }

    /* 0x000CA0 movem.l (A7)+,d1-d2/a0/a2 */
    r->d[1] = rd32(m, sp + 0u);
    r->d[2] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[2] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;

    /* 0x000CA4 unlk A6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x000CA6 andi.w #$f0ff,sr : interrupt mask only */
    r->d[0] = d0;
    r->a[7] += 4u;                            /* 0x000CAA rts pops the return PC */
}

/* One 0x15077A-style block: A2 = descriptor table slot for index D1, then
 * push #1, A1, A2 and call the queue helper; the frame is dropped again. */
static void ea_queue_block(const f3mem_t *m, f3regs_t *r, uint32_t sp,
                          uint32_t table, uint32_t ret)
{
    r->a[2] = table;                          /* 15077A lea (d16,PC,D1*4),A2 */
    push_long(m, r, 1u);                      /* 150782 move.l #$1,-(A7) */
    push_long(m, r, r->a[1]);                 /* 150788 move.l A1,-(A7) */
    push_long(m, r, r->a[2]);                 /* 15078A move.l A2,-(A7) */
    push_long(m, r, ret);                     /* jsr 0xC58 return address */
    ea_queue_record(m, r);                    /* 15078C jsr $C58.l */
    r->a[7] = sp;                             /* 150792 lea 0xC(A7),A7 */
}

int Ea_150754(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t idx;
    uint16_t hold;

    /* 0x150754 bftst (0x3788,A5){15:1} ; 0x15075A beq.w rts
     * Measured on the capture (pre word 0x0081 -> post 0x0080): offset 15 is
     * the LSB of the big-endian word at A5+0x3788, i.e. mask 0x0001. */
    hold = rd16(m, a5 + 0x3788u);
    if ((hold & 0x0001u) == 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x15075E bftst (0x3788,A5){14:1} ; 0x150764 bne.w rts  (word mask 0x0002) */
    if ((hold & 0x0002u) != 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    r->a[1] = 0x00005CB8u;                    /* 0x150768 movea.l #$5cb8,A1 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x378Au)); /* 0x15076E move.w 0x378A(A5),D1 */
    wr16(m, a5 + 0x378Au,
         (uint16_t)(rd16(m, a5 + 0x378Au) + 1u));       /* 0x150772 addq.w #1,0x378A(A5) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 0x0000001Fu); /* 0x150776 andi.w #$1f,D1 */

    /* The brief extension word 0x1520 selects D1.W as the index (bit11 = 0),
     * so the scale applies to the low WORD, sign-extended: D1 = 0x77770000 in
     * play gives offset 0, not 0xDDDC0000. */
    idx = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 4); /* byte offset */

    /* 0x15077A: lea (0xFC,PC,D1.W*4),A2 (full extension word 0x1520 at
     * 0x15077C, disp 0x00FC), so the base is 0x15077C + 0xFC = 0x150878. */
    ea_queue_block(m, r, sp, 0x00150878u + idx, 0x00150792u);
    r->a[1] += 4u;                            /* 0x150796 addq.w #4,A1 (32-bit on An) */

    /* 0x150798: 0x15079A + 0x15E = 0x1508F8 */
    ea_queue_block(m, r, sp, 0x001508F8u + idx, 0x001507B0u);
    r->a[1] += 4u;                            /* 0x1507B4 addq.w #4,A1 */

    /* 0x1507B6: 0x1507B8 + 0x1C0 = 0x150978 */
    ea_queue_block(m, r, sp, 0x00150978u + idx, 0x001507CEu);
    r->a[1] += 4u;                            /* 0x1507D2 addq.w #4,A1 */

    /* 0x1507D4: 0x1507D6 + 0x222 = 0x1509F8 */
    ea_queue_block(m, r, sp, 0x001509F8u + idx, 0x001507ECu);

    /* 0x1507F0 bfclr (0x3788,A5){15:1} : clear hold bit15, keep the rest */
    wr16(m, a5 + 0x3788u, (uint16_t)(rd16(m, a5 + 0x3788u) & ~0x0001u));

    r->a[7] = sp + 4u;                        /* 0x1507F6 rts */
    return 0;
}
