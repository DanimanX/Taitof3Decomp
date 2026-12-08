/* ROM 0x06B8DA: hit test of the slot at A3 against the chain of boxes selected
 * by the slot state (word table 0x06A71C, long pointer table 0x06A770).  Each
 * box is either added to the slot position (odd D0) or mirrored around it (even
 * D0); every candidate goes through the 0x025676 box scan and the chain stops on
 * the first hit (D0 = hit word, D1 = hit index) or when the count in (A6) is
 * reached (D0 = 0).  All of D1-D7/A0-A2/A6 are saved on the stack and restored. */
#include "gl_auto.h"

/* ROM 0x025676: push the continuation and tail-call 0x025930 after 0x0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                         /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                             /* 0x02567A bra.w $25930 */
}

int Gl_06B8DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0];
    uint32_t d1 = 0u, d2, d3, d4, d5, d6, d7;
    uint32_t a2, a6;
    uint32_t frame = sp - 44u;                          /* 0x06B8DA movem.l d1-d7/a0-a2/a6,-(a7) */
    uint32_t temp = sp - 60u;                           /* 0x06B902 movem.l d2-d5,-(a7) */
    int odd;

    /* 0x06B8DA: the 11 saved longs, lowest register at the lowest address. */
    wr32(m, frame + 0u, r->d[1]);
    wr32(m, frame + 4u, r->d[2]);
    wr32(m, frame + 8u, r->d[3]);
    wr32(m, frame + 12u, r->d[4]);
    wr32(m, frame + 16u, r->d[5]);
    wr32(m, frame + 20u, r->d[6]);
    wr32(m, frame + 24u, r->d[7]);
    wr32(m, frame + 28u, r->a[0]);
    wr32(m, frame + 32u, r->a[1]);
    wr32(m, frame + 36u, r->a[2]);
    wr32(m, frame + 40u, r->a[6]);
    r->a[7] = temp;

    d6 = (r->d[6] & 0xFFFF0000u) | (d0 & 0xFFFFu);      /* 0x06B8DE move.w d0,d6 */
    d1 = (uint32_t)rd16(m, a3);                         /* 0x06B8E0 move.w (a3),d1 */
    d1 = (d1 - 1u) & 0xFFFFu;                           /* 0x06B8E2 subq.w #$1,d1 */
    /* 0x06B8E4 move.w (d16,PC,D1.w*2),d1 : word table at 0x06A71C */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x06A71Cu + (uint32_t)(int32_t)(int16_t)d1 * 2u);
    /* 0x06B8EA movea.l (d16,PC,D1.w*4),a2 : long table at 0x06A770 */
    a2 = rd32(m, 0x06A770u + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu) * 4u);
    a6 = a2;                                            /* 0x06B8F0 movea.l a2,a6 */
    d7 = 0u;                                            /* 0x06B8F2 moveq #$0,d7 */
    a2 += 4u;                                           /* 0x06B8F4 addq.w #$4,a2 */

    /* 0x06B902 movem.l d2-d5,-(a7): D3 known to equal D2 and D5 to equal D4 there */
    wr32(m, temp + 0u, rd32(m, a3 + 8u));
    wr32(m, temp + 4u, rd32(m, a3 + 8u));
    wr32(m, temp + 8u, rd32(m, a3 + 0xCu));
    wr32(m, temp + 12u, rd32(m, a3 + 0xCu));

    for (;;) {
        /* 0x06B906 movem.l (a7),d2-d5 reloads the saved A3 position every pass */
        d0 = rd32(m, a3 + 8u);                          /* 0x06B8F6 move.l $8(a3),d2 */
        d4 = rd32(m, a3 + 0xCu);                        /* 0x06B8FA move.l $c(a3),d4 */
        d2 = d0;
        d3 = d0;                                        /* 0x06B8FE move.l d2,d3 */
        d5 = d4;                                        /* 0x06B900 move.l d4,d5 */

        odd = (int)(d6 & 1u);                           /* 0x06B90A btst.b #$0,d6 */
        if ((d7 & 0xFFFFu) != 0u || rd16(m, a3 + 0x22u) == 0u) { /* 0x06B910..0x06B918 / 0x06B93E..0x06B946 */
            if (odd) {                                  /* 0x06B91A.. */
                d2 += rd32(m, a2 + 0u);
                d4 += rd32(m, a2 + 4u);
                d3 += rd32(m, a2 + 8u);
                d5 += rd32(m, a2 + 0xCu);
            } else {                                    /* 0x06B948.. */
                d3 -= rd32(m, a2 + 0u);
                d4 += rd32(m, a2 + 4u);
                d2 -= rd32(m, a2 + 8u);
                d5 += rd32(m, a2 + 0xCu);
            }
            r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
            r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
            r->a[2] = a2; r->a[3] = a3; r->a[6] = a6;
            push_long(m, r, odd ? 0x06B92Eu : 0x06B95Cu); /* 0x06B928/0x06B956 jsr $25676.l */
            if (sub_25676(m, r) < 0)
                return -1;
            d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2]; d3 = r->d[3];
            d4 = r->d[4]; d5 = r->d[5]; d6 = r->d[6]; d7 = r->d[7];
            a2 = r->a[2]; a3 = r->a[3]; a6 = r->a[6];
            r->a[7] = temp;
            if ((d1 & 0xFFFFu) != 0u)                   /* 0x06B92E/0x06B95E tst.w d1 ; bne */
                goto l_06B96C;
        }
        /* 0x06B932 / 0x06B960 cmp.w (a6),d7 ; beq */
        if (rd16(m, a6) == (uint16_t)(d7 & 0xFFFFu))
            goto l_06B97A;
        a2 += 0x10u;                                    /* 0x06B936/0x06B964 adda.w #$10,a2 */
        d7 = (d7 & 0xFFFF0000u) | (((d7 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x06B93A/0x06B968 */
    }

l_06B96C:
    d0 = (r->d[0] & 0xFFFF0000u) | (d1 & 0xFFFFu);      /* 0x06B96C move.w d1,d0 */
    /* 0x06B96E movem.l (a7)+,d2-d5 ; 0x06B972 movem.l (a7)+,d1-d7/a0-a2/a6 */
    r->d[1] = rd32(m, frame + 0u);
    r->d[2] = rd32(m, frame + 4u);
    r->d[3] = rd32(m, frame + 8u);
    r->d[4] = rd32(m, frame + 12u);
    r->d[5] = rd32(m, frame + 16u);
    r->d[6] = rd32(m, frame + 20u);
    r->d[7] = rd32(m, frame + 24u);
    r->a[0] = rd32(m, frame + 28u);
    r->a[1] = rd32(m, frame + 32u);
    r->a[2] = rd32(m, frame + 36u);
    r->a[6] = rd32(m, frame + 40u);
    r->d[0] = d0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                  /* 0x06B976 tst.w d0 */
    return 0;                                           /* 0x06B978 rts */

l_06B97A:
    /* 0x06B97A movem.l (a7)+,d2-d5 ; 0x06B97E movem.l (a7)+,d1-d7/a0-a2/a6 */
    r->d[1] = rd32(m, frame + 0u);
    r->d[2] = rd32(m, frame + 4u);
    r->d[3] = rd32(m, frame + 8u);
    r->d[4] = rd32(m, frame + 12u);
    r->d[5] = rd32(m, frame + 16u);
    r->d[6] = rd32(m, frame + 20u);
    r->d[7] = rd32(m, frame + 24u);
    r->a[0] = rd32(m, frame + 28u);
    r->a[1] = rd32(m, frame + 32u);
    r->a[2] = rd32(m, frame + 36u);
    r->a[6] = rd32(m, frame + 40u);
    r->d[0] = 0u;                                       /* 0x06B982 moveq #$0,d0 */
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;                                           /* 0x06B984 rts */
}
