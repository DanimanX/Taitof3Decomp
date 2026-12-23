/* ROM 0x055606: select sprite/palette table entry from 0x05566C by A0+0x56/D0/A0+0x60/A0+0x0C and write to A5+0x6342..0x6346. */
#include "kk_auto.h"

int Kk_055606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a5 = r->a[5];
    int16_t idx = (int16_t)rd16(m, a0 + 0x56u);                  /* 0x055608 move.w $56(a0),d1 */
    int32_t d1 = (int32_t)idx * 16;                                /* 0x05560C muls.w #$10,d1 */
    uint32_t a1 = 0x0005566Cu + (uint32_t)(int32_t)(int16_t)d1;    /* 0x055610 lea.l $5566c(pc,d1.w),a1 */
    uint8_t d4b = 0u;                                              /* 0x055606 clr.b d4 */
    uint8_t b0, b1;
    int16_t diff;

    if ((uint8_t)r->d[0] != 0u) {                                  /* 0x055614..0x055616 tst.b d0 ; beq.w $5561c */
        a1 += 2u;                                                  /* 0x05561A addq.w #$2,a1 */
    }
    if ((int16_t)rd16(m, a0 + 0x60u) < 0) {                        /* 0x05561C..0x055620 tst.w $60(a0) ; bpl.w $55626 */
        a1 += 8u;                                                  /* 0x055624 addq.w #$8,a1 */
    }
    if ((rd8(m, a0 + 0x0Cu) & 1u) != 0u) {                         /* 0x055626..0x05562C btst.b #$0,$c(a0) ; beq.w $55632 */
        a1 += 4u;                                                  /* 0x055630 addq.w #$4,a1 */
    }
    d4b = 0u;                                                      /* 0x055632 clr.b d4 */

    b0 = rd8(m, a1);                                               /* 0x055634 move.b (a1),d2 */
    b1 = rd8(m, a1 + 1u);                                          /* 0x055652 move.b $1(a1),d3 */
    diff = (int16_t)((uint16_t)b0 - rd16(m, a5 + 0x633Au));        /* 0x055636..0x05563A andi.w #$ff,d2 ; sub.w $633a(a5),d2 */
    if (diff < 0) {                                                /* 0x05563E bpl.w $55644 */
        diff = (int16_t)(-diff);                                   /* 0x055642 neg.w d2 */
    }
    if (diff >= 0x0080) {                                          /* 0x055644..0x055648 cmpi.w #$80,d2 ; blt.w $55650 */
        d4b = 0xFFu;                                               /* 0x05564C move.b #$ff,d4 */
    }

    wr16(m, a5 + 0x6342u, (uint16_t)b0);                           /* 0x055650 move.b (a1),d2 ; 0x055656 andi.w #$ff,d2 ; 0x05565E move.w d2,$6342(a5) */
    wr16(m, a5 + 0x6344u, (uint16_t)b1);                           /* 0x05565A andi.w #$ff,d3 ; 0x055662 move.w d3,$6344(a5) */
    wr8(m, a5 + 0x6346u, d4b);                                     /* 0x055666 move.b d4,$6346(a5) */

    r->d[1] = (uint32_t)d1;
    r->d[2] = set_word(r->d[2], (uint16_t)b0);
    r->d[3] = set_word(r->d[3], (uint16_t)b1);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x05566A rts */
    return 0;
}
