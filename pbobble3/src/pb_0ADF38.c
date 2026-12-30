/* ROM 0x0ADF38: adjust sprite coordinates (D0.w, D1.w) in mode 2 using character offset table 0x0ADF8E. */
#include "pb_auto.h"

int Pb_0ADF38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w, d2w;
    uint32_t a1, a2;
    uint8_t ch;

    if (rd16(m, 0x0041F76Eu) != 2u) {                  /* 0x0ADF38..0x0ADF40 */
        r->a[7] += 4u;                                  /* 0x0ADF8C rts */
        return 0;
    }

    r->a[7] -= 16u;                                     /* 0x0ADF42 movem.l d2-d3/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    ch = rd8(m, a0 + 0x3Fu);                            /* 0x0ADF4C..0x0ADF4E */
    a2 = 0x000ADF8Eu + (uint32_t)((int16_t)((uint16_t)ch << 3)); /* 0x0ADF46..0x0ADF54 */
    d2w = (uint16_t)(rd16(m, 0x0041F802u) + rd16(m, a2 + 4u)); /* 0x0ADF56..0x0ADF5C */
    a1 = rd32(m, 0x000AF594u + (uint32_t)ch * 4u);      /* 0x0ADF60..0x0ADF6C */
    d2w = (uint16_t)(d2w - rd16(m, a1 + 8u));           /* 0x0ADF70 */
    d1w = (uint16_t)(r->d[1] + d2w);                    /* 0x0ADF74 */

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {          /* 0x0ADF76..0x0ADF7E */
        d0w = (uint16_t)(r->d[0] + rd16(m, a2));        /* 0x0ADF80 */
    } else {
        d0w = (uint16_t)(r->d[0] + rd16(m, a2 + 2u));   /* 0x0ADF84 */
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    r->d[2] = rd32(m, r->a[7] + 0u);                    /* 0x0ADF88 movem.l (a7)+,d2-d3/a1-a2 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                      /* 0x0ADF8C rts */
    return 0;
}
