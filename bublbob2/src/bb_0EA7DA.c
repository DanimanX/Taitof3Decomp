/* ROM 0x0EA7DA: "sound test" channel-level ramp. First time through it runs
 * the sound init chain (0x0F4580, 0x0EA906, 0x0EA872) and sets the done flag
 * A5-0x7E6E; then it steps the volume of channel D7 (1) toward the ROM table
 * value at 0x0EA98C indexed by bits 2-3 of A5-0x7918, clamps it to 0..0x7F,
 * redraws the level field (0x0EA8AE) and, when neither sound-status bit is
 * clear and the selected command type is < 2, queues the channel levels
 * (0x0EA872).
 * Fix: the d16 in `$8180(a5,d7.w*2)` is SIGNED, so D6/index 1 read and wrote
 * 0x410182 instead of the channel level at A5-0x7E80+2 -> D6 came out 0; and
 * Bb_0EA8AE returns without its rts pop, so its push is cancelled here. */
#include "bb_auto.h"

/* ROM 0x0EC888: Z flag = both bit 4 and bit 7 of A5-0x791A are clear.
 * Saves and restores D0/D1, so only the condition code matters. */
static int h_0EC888(const f3mem_t *m, uint32_t a5)
{
    return (rd8(m, a5 - 0x791Au) & 0x90u) == 0u; /* 0x0EC88C-0x0EC8A0 */
}

int Bb_0EA7DA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d6;

    if (rd8(m, a5 - 0x7E6Eu) == 0u) {          /* 0x0EA7DA tst.b -$7e6e(a5) ; bne */
        push_long(m, r, 0x0EA7E6u);            /* 0x0EA7E0 jsr 0x0F4580 */
        Bb_0F4580(m, r);
        push_long(m, r, 0x0EA7EAu);            /* 0x0EA7E6 bsr 0x0EA906 */
        Bb_0EA906(m, r);
        push_long(m, r, 0x0EA7EEu);            /* 0x0EA7EA bsr 0x0EA872 */
        Bb_0EA872(m, r);
    }
    wr8(m, a5 - 0x7E6Eu, 0xFFu);               /* 0x0EA7EE st.b -$7e6e(a5) */
    r->d[7] = 1u;                              /* 0x0EA7F2 moveq #1,d7 */
    /* 0x0EA7F4 bra.w 0x0EA822 (shared tail of 0x0EA81C) */
    d0 = (uint16_t)(rd8(m, a5 - 0x7918u) >> 2); /* 0x0EA822 move.b -$7918(a5),d0 */
    d0 &= 3u;                                  /* 0x0EA826-0x0EA828 lsr.b #2 ; andi.w #3 */
    d0 = (uint16_t)(uint8_t)rd8(m, 0x0EA98Cu + d0); /* 0x0EA82C move.b 0x15e(PC,D0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = (uint16_t)(int16_t)(int8_t)d0;        /* 0x0EA832 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = a5 - 0x7E80u + (uint32_t)((int32_t)(int16_t)r->d[7] * 2); /* 0x0EA834 */
    d6 = rd16(m, a0);                          /* 0x0EA834 move.w (d16,a5,d7.w*2),d6 */
    d6 = (uint16_t)(d6 + d0);                  /* 0x0EA83A add.w d0,d6 */
    if (d6 & 0x8000u)                          /* 0x0EA83C bpl */
        d6 = 0u;                               /* 0x0EA83E clr.w d6 */
    if ((int16_t)d6 > 0x7F)                    /* 0x0EA840-0x0EA844 cmpi.w #$7f,d6 ; ble */
        d6 = 0x7Fu;                            /* 0x0EA846 move.w #$7f,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    wr16(m, a0, d6);                           /* 0x0EA84A move.w d6,$8180(a5,d7.w*2) */
    push_long(m, r, 0x0EA854u);                /* 0x0EA850 bsr 0x0EA8AE */
    Bb_0EA8AE(m, r);
    push_long(m, r, 0x0EA858u);                 /* 0x0EA854 bsr.w $ec888 */
    const int z888 = h_0EC888(m, a5);
    r->a[7] += 4u;                              /* 0x0EC8A2 rts */
    if (z888)                                    /* 0x0EA858 beq */
        goto ret;
    d0 = rd16(m, a5 - 0x7E82u);                /* 0x0EA85A move.w -$7e82(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = rd32(m, a5 - 0x7348u);                /* 0x0EA85E movea.l -$7348(a5),a0 */
    r->a[0] = a0;
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0EA862 */
    r->a[0] = a0;
    if ((int8_t)rd8(m, a0) < 2) {              /* 0x0EA866-0x0EA86A cmpi.b #2,(a0) ; bge */
        push_long(m, r, 0x0EA870u);            /* 0x0EA86C bsr 0x0EA872 */
        Bb_0EA872(m, r);
    }
ret:
    r->a[7] += 4u;                             /* 0x0EA870 rts */
    return 0;
}
