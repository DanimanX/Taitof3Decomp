/* ROM 0x0EA810: thunk entry for sound channel D7 = 6 of 0x0EA822: refresh that channel's level from the sound
 * "volume" selector, redraw that level on the debug text line, and re-queue the
 * selected sound's channel levels when it is still waiting for its command.
 *
 *   0EA810  moveq #6,D7 ; bra.w 0EA822
 *   0EA822  D0.b = byte (A5-0x7918) ; lsr.b #2 ; andi.w #$3        (0..3)
 *   0EA82C  D0.b = (s8)byte [0EA98C + D0.w]  (table 00 FF 01 00) ; ext.w
 *   0EA834  D6 = word (A5-0x7E80, D7.w*2 = A5-0x7E80+2*6 = 0x40018C)
 *   0EA83A  D6 += D0 ; if D6 < 0 -> 0 ; if D6 > 0x7F -> 0x7F ; store back
 *   0EA850  bsr.w 0EA8AE   ; Line-A $A00D/$A00E text cursor, see Bb_0EA8AE
 *   0EA854  bsr.w 0EC888   ; Z clear unless bit 4 AND bit 7 of A5-0x791A set
 *   0EA858  beq.b 0EA870
 *   0EA85A  D0 = word (A5-0x7E82) ; A0 = ((long *)(A5-0x7348))[D0.w]
 *   0EA866  if (s8)(A0) < 2 -> bsr.w 0EA872
 *   0EA870  rts
 *
 * Channel D7 = 6 -> the two d16(A5,D7.w*2) operands are assembled as 0x8180 but a d16 index
 * displacement is SIGNED, so they address A5-0x7E80+2*D7 (the eight channel
 * levels at 0x400182..0x400190), not A5+0x8180. */
/* Fixed: SP - the pushed return addresses of the 0x0EA8AE and 0x0EC888 calls are popped. */
#include "bb_auto.h"
/* ROM 0x0EC888: Z flag = (bit 4 and bit 7 of byte A5-0x791A are both set).
 * btst #4 / sne d0, btst #7 / sne d1, or.b d0,d1, tst.b d1; the movem.l keeps
 * D0 and D1 unchanged, so only the flag survives.  Returns "Z is clear". */
static int h_0EC888(const f3mem_t *m, f3regs_t *r)
{
    const uint8_t v = rd8(m, r->a[5] - 0x791Au);

    /* 0x0EC888 movem.l d0-d1,-(a7) ; 0x0EC8A0 movem.l (a7)+ : D0/D1 restored */
    return ((v & 0x10u) == 0u) || ((v & 0x80u) == 0u); /* 0x0EC88C..0x0EC89E */
}

int Bb_0EA810(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp0;
    uint16_t d6;
    int z;

    r->d[7] = 6u;                               /* 0x0EA810 moveq #$6,d7 */
    /* 0x0EA81E bra.w $ea822 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7918u); /* 0x0EA822 move.b -$7918(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
        | (uint32_t)((r->d[0] & 0xFFu) >> 2);   /* 0x0EA826 lsr.b #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x3u); /* 0x0EA828 andi.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
        | rd8(m, 0x0EA98Cu + (r->d[0] & 0xFFFFu)); /* 0x0EA82C move.b $15e(a16,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
        | (uint32_t)(uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu); /* 0x0EA832 ext.w d0 */
    d6 = rd16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u); /* 0x0EA834 move.w $8180(a5,d7.w*2),d6 */
    d6 = (uint16_t)(d6 + (uint16_t)r->d[0]);    /* 0x0EA83A add.w d0,d6 */
    if ((d6 & 0x8000u) != 0u)                    /* 0x0EA83C bpl.b $ea840 */
        d6 = 0u;                                /* 0x0EA83E clr.w d6 */
    if ((int16_t)d6 > 0x7F)                      /* 0x0EA840 cmpi.w #$7f,d6 ; 0x0EA844 ble */
        d6 = 0x7Fu;                             /* 0x0EA846 move.w #$7f,d6 */
    wr16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u, d6); /* 0x0EA84A move.w d6,$8180(a5,d7.w*2) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    sp0 = r->a[7];
    push_long(m, r, 0x0EA854u);                 /* 0x0EA850 bsr.w $ea8ae */
    if (Bb_0EA8AE(m, r) < 0)                /* 0x0EA8B0 bsr.w $ea8ae (accepted) */
        return -1;
    /* Fixed: the callee's rts pops the return address pushed above, so SP is
     * back at sp0. (The src copy of Bb_0EA8AE forgets its own rts +4; assigning
     * sp0 is exact either way.) */
    r->a[7] = sp0;
    push_long(m, r, 0x0EA858u);                 /* 0x0EA854 bsr.w $ec888 */
    z = h_0EC888(m, r);                         /* 0x0EA858 beq.b $ea870 */
    r->a[7] += 4u;                              /* Fixed: the 0x0EC888 rts pops the
                                                 * pushed return address (the model
                                                 * for it is inlined here) */
    if (z) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA85A move.w -$7e82(a5),d0 */
        r->a[0] = rd32(m, a5 - 0x7348u);        /* 0x0EA85E movea.l -$7348(a5),a0 */
        r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4)); /* 0x0EA862 */
        if ((int8_t)rd8(m, r->a[0]) < 2) {      /* 0x0EA866 cmpi.b #$2,(a0) ; 0x0EA86A bge */
            push_long(m, r, 0x0EA870u);         /* 0x0EA86C bsr.w $ea872 */
            if (Bb_0EA872(m, r) < 0)
                return -1;
        }
    }
    r->a[7] += 4u;                              /* 0x0EA870 rts */
    return 0;
}
