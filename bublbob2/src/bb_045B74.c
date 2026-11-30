/* ROM 0x045B74: music request service. A pending stop/fade number at
 * A5+0x20C4 is sent through 0x0F44B6 and cleared (state A5+0x21DC = 3,
 * A5+0x21DD = 1 while another tune is queued at A5+0x20C8). Otherwise a
 * queued tune (A5+0x20C8) becomes current and is played through 0x0F42E6
 * (sound gate: attract demo with sound off only lets 0x8B through), with
 * the jingle 0xB2 after tune 0x94 and 0xB3 when it is the stage tune
 * A5+0x1E6. */
#include "bb_auto.h"

/* the inlined "play" sequence: when the gate is closed the number is still
 * pushed and popped (move.w n,-(a7) ; cmpi.w #$8b,(a7) ; adda.w #2,a7) */
static void play(const f3mem_t *m, f3regs_t *r, uint16_t n, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) == 0u && rd8(m, a5 + 0x21Cu) != 0u && rd8(m, a5 - 0x326Bu) != 2u) {
        wr16(m, r->a[7] - 2u, n);
        if (n != 0x008Bu)
            return;
    }
    wr16(m, a5 - 0x32B4u, n);                   /* move.w n,-$32b4(a5) */
    r->a[7] -= 2u;                              /* move.w n,-(a7) */
    wr16(m, r->a[7], n);
    push_long(m, r, ret);                       /* jsr 0x0F42E6 */
    Bb_0F42E6(m, r);
    r->a[7] += 2u;                              /* addq.l #2,a7 */
}

int Bb_045B74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cur = rd16(m, a5 + 0x20C4u);

    if (cur != 0xFFFFu) {                       /* 0x045B74 ; bne 0x045C4C */
        r->a[7] -= 2u;                          /* 0x045C4C move.w $20c4(a5),-(a7) */
        wr16(m, r->a[7], cur);
        push_long(m, r, 0x00045C56u);           /* 0x045C50 jsr 0x0F44B6 */
        Bb_0F44B6(m, r);
        r->a[7] += 2u;                          /* 0x045C56 */
        wr16(m, a5 + 0x20C4u, 0xFFFFu);         /* 0x045C58 */
        wr8(m, a5 + 0x21DCu, 3u);               /* 0x045C5E */
        wr8(m, a5 + 0x21DDu, rd16(m, a5 + 0x20C8u) == 0xFFFFu ? 0u : 1u); /* 0x045C64-0x045C74 */
        goto out;
    }
    if (rd16(m, a5 + 0x20C8u) == 0xFFFFu)       /* 0x045B7E ; 0x045B86 rts */
        goto out;
    wr16(m, a5 + 0x20C4u, rd16(m, a5 + 0x20C8u)); /* 0x045B88 */
    play(m, r, rd16(m, a5 + 0x20C4u), 0x00045BC0u); /* 0x045B8E-0x045BC0 */
    wr8(m, a5 + 0x21DCu, 3u);                   /* 0x045BC2 */
    wr8(m, a5 + 0x21DDu, 0u);                   /* 0x045BC8 */
    if (rd16(m, a5 + 0x20C4u) == 0x0094u) {     /* 0x045BCE */
        play(m, r, 0x00B2u, 0x00045C08u);       /* 0x045BD6-0x045C08 */
        goto out;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x1E6u); /* 0x045C0C */
    if ((uint16_t)r->d[0] == rd16(m, a5 + 0x20C4u)) /* 0x045C10 cmp.w ; bne */
        play(m, r, 0x00B3u, 0x00045C48u);       /* 0x045C16-0x045C48 */
out:
    r->a[7] += 4u;                              /* rts */
    return 0;
}
