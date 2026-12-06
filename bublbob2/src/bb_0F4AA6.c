/* ROM 0x0F4AA6: continuation of the music-state block that sits behind the
 * Line-A call at 0x0F4AA0 (it starts by dropping the word that call left on
 * the stack). If the sound is not muted (-A5+0x7E62 clear, A5+0x21C set,
 * A5-0x326B != 2) and the pushed id is not 0x8B it just clears the mode byte
 * A5-0x7343; otherwise it also clears the pending-id word A5-0x32B4 and calls
 * 0x0F42E6(0). Then it calls 0x0F4624 with four copies of
 * (byte A5-0x7E52 & 0x3F). D0 keeps that value.
 * The capture's post state is taken at the rts (0x0F4AFA, not executed), so
 * the routine leaves A7 at entry SP+2. Both the short path and the
 * "muted/pending" path are captured (two runs merged: byte A5-0x7E62 set, and
 * the three tests passing); the cmpi.w #$8B branch is dead code on the short
 * path: the pushed word is always 0 and 0 != 0x8B.
 * Fix: jsr return addresses are the next instruction (0x0F4AF8, 0x0F4ADE), not
 * 0x0F4AFA / 0x0F4ADC. */
#include "bb_auto.h"

int Bb_0F4AA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], entry_sp = r->a[7];
    uint32_t d0;

    r->a[7] = entry_sp + 2u;                    /* 0x0F4AA6 addq.l #$2,a7 */
    wr8(m, a5 - 0x7343u, 0x01u);                /* 0x0F4AA8 move.b #$1,-$7343(a5) */
    if (rd8(m, a5 - 0x7E62u) != 0u)             /* 0x0F4AAE tst.b -$7e62(a5) ; bne */
        goto mute;
    if (rd8(m, a5 + 0x21Cu) == 0u)              /* 0x0F4AB4 tst.b $21c(a5) ; beq */
        goto mute;
    if (rd8(m, a5 - 0x326Bu) == 0x02u)          /* 0x0F4ABA cmpi.b #$2,-$326b(a5) */
        goto mute;
    push_word(m, r, 0x0000u);                   /* 0x0F4AC2 move.w #$0,-(a7) */
    r->a[7] += 2u;                              /* 0x0F4AC6 cmpi.w #$8b,(a7) ; 0x0F4ACA */
    goto after;                                 /* 0x0F4ACE bne.b 0x0F4AE0 (always) */
mute:
    wr16(m, a5 - 0x32B4u, 0x0000u);             /* 0x0F4AD0 move.w #$0,-$32b4(a5) */
    push_word(m, r, 0x0000u);                   /* 0x0F4AD6 move.w #$0,-(a7) */
    push_long(m, r, 0x000F4ADEu);               /* 0x0F4ADA jsr $f42e6(pc) */
    Bb_0F42E6(m, r);
    r->a[7] += 2u;                              /* 0x0F4ADE addq.l #$2,a7 */
after:
    wr8(m, a5 - 0x7343u, 0x00u);                /* 0x0F4AE0 clr.b -$7343(a5) */
    d0 = (r->d[0] & 0xFFFF0000u) | rd8(m, a5 - 0x7E52u); /* 0x0F4AE4 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x003Fu); /* 0x0F4AE8 andi.w #$3f,d0 */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);              /* 0x0F4AEC move.w d0,-(a7) */
    push_word(m, r, (uint16_t)d0);              /* 0x0F4AEE */
    push_word(m, r, (uint16_t)d0);              /* 0x0F4AF0 */
    push_word(m, r, (uint16_t)d0);              /* 0x0F4AF2 */
    push_long(m, r, 0x000F4AF8u);               /* 0x0F4AF4 jsr $f4624(pc) */
    Bb_0F4624(m, r);
    r->a[7] = entry_sp + 2u;                    /* 0x0F4AF8 addq.l #$8,a7 ; 0x0F4AFA rts */
    return 0;
}
