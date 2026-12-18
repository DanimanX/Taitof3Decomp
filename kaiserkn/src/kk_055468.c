/* ROM 0x055468: compute fighter A0 screen-relative scroll target (A5-0x7EE4, A5-0x7EEC) from character offset table 0x0554BC. */
#include "kk_auto.h"

int Kk_055468(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    uint32_t d0, a1;
    uint16_t d0w, d1w, d2w;

    d0 = (uint32_t)((int32_t)(int16_t)rd16(m, a0 + 0x56u) * 8);    /* 0x055468..0x05546C move.w $56(a0), d0 ; muls.w #$8, d0 */
    d0w = (uint16_t)d0;
    if ((int16_t)rd16(m, a0 + 0x60u) >= 0) {                       /* 0x055470..0x055474 tst.w $60(a0) ; bmi.w $5547a */
        d0w = (uint16_t)(d0w + 4u);                                /* 0x055478 addq.w #$4, d0 */
    }
    if (rd8(m, a0 + 0x0Cu) != 3u) {                                /* 0x05547A..0x055480 cmpi.b #$3, $c(a0) ; beq.w $55486 */
        d0w = (uint16_t)(d0w + 2u);                                /* 0x055484 addq.w #$2, d0 */
    }

    a1 = 0x000554BCu + (uint32_t)(int32_t)(int16_t)d0w;            /* 0x055486..0x05548A lea.l $554bc(pc), a1 ; adda.w d0, a1 */
    r->a[1] = a1;

    d1w = (uint16_t)rd8(m, a1);                                    /* 0x05548C/0x055492 move.b (a1), d1 ; andi.w #$ff, d1 */
    d2w = (uint16_t)rd8(m, a1 + 1u);                               /* 0x05548E/0x055496 move.b $1(a1), d2 ; andi.w #$ff, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    d0w = (uint16_t)(rd16(m, a0 + 4u) - rd16(m, a5 + 0x616Au));    /* 0x05549A..0x05549E move.w $4(a0), d0 ; sub.w $616a(a5), d0 */
    d0w = (uint16_t)(-(int16_t)d0w + (int16_t)d2w);                /* 0x0554A2..0x0554A4 neg.w d0 ; add.w d2, d0 */
    wr16(m, a5 - 0x7EE4u, d0w);                                    /* 0x0554A6 move.w d0, -$7ee4(a5) */

    d0w = (uint16_t)(rd16(m, a0 + 8u) - rd16(m, a5 + 0x616Eu));    /* 0x0554AA..0x0554AE move.w $8(a0), d0 ; sub.w $616e(a5), d0 */
    d0w = (uint16_t)(-(int16_t)d0w + (int16_t)d1w);                /* 0x0554B2..0x0554B4 neg.w d0 ; add.w d1, d0 */
    wr16(m, a5 - 0x7EECu, d0w);                                    /* 0x0554B6 move.w d0, -$7eec(a5) */

    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->a[7] += 4u;                                                 /* 0x0554BA rts */
    return 0;
}
