/* ROM 0x004C4C: scan the two object lists at A5-0x736 and A5+0x1A6 (counts at
 * A5-0x73A and A5+0x1A2) and, over the visible objects, return in D1 the
 * smallest |A1+0xC - (A4+0x4A)| and in D0 the last visible object's A1+0x12;
 * D2 accumulates the number of scanned entries. Saves/restores D3-D5. */
#include "ea_auto.h"

/* 0x004C88: accumulate D5+1 into D2 and walk D5+1 object pointers from A0.
 * A1+0x1D non-zero skips an object; D1 keeps the minimum |A1+0xC - A4+0x4A|. */
static void h_004C88(const f3mem_t *m, uint32_t a4,
                     uint32_t *a0p, uint32_t *a1p,
                     uint32_t *d0p, uint32_t *d1p, uint32_t *d2p, uint32_t *d3p,
                     uint16_t count)
{
    uint32_t a0 = *a0p, a1 = *a1p;
    uint32_t d0 = *d0p, d1 = *d1p, d2 = *d2p, d3 = *d3p;
    uint32_t i, n = (uint32_t)count + 1u;
    int32_t diff;

    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + count)); /* 0x004C88 add.w d5,d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));    /* 0x004C8A addq.w #1,d2 */

    for (i = 0; i < n; ++i) {
        a1 = rd32(m, a0);                          /* 0x004C8C movea.l (a0)+,a1 */
        a0 += 4u;
        if (rd8(m, a1 + 0x001Du) != 0u)            /* 0x004C8E tst.b $1d(a1) */
            continue;                              /* 0x004C92 bne */
        d3 = set_word(d3, rd16(m, a1 + 0x000Cu));  /* 0x004C94 move.w $c(a1),d3 */
        d0 = set_word(d0, rd16(m, a1 + 0x0012u));  /* 0x004C98 move.w $12(a1),d0 */
        diff = (int32_t)(int16_t)(uint16_t)d3
             - (int32_t)(int16_t)rd16(m, a4 + 0x004Au); /* 0x004C9C sub.w $4a(a4),d3 */
        d3 = set_word(d3, (uint16_t)diff);
        if (diff <= 0) {                           /* 0x004CA0 bgt */
            d3 = set_word(d3, (uint16_t)(0u - (uint16_t)d3)); /* 0x004CA2 neg.w d3 */
            if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d3) { /* 0x004CA4 cmp/ble */
                d1 = set_word(d1, (uint16_t)d3);   /* 0x004CA8 move.w d3,d1 */
            }
        }
    }

    *a0p = a0; *a1p = a1;
    *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3;
}

int Ea_004C4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint16_t cnt;

    r->a[7] -= 12u;                                /* 0x004C4C movem.l d3-d5,-(a7) */
    wr32(m, r->a[7] + 0u, d3);
    wr32(m, r->a[7] + 4u, d4);
    wr32(m, r->a[7] + 8u, d5);

    d0 = set_word(d0, 0u);                         /* 0x004C50 clr.w d0 */
    d1 = set_word(d1, 0x7FFFu);                    /* 0x004C52 move.w #$7fff,d1 */
    d2 = set_word(d2, 0u);                         /* 0x004C56 clr.w d2 */

    cnt = rd16(m, a5 - 0x073Au);                   /* 0x004C58 move.w -$73a(a5),d5 */
    if ((int16_t)cnt >= 0) {                       /* 0x004C5C blt */
        a0 = a5 - 0x0736u;                         /* 0x004C5E lea.l -$736(a5),a0 */
        h_004C88(m, a4, &a0, &a1, &d0, &d1, &d2, &d3, cnt); /* 0x004C62 bsr */
    }

    cnt = rd16(m, a5 + 0x01A2u);                   /* 0x004C66 move.w $1a2(a5),d5 */
    if ((int16_t)cnt >= 0) {                       /* 0x004C6A blt */
        a0 = a5 + 0x01A6u;                         /* 0x004C6C lea.l $1a6(a5),a0 */
        h_004C88(m, a4, &a0, &a1, &d0, &d1, &d2, &d3, cnt); /* 0x004C70 bsr */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = rd32(m, r->a[7] + 0u);               /* 0x004C74 movem.l (a7)+,d3-d5 */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 12u;

    r->a[7] += 4u;                                 /* 0x004C78 rts */
    return 0;
}
