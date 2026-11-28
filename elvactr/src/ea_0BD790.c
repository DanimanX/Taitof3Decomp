/* ROM 0x0BD790: (word type, word x, word y) -> walk the map row table at
 * *(A5+0x988) between the x columns of the two args and return the best row
 * entry inside the given map band: writes D0.w back over arg0 and A0 over the
 * arg1/arg2 long, or 0x7FFF / 0x0BD5AE when the type is off the map. */
#include "ea_auto.h"

/* asr.w: arithmetic right shift of a 16-bit word. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~v) >> n);
}

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_0BD790(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t fp;
    uint16_t cnt;

    /* 0x0BD790 movem.l d0-d3/a0-a2,-(a7) ; args at sp+4 (type), sp+6 (x),
     * sp+8 (y) */
    fp = sp - 28u;
    r->a[7] = fp;
    wr32(m, fp + 0u, d0);
    wr32(m, fp + 4u, d1);
    wr32(m, fp + 8u, d2);
    wr32(m, fp + 12u, d3);
    wr32(m, fp + 16u, a0);
    wr32(m, fp + 20u, a1);
    wr32(m, fp + 24u, a2);

    /* 0x0BD794..0x0BD7A2: band index = (type - A5+0x99A) >> 1, off the map
     * when >= A5+0x99E */
    d0 = (uint16_t)(rd16(m, sp + 4u) - rd16(m, a5 + 0x099Au));
    d0 = wset(d0, asr_w((uint16_t)d0, 1u));
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu))
        goto oob;

    /* 0x0BD7A6..0x0BD7C0: column for arg2 (sp+8), clamped to [0, count-1] */
    d2 = wset(d2, (uint16_t)(rd16(m, sp + 8u) - rd16(m, a5 + 0x0998u)));
    if ((int16_t)d2 < 0) {
        d2 = wset(d2, 0u);
    } else {
        d2 = wset(d2, asr_w((uint16_t)d2, 2u));
        if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu)) {
            d2 = wset(d2, rd16(m, a5 + 0x099Cu));
            d2 = wset(d2, (uint16_t)(d2 - 1u));
        }
    }

    /* 0x0BD7C2..0x0BD7DC: column for arg1 (sp+6), same clamp */
    d1 = wset(d1, (uint16_t)(rd16(m, sp + 6u) - rd16(m, a5 + 0x0998u)));
    if ((int16_t)d1 < 0) {
        d1 = wset(d1, 0u);
    } else {
        d1 = wset(d1, asr_w((uint16_t)d1, 2u));
        if ((uint16_t)d1 >= rd16(m, a5 + 0x099Cu)) {
            d1 = wset(d1, rd16(m, a5 + 0x099Cu));
            d1 = wset(d1, (uint16_t)(d1 - 1u));
        }
    }

    a1 = rd32(m, a5 + 0x0988u);                     /* 0x0BD7DE movea.l $988(a5),a1 */
    /* 0x0BD7E2 bra.w $bd838 */

    /* 0x0BD838..0x0BD84A: row offsets for both columns, span = hi - lo */
    d1 = wset(d1, rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d1 * 2u));
    d2 = wset(d2, rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d2 * 2u));
    d2 = wset(d2, (uint16_t)(d2 - d1));
    d0 = wset(d0, 0x7FFFu);
    d3 = wset(d3, rd16(m, sp + 4u));
    a0 = 0x000BD5AEu;

    /* 0x0BD850..0x0BD854: d1 = (-lo - 1) * 2 = the row-entry index */
    d1 = wset(d1, (uint16_t)(0u - d1));
    d1 = wset(d1, (uint16_t)(d1 - 1u));
    d1 = wset(d1, (uint16_t)(d1 + d1));

    /* 0x0BD856..0x0BD870: per row in [lo, hi], advance over entries whose
     * key word is < the type, then take the first entry with key >= D0 */
    cnt = (uint16_t)d2;
    for (;;) {
        a2 = a1;                                        /* 0x0BD856 */
        /* 0x0BD858 adda.w (a1,d1.w),a2: D1 already holds a byte offset */
        a2 += (uint32_t)(int32_t)(int16_t)
              rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d1);
        a2 -= 4u;                                       /* 0x0BD85C */
        do {                                            /* 0x0BD85E/0x0BD860 */
            a2 += 4u;
        } while ((int16_t)d3 > (int16_t)rd16(m, a2));

        if ((int16_t)d0 > (int16_t)rd16(m, a2)) {       /* 0x0BD864 ble */
            d0 = wset(d0, rd16(m, a2));                 /* 0x0BD868 */
            a2 += 2u;
            a0 = a2;                                    /* 0x0BD86A lea (a2),a0 */
            a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a2); /* 0x0BD86C */
        }

        d1 = wset(d1, (uint16_t)(d1 - 2u));              /* 0x0BD86E */
        if (cnt == 0u)                                   /* 0x0BD870 dbra d2 */
            break;
        cnt--;
    }

    wr16(m, sp + 4u, (uint16_t)d0);                 /* 0x0BD874 move.w d0,$20(a7) */
    wr32(m, sp + 6u, a0);                           /* 0x0BD878 move.l a0,$22(a7) */

done:
    r->d[0] = rd32(m, fp + 0u);                     /* 0x0BD87C movem.l (a7)+ */
    r->d[1] = rd32(m, fp + 4u);
    r->d[2] = rd32(m, fp + 8u);
    r->d[3] = rd32(m, fp + 12u);
    r->a[0] = rd32(m, fp + 16u);
    r->a[1] = rd32(m, fp + 20u);
    r->a[2] = rd32(m, fp + 24u);
    r->a[7] = sp + 4u;                              /* the rts pops the caller's PC */
    return 0;

oob:
    /* 0x0BD882..0x0BD894: off the map -> arg0 = 0x7FFF, arg1.long = 0x0BD5AE */
    wr16(m, sp + 4u, 0x7FFFu);
    wr32(m, sp + 6u, 0x000BD5AEu);
    goto done;
}
