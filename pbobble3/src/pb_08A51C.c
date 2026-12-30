/* ROM 0x08A51C: sort the queued sprite entries at A5-0x1F4 via 0x08A566/0x08A574 and draw each with Pb_002A70. */
#include "pb_auto.h"

/* ROM 0x08A574: in-place quicksort of 8-byte entries at A0[D0.w .. D1.w] keyed by signed word +0. */
static int sub_08A574(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = d0;                               /* 0x08A574 move.w d0, d2 */
    uint16_t d3 = d1;                               /* 0x08A576 move.w d1, d3 */
    uint16_t d4;
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t mid = (uint16_t)((uint16_t)(d2 + d3) >> 1); /* 0x08A578..0x08A57C */

    d7 = set_word(d7, mid);
    r->d[7] = d7;
    d4 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)mid * 8u); /* 0x08A57E */

    for (;;) {
        uint32_t e2, e3;
        while ((int16_t)d4 > (int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d2 * 8u)) { /* 0x08A582..0x08A58A */
            d2++;
        }
        while ((int16_t)d4 < (int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d3 * 8u)) { /* 0x08A58C..0x08A594 */
            d3--;
        }
        if ((int16_t)d3 <= (int16_t)d2) {           /* 0x08A596..0x08A598 */
            break;
        }
        e2 = a0 + (uint32_t)(int32_t)(int16_t)d2 * 8u;
        e3 = a0 + (uint32_t)(int32_t)(int16_t)d3 * 8u;
        d6 = rd32(m, e2);                           /* 0x08A59A */
        d7 = rd32(m, e2 + 4u);                      /* 0x08A59E */
        wr32(m, e2, rd32(m, e3));                   /* 0x08A5A2 */
        wr32(m, e2 + 4u, rd32(m, e3 + 4u));         /* 0x08A5A8 */
        wr32(m, e3, d6);                            /* 0x08A5AE */
        wr32(m, e3 + 4u, d7);                       /* 0x08A5B2 */
        d2++;                                       /* 0x08A5B6 */
        d3--;                                       /* 0x08A5B8 */
    }

    d2--;                                           /* 0x08A5BC */
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[6] = d6;
    if ((int16_t)d2 > (int16_t)d0) {                /* 0x08A5BE..0x08A5C0 */
        push_long(m, r, r->d[1]);                   /* 0x08A5C2 */
        r->d[1] = set_word(r->d[1], d2);            /* 0x08A5C6 */
        push_long(m, r, 0x0008A5CAu);               /* 0x08A5C8 */
        sub_08A574(m, r);
        r->d[1] = rd32(m, r->a[7]);                 /* 0x08A5CA */
        r->a[7] += 4u;
        d1 = (uint16_t)r->d[1];
        d2 = (uint16_t)r->d[2];
        d3 = (uint16_t)r->d[3];
        d4 = (uint16_t)r->d[4];
        d6 = r->d[6];
        d7 = r->d[7];
    }

    d3++;                                           /* 0x08A5CE */
    r->d[3] = set_word(r->d[3], d3);
    if ((int16_t)d1 > (int16_t)d3) {                /* 0x08A5D0..0x08A5D2 */
        push_long(m, r, r->d[0]);                   /* 0x08A5D4 */
        r->d[0] = set_word(r->d[0], d3);            /* 0x08A5D8 */
        push_long(m, r, 0x0008A5DCu);               /* 0x08A5DA */
        sub_08A574(m, r);
        r->d[0] = rd32(m, r->a[7]);                 /* 0x08A5DC */
        r->a[7] += 4u;
        r->a[7] += 4u;                              /* 0x08A5E0 rts */
        return 0;
    }

    r->d[7] = d7;
    r->a[7] += 4u;                                  /* 0x08A5E0 rts */
    return 0;
}

/* ROM 0x08A566: set up A0/D0/D1 and fall through into quicksort 0x08A574. */
static int sub_08A566(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->a[0] = a5 - 0x01F4u;                         /* 0x08A566 lea.l -$1f4(a5), a0 */
    r->d[0] = set_word(r->d[0], 0u);                /* 0x08A56A move.w #$0, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 + 0x0A0Cu) - 1u)); /* 0x08A56E..0x08A572 */
    return sub_08A574(m, r);
}

int Pb_08A51C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    if (rd16(m, a5 + 0x0A0Cu) == 0u) {              /* 0x08A51C..0x08A520 tst.w $a0c(a5) ; beq.b */
        r->a[7] += 4u;                              /* 0x08A564 rts */
        return 0;
    }

    r->a[7] -= 36u;                                 /* 0x08A522 movem.l d0-d4/d6-d7/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[6]);
    wr32(m, r->a[7] + 24u, r->d[7]);
    wr32(m, r->a[7] + 28u, r->a[0]);
    wr32(m, r->a[7] + 32u, r->a[1]);

    push_long(m, r, 0x0008A52Au);                   /* 0x08A526 bsr.w $8a566 */
    sub_08A566(m, r);

    r->a[0] = a5 - 0x01F4u;                         /* 0x08A52A lea.l -$1f4(a5), a0 */
    cnt = (uint16_t)(rd16(m, a5 + 0x0A0Cu) - 1u);   /* 0x08A52E..0x08A532 */
    r->d[0] = set_word(r->d[0], cnt);

    do {
        uint32_t a1;
        r->a[0] += 4u;                              /* 0x08A534 addq.w #$4, a0 */
        a1 = rd32(m, r->a[0]);                      /* 0x08A536 movea.l (a0)+, a1 */
        r->a[0] += 4u;
        r->a[1] = a1;

        push_word(m, r, rd16(m, a1 + 0x0Au));       /* 0x08A538 move.w $a(a1), -(a7) */
        push_word(m, r, rd16(m, a1 + 0x0Cu));       /* 0x08A53C move.w $c(a1), -(a7) */
        push_word(m, r, rd16(m, a1 + 0x06u));       /* 0x08A540 move.w $6(a1), -(a7) */
        push_word(m, r, rd16(m, a1 + 0x04u));       /* 0x08A544 move.w $4(a1), -(a7) */
        push_word(m, r, rd16(m, a1 + 0x08u));       /* 0x08A548 move.w $8(a1), -(a7) */
        push_long(m, r, rd32(m, a1));               /* 0x08A54C move.l (a1), -(a7) */

        push_long(m, r, 0x0008A554u);               /* 0x08A54E jsr $2a70.l */
        Pb_002A70(m, r);
        r->a[7] += 0x0Eu;                           /* 0x08A554 lea.l $e(a7), a7 */

        cnt = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x08A558 dbra d0, $8a534 */
        r->d[0] = set_word(r->d[0], cnt);
    } while (cnt != 0xFFFFu);

    wr16(m, a5 + 0x0A0Cu, 0u);                      /* 0x08A55C clr.w $a0c(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A560 movem.l (a7)+, d0-d4/d6-d7/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[6] = rd32(m, r->a[7] + 20u);
    r->d[7] = rd32(m, r->a[7] + 24u);
    r->a[0] = rd32(m, r->a[7] + 28u);
    r->a[1] = rd32(m, r->a[7] + 32u);
    r->a[7] += 36u;

    r->a[7] += 4u;                                  /* 0x08A564 rts */
    return 0;
}
