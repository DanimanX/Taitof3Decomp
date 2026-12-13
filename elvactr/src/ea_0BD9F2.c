/* ROM 0x0BD9F2: probe the map/object world at (D0.w,D1.w) -- index the strip
 * table at A5+0x988, walk that strip's row list for the bucket covering D1.w,
 * then scan the D3+1 object pointers at 0x41B81C and keep the last box whose
 * {cmp2} bounds and edges contain the probe; returns the found key word in
 * D0.w and its record address in A0 (off-map: D0.w = 0x7FFF, A0 = 0x0BD5AE,
 * then the object scan still runs and any box below 0x7FFF wins).
 * Only D0/D1/A0 change; D2-D4/A1/A2 are restored by the movem. */
#include "ea_auto.h"

/* asr.w #n on a 16-bit word: arithmetic (sign-preserving) shift. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended to a 32-bit delta (adda.w / Dn.w*2 / disp16). */
static uint32_t sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo,hi} at ea. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BDA44..0x0BDA86 (alt == 0) and 0x0BDA96..0x0BDAD8 (alt != 0): walk the
 * object list at 0x41B81C for D3+1 entries, keeping the last record that
 * contains the probe. Both arms compare D0.w against one word of the record
 * and keep its alias as A0, but they use the record's two box slots with the
 * roles swapped. A hit replaces D0.w with the record word and A0 with the
 * record base; the second slot re-reads the D0 the first slot may have just
 * written, exactly as the ROM does. */
static void h_scan(const f3mem_t *m, int alt, uint16_t d2, uint16_t d1,
                   uint32_t *d0p, uint32_t *a0p)
{
    uint32_t d0 = *d0p, a0 = *a0p, a1, a2 = 0x41B81Cu;
    uint32_t d3 = rd16(m, 0x41B818u);      /* 0x0BDA3A / 0x0BDA8E */
    uint16_t w;

    if ((int16_t)d3 < 0)                   /* 0x0BDA40 / 0x0BDA94 bmi -> rts */
        return;
    for (;;) {
        a1 = rd32(m, a2);                  /* 0x0BDA44 / 0x0BDA96 movea.l (a2)+ */
        a2 += 4u;
        if (alt) {
            if (rd32(m, a1 + 0x24u) != 0u) {                    /* 0x0BDA98 */
                if (!outside(m, a1 + 0x24u, d2)) {              /* 0x0BDA9E */
                    w = rd16(m, a1 + 0x2Cu);
                    if ((int16_t)d0 > (int16_t)w &&             /* 0x0BDAA6 */
                        (int16_t)d1 <= (int16_t)w) {            /* 0x0BDAB0 */
                        d0 = (d0 & 0xFFFF0000u) | w;            /* 0x0BDAB2 */
                        a0 = a1 + 0x24u;                        /* 0x0BDAB6 */
                    }
                }
            }
            if (!outside(m, a1 + 0x34u, d2)) {                  /* 0x0BDABA */
                w = rd16(m, a1 + 0x3Cu);
                if ((int16_t)d0 > (int16_t)w &&                 /* 0x0BDAC2 */
                    (int16_t)d1 <= (int16_t)w) {                /* 0x0BDACC */
                    d0 = (d0 & 0xFFFF0000u) | w;                /* 0x0BDACE */
                    a0 = a1 + 0x34u;                            /* 0x0BDAD2 */
                }
            }
        } else {
            if (rd32(m, a1 + 0x24u) != 0u) {                    /* 0x0BDA46 */
                if (!outside(m, a1 + 0x2Cu, d2)) {              /* 0x0BDA4C */
                    w = rd16(m, a1 + 0x24u);
                    if ((int16_t)d0 > (int16_t)w &&             /* 0x0BDA54 */
                        (int16_t)d1 <= (int16_t)w) {            /* 0x0BDA5A */
                        d0 = (d0 & 0xFFFF0000u) | w;            /* 0x0BDA60 */
                        a0 = a1 + 0x2Cu;                        /* 0x0BDA64 */
                    }
                }
            }
            if (!outside(m, a1 + 0x3Cu, d2)) {                  /* 0x0BDA68 */
                w = rd16(m, a1 + 0x34u);
                if ((int16_t)d0 > (int16_t)w &&                 /* 0x0BDA70 */
                    (int16_t)d1 <= (int16_t)w) {                /* 0x0BDA76 */
                    d0 = (d0 & 0xFFFF0000u) | w;                /* 0x0BDA7C */
                    a0 = a1 + 0x3Cu;                            /* 0x0BDA80 */
                }
            }
        }
        if (d3 == 0u)                      /* 0x0BDA84 / 0x0BDAD6 dbra d3 */
            break;
        d3 = (d3 - 1u) & 0xFFFFu;
    }
    *d0p = d0;
    *a0p = a0;
}

int Ea_0BD9F2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];          /* entry SP: the return address */
    const uint32_t sp = sp0 - 20u;         /* 0x0BD9F2 movem.l d2-d4/a1-a2 */
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2, d3, d4, a0 = r->a[0];
    uint32_t row, ea;
    int in_map = 1;

    r->a[7] = sp;
    wr32(m, sp + 0x00u, r->d[2]);
    wr32(m, sp + 0x04u, r->d[3]);
    wr32(m, sp + 0x08u, r->d[4]);
    wr32(m, sp + 0x0Cu, r->a[1]);
    wr32(m, sp + 0x10u, r->a[2]);

    d3 = 0xFFu;                            /* 0x0BD9F6 moveq #$ff,d3 */
    d2 = (uint16_t)d0;                     /* 0x0BD9F8 move.w d0,d2 */

    /* 0x0BD9FA..0x0BDA06: row = (D1.w - A5+0x99A).w asr 1, reject if past rows */
    d4 = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    d4 = asr_w((uint16_t)d4, 1);                       /* 0x0BDA00 */
    if (d4 >= rd16(m, a5 + 0x099Eu))                    /* 0x0BDA02 bcc */
        in_map = 0;
    /* 0x0BDA08..0x0BDA14: column = (D0.w - A5+0x998).w asr 2, reject if past */
    if (in_map) {
        d4 = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
        d4 = asr_w((uint16_t)d4, 2);                   /* 0x0BDA0E */
        if (d4 >= rd16(m, a5 + 0x099Cu))                /* 0x0BDA10 bcc */
            in_map = 0;
    }

    if (in_map) {
        /* 0x0BDA16..0x0BDA24: A0 = row-list base of the strip at A5+0x988 */
        a0 = rd32(m, a5 + 0x0988u);
        row = rd16(m, a0 + sx16((uint16_t)d4) * 2u);   /* 0x0BDA1A */
        d4 = (uint16_t)(0u - row);                     /* 0x0BDA1E neg.w d4 */
        ea = a0 + sx16((uint16_t)d4) * 2u - 2u;        /* 0x0BDA20 -$2(a0,d4.w) */
        a0 += sx16(rd16(m, ea));                       /* adda.w, sign-extended */
        a0 -= 4u;                                      /* 0x0BDA24 subq.w #4,a0 */
        /* 0x0BDA26..0x0BDA2A: first bucket whose top word is >= D1.w */
        do {
            a0 += 4u;                                  /* 0x0BDA26 addq.w #4 */
        } while ((int16_t)d1 > (int16_t)rd16(m, a0));  /* 0x0BDA28 bgt */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);         /* 0x0BDA2C move.w (a0)+,d0 */
        a0 += 2u;
        a0 += sx16(rd16(m, a0));                       /* 0x0BDA2E adda.w (a0),a0 */
    } else {
        /* 0x0BD9BC..0x0BD9C6: off the map -> the sentinel record (303C 7FFF) */
        d0 = (d0 & 0xFFFF0000u) | 0x7FFFu;             /* move.w #$7fff,d0 */
        a0 = 0x000BD5AEu;                              /* movea.l #$bd5ae,a0 */
    }

    /* 0x0BDA30..0x0BDA38: A2 = the object list (set in h_scan); D3.w != 0 picks
     * the second arm (D3 is always 0xFF here, so the 0x0BDA3A arm is unreachable
     * from this entry but is kept register-faithful). */
    if ((uint16_t)d3 != 0u)                            /* 0x0BDA36 bne $bda8e */
        h_scan(m, 1, (uint16_t)d2, (uint16_t)d1, &d0, &a0);
    else
        h_scan(m, 0, (uint16_t)d2, (uint16_t)d1, &d0, &a0);

    /* 0x0BDA88 / 0x0BDADA: movem.l (a7)+,d2-d4/a1-a2 ; rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->d[2] = rd32(m, sp + 0x00u);
    r->d[3] = rd32(m, sp + 0x04u);
    r->d[4] = rd32(m, sp + 0x08u);
    r->a[1] = rd32(m, sp + 0x0Cu);
    r->a[2] = rd32(m, sp + 0x10u);
    r->a[7] = sp0 + 4u;
    return 0;
}
