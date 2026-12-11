/* ROM 0x05378E: find a free 0x1C-byte particle slot in A4+0x80..0x15F and
 * initialize it from the table at 0x0538D6[A4+0x41], object pos 0x68/0x6C(A4),
 * RNG bytes at A5-0x7F0A..-0x7F08, and scroll speed A5-0x294C. */
#include "gl_auto.h"

int Gl_05378E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a3 = a4 + 0x80u;                   /* 0x05378E lea.l $80(a4), a3 */
    uint16_t d7 = 7u;                           /* 0x053792 moveq #$7, d7 */
    uint32_t a0, d0, d1;
    int16_t w;
    int32_t d2;
    uint8_t typ;

    r->d[7] = d7;
    for (;;) {
        if (rd16(m, a3) == 0u)                  /* 0x053794 tst.w (a3) ; beq.b $537a2 */
            break;
        a3 += 0x1Cu;                            /* 0x053798 lea.l $1c(a3), a3 */
        d7 = (uint16_t)(d7 - 1u);               /* 0x05379C dbra d7, $53794 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu) {
            r->a[3] = a3;
            r->a[7] += 4u;                      /* 0x0537A0 rts */
            return 0;
        }
    }
    r->a[3] = a3;

    /* 0x0537A2..0x0537BC */
    typ = rd8(m, a4 + 0x41u);
    r->d[0] = (uint32_t)typ;
    a0 = rd32(m, 0x000538D6u + (uint32_t)typ * 4u); /* 0x0537A8 movea.l $12c(a16, d0.w*4), a0 */
    wr32(m, a3 + 4u, rd32(m, a0));              /* 0x0537AE move.l (a0)+, $4(a3) */
    a0 += 4u;
    r->a[0] = a0;
    wr32(m, a3, a0);                            /* 0x0537B2 move.l a0, (a3) */
    wr16(m, a3 + 8u, 0u);                       /* 0x0537B4 clr.w $8(a3) */
    wr8(m, a3 + 0x0Au, 0u);                     /* 0x0537B8 clr.b $a(a3) */
    wr8(m, a3 + 0x0Bu, 0u);                     /* 0x0537BC clr.b $b(a3) */

    /* 0x0537C0 movem.l $68(a4), d0-d1 */
    d0 = rd32(m, a4 + 0x68u);
    d1 = rd32(m, a4 + 0x6Cu);

    /* 0x0537C6..0x0537E4 */
    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F0Au) << 4);
    if (typ != 0u) {
        w = (int16_t)(w + w);
        if (typ == 3u)
            w = (int16_t)(w + w);
    }
    d0 += (uint32_t)(int32_t)w;
    wr32(m, a3 + 0x14u, d0);

    /* 0x0537E8..0x053806 */
    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F09u) << 4);
    if (typ != 0u) {
        w = (int16_t)(w + w);
        if (typ == 3u)
            w = (int16_t)(w + w);
    }
    d1 += (uint32_t)(int32_t)w;
    wr32(m, a3 + 0x18u, d1);

    /* 0x05380A..0x053814 */
    d2 = (int32_t)(int8_t)rd8(m, a5 - 0x7F08u) * 4;
    wr32(m, a3 + 0x0Cu, (uint32_t)d2);

    /* 0x053818..0x053824 */
    d2 = (int32_t)rd32(m, a5 - 0x294Cu);
    d2 = -(d2 >> 3) + d2;
    wr32(m, a3 + 0x10u, (uint32_t)d2);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (uint32_t)d2;
    r->a[7] += 4u;                              /* 0x053828 rts */
    return 0;
}
