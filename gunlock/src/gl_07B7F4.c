/* ROM 0x07B7F4: writes three 0x20-byte ground-effect sprites at A0 (patterns
 * 0x7600/0xCE00/0x7E00 for D5+2/+3/+0, base 0xA00 plus the colour byte
 * A4+0x47, positions from D6 and A4+0x0D) and then falls into the shared tail
 * 0x07B904. */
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

int Gl_07B7F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint16_t w;

    a0 -= 8u;                                            /* 0x07B7F4 subq.l #$8,a0 */
    wr16(m, a0, 0x7600u);                                /* 0x07B7F6 move.w #$7600,(a0) */
    a0 -= 8u;                                            /* 0x07B7FA subq.l #$8,a0 */
    w = (uint16_t)((uint16_t)r->d[5] + 2u);              /* 0x07B7FC move.w d5,d0 ; 0x07B7FE addq.w #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B800 move.w d0,(a0) */
    a0 -= 8u;                                            /* 0x07B802 subq.l #$8,a0 */
    wr16(m, a0, 0xCE00u);                                /* 0x07B804 move.w #$ce00,(a0) */
    a0 -= 8u;                                            /* 0x07B808 subq.l #$8,a0 */
    w = (uint16_t)((uint16_t)r->d[5] + 3u);              /* 0x07B80A move.w d5,d0 ; 0x07B80C addq.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B80E move.w d0,(a0) */
    a0 -= 8u;                                            /* 0x07B810 subq.l #$8,a0 */
    wr16(m, a0, 0x7E00u);                                /* 0x07B812 move.w #$7e00,(a0) */
    a0 -= 8u;                                            /* 0x07B816 subq.l #$8,a0 */
    w = (uint16_t)r->d[5];                               /* 0x07B818 move.w d5,d0 ; 0x07B81A addi.w #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B81E move.w d0,(a0) */
    a0 -= 8u;                                            /* 0x07B820 subq.l #$8,a0 */
    w = (uint16_t)(0x0A00u + rd8(m, r->a[4] + 0x47u));   /* 0x07B822 move.w #$a00,d0 ; 0x07B826 add.b $47(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, a0, w);                                      /* 0x07B82A move.w d0,(a0) */

    w = (uint16_t)((uint16_t)r->d[6] - 0x0010u);         /* 0x07B82C move.w d6,d0 ; 0x07B82E subi.w #$10,d0 */
    w &= 0x0FFFu;                                        /* 0x07B832 andi.w #$fff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    a0 -= 2u;                                            /* 0x07B836 move.w d0,-(a0) */
    wr16(m, a0, w);
    w = (uint16_t)(rd16(m, r->a[4] + 0x0Du) - 0x0010u);  /* 0x07B838 move.w $d(a4),d0 ; 0x07B83C subi.w #$10,d0 */
    w &= 0x0FFFu;                                        /* 0x07B840 andi.w #$fff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    a0 -= 2u;                                            /* 0x07B844 move.w d0,-(a0) */
    wr16(m, a0, w);
    a0 -= 2u;                                            /* 0x07B846 clr.w -(a0) */
    wr16(m, a0, 0u);
    w = (uint16_t)((uint16_t)r->d[5] + 1u);              /* 0x07B848 addq.w #$1,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    a0 -= 2u;                                            /* 0x07B84A move.w d5,-(a0) */
    wr16(m, a0, w);
    r->a[0] = a0;

    sGl_07B904(m, r);                                    /* 0x07B84C bra.w $7b904 */
    r->a[7] = sp + 4u;                                   /* 0x07B976 rts */
    return 0;
}
