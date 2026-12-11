/* ROM 0x0A4080: convert 16-bit palette word D0.w to 24-bit RGB in D0.l via 0x0A3DFE and LUT 0x0A4112. */
#include "gl_auto.h"

/* ROM 0x0A3DFE: unpack 16-bit palette word D0.w into A5+0x6942..0x6948. */
static int unpack_pal_word(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t src = (uint16_t)r->d[0];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (src & 0xF008u);
    uint32_t d1 = (r->d[1] & 0xFFFF0000u) | (src & 0x0F04u);
    uint32_t d2 = (r->d[2] & 0xFFFF0000u) | (src & 0x00F2u);
    uint32_t d3 = (r->d[3] & 0xFFFF0000u) | (src & 0x0001u);
    uint16_t w0, w1, w2;

    if ((d0 & (1u << 3)) != 0u) {
        d0 &= ~(1u << 3);
        d0 |= (1u << 11);
    }
    if ((d1 & (1u << 2)) != 0u) {
        d1 &= ~(1u << 2);
        d1 |= (1u << 7);
    }
    if ((d2 & (1u << 1)) != 0u) {
        d2 &= ~(1u << 1);
        d2 |= (1u << 3);
    }

    w0 = (uint16_t)(((d0 & 0xFFFFu) << 5) | ((d0 & 0xFFFFu) >> 11));
    w1 = (uint16_t)((d1 & 0xFFFFu) >> 7);
    w2 = (uint16_t)((d2 & 0xFFFFu) >> 3);

    r->d[0] = set_word(d0, w0);
    r->d[1] = set_word(d1, w1);
    r->d[2] = set_word(d2, w2);
    r->d[3] = d3;

    wr16(m, a5 + 0x6942u, w0);
    wr16(m, a5 + 0x6944u, w1);
    wr16(m, a5 + 0x6946u, w2);
    wr16(m, a5 + 0x6948u, (uint16_t)d3);

    r->a[7] += 4u;
    return 0;
}

int Gl_0A4080(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t tbl = 0x000A4112u;
    int16_t i0, i1, i2;
    uint32_t d0, d1, d2;

    push_long(m, r, r->d[3]);                              /* 0x0A4080 move.l d3, -(a7) */
    push_long(m, r, 0x000A4086u);                          /* 0x0A4082 jsr $a3dfe(pc) */
    if (unpack_pal_word(m, r) < 0)
        return -1;

    i0 = (int16_t)rd16(m, a5 + 0x6942u);                   /* 0x0A4086 */
    i1 = (int16_t)rd16(m, a5 + 0x6944u);                   /* 0x0A408A */
    i2 = (int16_t)rd16(m, a5 + 0x6946u);                   /* 0x0A408E */
    r->a[0] = tbl;                                         /* 0x0A4092 lea.l $a4112(pc), a0 */

    d0 = (uint32_t)rd8(m, (uint32_t)((int32_t)tbl + i0));  /* 0x0A4096..0x0A40A2 */
    d1 = (uint32_t)rd8(m, (uint32_t)((int32_t)tbl + i1));  /* 0x0A409A..0x0A40A8 */
    d2 = (uint32_t)rd8(m, (uint32_t)((int32_t)tbl + i2));  /* 0x0A409E..0x0A40AE */

    d0 <<= 16;                                             /* 0x0A40B4 swap d0 */
    d1 = (uint16_t)((d1 << 8) + d2);                       /* 0x0A40B6..0x0A40B8 lsl.w #8,d1; add.w d2,d1 */
    d0 += d1;                                              /* 0x0A40BA add.l d1, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    r->d[3] = rd32(m, r->a[7]);                            /* 0x0A40BC move.l (a7)+, d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                         /* 0x0A40BE rts */
    return 0;
}
