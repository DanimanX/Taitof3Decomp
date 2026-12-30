/* ROM 0x099472: tile 10x8 grid of RLE block 0x027B40 into GFX RAM at 0x613000 via 0x08A73E (mode 3 = 0x08A85A). */
#include "pb_auto.h"

/* partial 0x08A73E: tile RLE block A0 across a (D3+1)x(D4+1) grid into 0x613000 (mode D0=3 -> 0x08A85A). */
static int sub_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a6_frame = r->a[7] - 4u;               /* 0x08A73E link.w a6, #$fffe */
    uint32_t d6;
    uint32_t d0, d1, d2, d3, d4, d5;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = a6_frame - 2u;

    d6 = (uint32_t)((uint16_t)rd8(m, a0 + 1u) + 1u); /* 0x08A742..0x08A748 */
    d6 <<= 16;                                      /* 0x08A74A swap d6 */
    d6 |= (uint32_t)((uint16_t)rd8(m, a0) + 1u);    /* 0x08A74C..0x08A74E */
    d6 = (d6 << 16) | (d6 >> 16);                   /* 0x08A750 swap d6 */

    if ((uint16_t)r->d[0] != 3u) {                  /* 0x08A752 jsr ([$8a760, pc, d0.w * 4]) */
        return -1;
    }

    push_long(m, r, 0x0008A758u);
    /* 0x08A85A..0x08A8A6 */
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];
    d5 = r->d[5];
    d0 = ((uint32_t)(uint16_t)d3 << 16) | (uint16_t)d1; /* 0x08A85A..0x08A860 */

    for (;;) {
        d1 = set_word(d1, (uint16_t)d0);            /* 0x08A862 move.w d0, d1 */
        d0 = (d0 << 16) | (d0 >> 16);               /* 0x08A864 swap d0 */
        d3 = set_word(d3, (uint16_t)d0);            /* 0x08A866 move.w d0, d3 */
        d0 = (d0 << 16) | (d0 >> 16);               /* 0x08A868 swap d0 */

        for (;;) {
            int rc;

            r->a[7] -= 8u;                          /* 0x08A86A movem.l d1-d2, -(a7) */
            wr32(m, r->a[7] + 0u, d1);
            wr32(m, r->a[7] + 4u, d2);

            push_word(m, r, 0u);                    /* 0x08A86E clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A870 clr.w -(a7) */
            push_word(m, r, 0u);                    /* 0x08A872 clr.w -(a7) */
            push_word(m, r, (uint16_t)d5);          /* 0x08A874 move.w d5, -(a7) */

            d1 = set_word(d1, (uint16_t)((int16_t)d1 << 2)); /* 0x08A876 asl.w #$2, d1 */
            d2 = set_word(d2, (uint16_t)((int16_t)d2 << 7)); /* 0x08A878 asl.w #$7, d2 */
            d1 = set_word(d1, (uint16_t)(d1 + d2)); /* 0x08A87A add.w d2, d1 */
            d1 = (uint32_t)(int32_t)(int16_t)d1;    /* 0x08A87C ext.l d1 */
            d1 += 0x00613000u;                      /* 0x08A87E addi.l #$613000, d1 */

            push_long(m, r, d1);                    /* 0x08A884 move.l d1, -(a7) */
            push_long(m, r, a0);                    /* 0x08A886 move.l a0, -(a7) */
            push_long(m, r, 0x0008A88Eu);           /* 0x08A888 jsr $53a0.l */
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->d[6] = d6;
            if ((rc = Pb_0053A0(m, r)) < 0) return rc;
            r->a[7] += 16u;                         /* 0x08A88E lea.l $10(a7), a7 */

            d1 = rd32(m, r->a[7] + 0u);             /* 0x08A892 movem.l (a7)+, d1-d2 */
            d2 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            d1 = set_word(d1, (uint16_t)(d1 + d6)); /* 0x08A896 add.w d6, d1 */
            d3 = set_word(d3, (uint16_t)(d3 - 1u)); /* 0x08A898 dbra d3, $8a86a */
            if ((uint16_t)d3 == 0xFFFFu)
                break;
        }

        d6 = (d6 << 16) | (d6 >> 16);               /* 0x08A89C swap d6 */
        d2 = set_word(d2, (uint16_t)(d2 + d6));     /* 0x08A89E add.w d6, d2 */
        d6 = (d6 << 16) | (d6 >> 16);               /* 0x08A8A0 swap d6 */
        d4 = set_word(d4, (uint16_t)(d4 - 1u));     /* 0x08A8A2 dbra d4, $8a862 */
        if ((uint16_t)d4 == 0xFFFFu)
            break;
    }

    r->a[7] += 4u;                                  /* 0x08A8A6 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[6] = d6;
    r->a[6] = rd32(m, a6_frame);                    /* 0x08A75A unlk a6 */
    r->a[7] = a6_frame + 4u;
    r->a[7] += 4u;                                  /* 0x08A75C rts */
    return 0;
}

int Pb_099472(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[0] = 0x00027B40u;                          /* 0x099472 lea.l $27b40.l, a0 */
    r->d[0] = 3u;                                   /* 0x099478 moveq #$3, d0 */
    r->d[1] = 0u;                                   /* 0x09947A moveq #$0, d1 */
    r->d[2] = 0u;                                   /* 0x09947C moveq #$0, d2 */
    r->d[3] = 9u;                                   /* 0x09947E moveq #$9, d3 */
    r->d[4] = 7u;                                   /* 0x099480 moveq #$7, d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);           /* 0x099482 move.w #$20, d5 */
    push_long(m, r, 0x0009948Cu);                   /* 0x099486 jsr $8a73e.l */
    if ((rc = sub_08A73E(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x09948C rts */
    return 0;
}
