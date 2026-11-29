/* ROM 0x0BD6E0: pick a table entry from the three stack words at SP+4..SP+9
 * and overwrite those same words with the result.  arg0 = SP+4 is a row key,
 * arg1 = SP+6 and arg2 = SP+8 are column coordinates; the columns are turned
 * into indices clamped to [0, w(A5+0x99E)-1] and used to fetch two words from
 * the table at A5+0x98C, arg0 is compared against w(A5+0x998)/w(A5+0x99C) to
 * derive a bounded row count, and the table is scanned in 4-byte steps for the
 * entry whose key first reaches arg0.  The chosen key lands in SP+4 and the
 * pointer to its data block in SP+6 (both untouched when arg0 is out of
 * range: 0x8000 and 0x0BD5AE).  D0-D3 and A0-A2 are preserved.
 *
 *   0BD6E0  movem.l d0-d3/a0-a2,-(SP)
 *   0BD6E4  D0 = (arg0 - w(A5+0x998)) >> 2 ; bcc 0BD77C when D0 >=u w(A5+0x99C)
 *   0BD6F6  D2 = clamp((arg2 - w(A5+0x99A)) >> 1, 0, w(A5+0x99E)-1)
 *   0BD712  D1 = clamp((arg1 - w(A5+0x99A)) >> 1, 0, w(A5+0x99E)-1)
 *   0BD72E  A1 = l(A5+0x98C) ; D1 = w(A1+D1.w*2) ; D2 = w(A1+D2.w*2)
 *   0BD73A  D2 -= D1 ; D0 = 0x8000 ; D3 = arg0 ; A0 = 0x0BD5AE
 *   0BD74A  D1 = (-D1 - 1) * 2
 *   0BD750  per row: A2 = A1 + sext(w(A1+D1.w)) - 4 + 4, walk A2 by +4 while
 *           arg0 < signed key, then when D0 < key take the key and the block
 *           pointer A0 = A2 + sext(w(A2)) ; D1 -= 2 ; dbra D2
 *   0BD76E  SP+4 = D0 ; SP+6 = A0 ; restore ; rts
 *   0BD77C  out of range: SP+4 = 0x8000 ; SP+6 = 0x0BD5AE ; restore ; rts
 */
#include "ea_auto.h"

int Ea_0BD6E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];              /* entry SP: return address at (SP) */
    uint32_t base = sp - 28u;           /* after movem.l d0-d3/a0-a2,-(SP) */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t w;

    /* 0x0BD6E0 movem.l d0-d3/a0-a2,-(a7): the predecrement order lays D0 out
     * at the lowest address (the encoded mask 0xF0E0 is bit-reversed). */
    r->a[7] = base;
    wr32(m, base + 0u, d0);
    wr32(m, base + 4u, d1);
    wr32(m, base + 8u, d2);
    wr32(m, base + 12u, d3);
    wr32(m, base + 16u, a0);
    wr32(m, base + 20u, a1);
    wr32(m, base + 24u, a2);

    /* 0x0BD6E4..0x0BD6F2: D0 = (arg0 - w(A5+0x998)) >> 2 */
    w = (uint16_t)(rd16(m, base + 0x20u) - rd16(m, a5 + 0x0998u));  /* sub.w */
    d0 = (d0 & 0xFFFF0000u) | w;
    w = (uint16_t)((int32_t)(int16_t)w >> 2);                       /* asr.w #2 */
    d0 = (d0 & 0xFFFF0000u) | w;
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {                    /* bcc.w */
        /* 0x0BD77C: arg0 outside the table range */
        wr16(m, base + 0x20u, 0x8000u);                             /* 0x0BD77C */
        wr32(m, base + 0x22u, 0x000BD5AEu);                         /* 0x0BD782 */
    } else {
        /* 0x0BD6F6..0x0BD710: D2 = clamp((arg2 - w(A5+0x99A)) >> 1) */
        w = (uint16_t)(rd16(m, base + 0x24u) - rd16(m, a5 + 0x099Au));
        if ((int16_t)w < 0) {                       /* bpl 0x0BD704 */
            d2 = 0u;                                /* moveq #0,d2 */
        } else {
            w = (uint16_t)((int32_t)(int16_t)w >> 1);       /* asr.w #1 */
            if ((uint16_t)w >= rd16(m, a5 + 0x099Eu))       /* bcs 0x0BD712 */
                w = (uint16_t)(rd16(m, a5 + 0x099Eu) - 1u); /* clamp */
            d2 = (d2 & 0xFFFF0000u) | w;
        }

        /* 0x0BD712..0x0BD72C: D1 = clamp((arg1 - w(A5+0x99A)) >> 1) */
        w = (uint16_t)(rd16(m, base + 0x22u) - rd16(m, a5 + 0x099Au));
        if ((int16_t)w < 0) {                       /* bpl 0x0BD720 */
            d1 = 0u;                                /* moveq #0,d1 */
        } else {
            w = (uint16_t)((int32_t)(int16_t)w >> 1);       /* asr.w #1 */
            if ((uint16_t)w >= rd16(m, a5 + 0x099Eu))       /* bcs 0x0BD72E */
                w = (uint16_t)(rd16(m, a5 + 0x099Eu) - 1u);
            d1 = (d1 & 0xFFFF0000u) | w;
        }

        /* 0x0BD72E..0x0BD73A: two word fetches from the table head */
        a1 = rd32(m, a5 + 0x098Cu);
        d1 = (d1 & 0xFFFF0000u) |
             rd16(m, a1 + (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 2));
        d2 = (d2 & 0xFFFF0000u) |
             rd16(m, a1 + (uint32_t)((int32_t)(int16_t)(d2 & 0xFFFFu) * 2));
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - d1);  /* sub.w d1,d2 */

        /* 0x0BD73C..0x0BD74E */
        d0 = (d0 & 0xFFFF0000u) | 0x8000u;                    /* move.w #$8000 */
        d3 = (d3 & 0xFFFF0000u) | rd16(m, base + 0x20u);      /* arg0 */
        a0 = 0x000BD5AEu;                                     /* default block */
        w = (uint16_t)(0u - (d1 & 0xFFFFu));                  /* neg.w d1 */
        w = (uint16_t)(w - 1u);                               /* subq.w #1,d1 */
        w = (uint16_t)(w + w);                                /* add.w d1,d1 */
        d1 = (d1 & 0xFFFF0000u) | w;

        for (;;) {
            /* 0x0BD750: A2 = A1 + sext(w(A1 + D1.w)) */
            a2 = a1;
            a2 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu));
            a2 = (a2 & 0xFFFF0000u) | (uint16_t)(a2 - 4u); /* 0x0BD756 subq.w */
            a2 = (a2 & 0xFFFF0000u) | (uint16_t)(a2 + 4u); /* 0x0BD758 addq.w */

            /* 0x0BD75A: skip entries whose key is above arg0 */
            while ((int16_t)(d3 & 0xFFFFu) < (int16_t)rd16(m, a2))
                a2 = (a2 & 0xFFFF0000u) | (uint16_t)(a2 + 4u);

            /* 0x0BD75E: take this entry if the running key is below it */
            if ((int16_t)(d0 & 0xFFFFu) < (int16_t)rd16(m, a2)) {
                d0 = (d0 & 0xFFFF0000u) | rd16(m, a2);      /* move.w (a2)+,d0 */
                a2 = (a2 & 0xFFFF0000u) | (uint16_t)(a2 + 2u);
                a0 = a2;                                    /* lea (a2),a0 */
                a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a2); /* adda.w (a2) */
            }

            /* 0x0BD768 subq.w #2,d1 ; 0x0BD76A dbra d2 */
            d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 2u);
            w = (uint16_t)((d2 & 0xFFFFu) - 1u);
            d2 = (d2 & 0xFFFF0000u) | w;
            if (w == 0xFFFFu)
                break;
        }

        /* 0x0BD76E: results go back over the argument slots */
        wr16(m, base + 0x20u, (uint16_t)d0);
        wr32(m, base + 0x22u, a0);
    }

    /* 0x0BD776 movem.l (a7)+,d0-d3/a0-a2: D0 first, lowest address */
    r->d[0] = rd32(m, base + 0u);
    r->d[1] = rd32(m, base + 4u);
    r->d[2] = rd32(m, base + 8u);
    r->d[3] = rd32(m, base + 12u);
    r->a[0] = rd32(m, base + 16u);
    r->a[1] = rd32(m, base + 20u);
    r->a[2] = rd32(m, base + 24u);
    r->a[7] = sp + 4u;                  /* 0x0BD77A / 0x0BD78E rts */
    return 0;
}
