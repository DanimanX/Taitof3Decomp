/* ROM 0x07B8AC: writes three 0x20-byte ground-effect sprites at A0 (patterns
 * 0x7700/0xCF00/0x7F00 for D5+0/+1/+2, base 0xB00 plus the colour byte
 * A4+0x47, positions from D6 and A4+0x0D), then falls into the shared tail at
 * 0x07B904 and returns. */
#include "gl_auto.h"

/* ROM 0x07B904: shared tail of the 0x07B79C/0x07B7F4/0x07B850/0x07B8AC
 * sprite-list builders: two more 0x20-byte blocks at (A0) and (A0)+0x20 with
 * pattern 0x0CE590 at D5, shadow patterns 0xC400/0xC600 and the vertical
 * positions from D6 and A4+0x0D. Ends with the routine's own rts. */
static void sGl_07B904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0] - 0x40u;                       /* 0x07B904 lea -$40(a0),a0 */
    uint16_t w;

    r->a[0] = a0;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x000CE590u); /* 0x07B908 move.w $ce590.l,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                      /* 0x07B90E move.w d5,(a0) */
    wr16(m, a0 + 0x20u, (uint16_t)r->d[5]);              /* 0x07B910 move.w d5,$20(a0) */
    wr16(m, a0 + 0x02u, 0u);                             /* 0x07B914 clr.w $2(a0) */
    wr16(m, a0 + 0x22u, 0u);                             /* 0x07B918 clr.w $22(a0) */

    w = (uint16_t)((uint16_t)r->d[6] - 0x0012u);         /* 0x07B91C subi.w #$12,d6 */
    w &= 0x0FFFu;                                        /* 0x07B920 andi.w #$fff,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
    wr16(m, a0 + 0x06u, w);                              /* 0x07B924 move.w d6,$6(a0) */
    w = (uint16_t)(w + 0x0014u);                         /* 0x07B928 addi.w #$14,d6 */
    w &= 0x0FFFu;                                        /* 0x07B92C andi.w #$fff,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
    wr16(m, a0 + 0x26u, w);                              /* 0x07B930 move.w d6,$26(a0) */

    w = rd16(m, r->a[4] + 0x0Du);                        /* 0x07B934 move.w $d(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, r->a[4] + 0x26u, w);                         /* 0x07B938 move.w d0,$26(a4) */
    w = (uint16_t)(w - 0x0010u);                         /* 0x07B93C subi.w #$10,d0 */
    w &= 0x0FFFu;                                        /* 0x07B940 andi.w #$fff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0 + 0x04u, w);                              /* 0x07B944 move.w d0,$4(a0) */
    wr16(m, a0 + 0x24u, w);                              /* 0x07B948 move.w d0,$24(a0) */

    w = (uint16_t)(0x0840u + rd8(m, r->a[4] + 0x47u));   /* 0x07B94C move.w #$840,d0 ; 0x07B950 add.b $47(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0 + 0x08u, w);                              /* 0x07B954 move.w d0,$8(a0) */
    w = (uint16_t)(w + 0x0200u);                         /* 0x07B958 addi.w #$200,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0 + 0x28u, w);                              /* 0x07B95C move.w d0,$28(a0) */

    w = (uint16_t)((uint16_t)r->d[5] + 2u);              /* 0x07B960 addq.w #$2,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    wr16(m, a0 + 0x10u, w);                              /* 0x07B962 move.w d5,$10(a0) */
    wr16(m, a0 + 0x30u, w);                              /* 0x07B966 move.w d5,$30(a0) */
    wr16(m, a0 + 0x18u, 0xC400u);                        /* 0x07B96A move.w #$c400,$18(a0) */
    wr16(m, a0 + 0x38u, 0xC600u);                        /* 0x07B970 move.w #$c600,$38(a0) */
}

int Gl_07B8AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t w;

    a0 -= 8u;                                            /* 0x07B8AC subq.l #$8,a0 */
    wr16(m, a0, 0x7700u);                                /* 0x07B8AE move.w #$7700,(a0) */
    a0 -= 8u;                                            /* 0x07B8B2 subq.l #$8,a0 */
    w = (uint16_t)r->d[5];                               /* 0x07B8B4 move.w d5,d0 ; 0x07B8B6 addi.w #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B8BA move.w d0,(a0) */
    a0 -= 8u;                                            /* 0x07B8BC subq.l #$8,a0 */
    wr16(m, a0, 0xCF00u);                                /* 0x07B8BE move.w #$cf00,(a0) */
    a0 -= 8u;                                            /* 0x07B8C2 subq.l #$8,a0 */
    w = (uint16_t)((uint16_t)r->d[5] + 1u);              /* 0x07B8C4 move.w d5,d0 ; 0x07B8C6 addq.w #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B8C8 move.w d0,(a0) */
    a0 -= 8u;                                            /* 0x07B8CA subq.l #$8,a0 */
    wr16(m, a0, 0x7F00u);                                /* 0x07B8CC move.w #$7f00,(a0) */
    a0 -= 8u;                                            /* 0x07B8D0 subq.l #$8,a0 */
    w = (uint16_t)((uint16_t)r->d[5] + 2u);              /* 0x07B8D2 move.w d5,d0 ; 0x07B8D4 addq.w #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B8D6 move.w d0,(a0) */
    a0 -= 8u;                                            /* 0x07B8D8 subq.l #$8,a0 */
    w = (uint16_t)(0x0B00u + rd8(m, r->a[4] + 0x47u));   /* 0x07B8DA move.w #$b00,d0 ; 0x07B8DE add.b $47(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B8E2 move.w d0,(a0) */

    w = (uint16_t)((uint16_t)r->d[6] - 0x0010u);         /* 0x07B8E4 move.w d6,d0 ; 0x07B8E6 subi.w #$10,d0 */
    w &= 0x0FFFu;                                        /* 0x07B8EA andi.w #$fff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    a0 -= 2u;                                            /* 0x07B8EE move.w d0,-(a0) */
    wr16(m, a0, w);
    w = (uint16_t)(rd16(m, r->a[4] + 0x0Du) - 0x0010u);  /* 0x07B8F0 move.w $d(a4),d0 ; 0x07B8F4 subi.w #$10,d0 */
    w &= 0x0FFFu;                                        /* 0x07B8F8 andi.w #$fff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    a0 -= 2u;                                            /* 0x07B8FC move.w d0,-(a0) */
    wr16(m, a0, w);
    a0 -= 2u;                                            /* 0x07B8FE clr.w -(a0) */
    wr16(m, a0, 0u);
    w = (uint16_t)((uint16_t)r->d[5] + 3u);              /* 0x07B900 addq.w #$3,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    a0 -= 2u;                                            /* 0x07B902 move.w d5,-(a0) */
    wr16(m, a0, w);
    r->a[0] = a0;

    sGl_07B904(m, r);                                    /* 0x07B904 */
    r->a[7] = sp + 4u;                                   /* 0x07B976 rts */
    return 0;
}
