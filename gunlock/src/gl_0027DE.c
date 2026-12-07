/* ROM 0x0027DE: Fill a 256-column strip (two rows at A0 and A0+0x800) with
 * D0.w over the 224 visible columns and 0 over the 32 blank columns (order
 * flipped when screen-flip flag A5-0x5D51 is non-zero), advancing A0 by 0x200. */
#include "gl_auto.h"

static void fill_span(const f3mem_t *m, uint32_t *a0, uint16_t val, uint16_t count_m1)
{
    uint16_t d1 = count_m1;

    do {
        wr16(m, *a0 + 0x800u, val);
        wr16(m, *a0, val);
        *a0 += 2u;
    } while (d1-- != 0u);
}

int Gl_0027DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];

    if (rd8(m, r->a[5] - 0x5D51u) == 0u) {     /* 0x0027DE..0x0027E2 tst.b -$5d51(a5); bne (0x0027E4..0x002806 no capture reaches it yet) */
        fill_span(m, &a0, 0u, 0x1Eu);           /* 0x0027E4..0x0027EE 31 cols of 0 */
        fill_span(m, &a0, d0, 0xDFu);           /* 0x0027F2..0x0027FC 224 cols of D0.w */
        wr16(m, a0 + 0x800u, 0u);               /* 0x002800 clr.w $800(a0) */
        wr16(m, a0, 0u);                        /* 0x002804 clr.w (a0)+ */
        a0 += 2u;
    } else {
        wr16(m, a0 + 0x800u, 0u);               /* 0x002808 clr.w $800(a0) */
        wr16(m, a0, 0u);                        /* 0x00280C clr.w (a0)+ */
        a0 += 2u;
        fill_span(m, &a0, d0, 0xDFu);           /* 0x00280E..0x002818 224 cols of D0.w */
        fill_span(m, &a0, 0u, 0x1Eu);           /* 0x00281C..0x002826 31 cols of 0 */
    }

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);       /* dbra ends at 0xFFFF */
    r->a[7] += 4u;                              /* 0x002806 / 0x00282A rts */
    return 0;
}
