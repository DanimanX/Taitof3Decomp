/* ROM 0x001F2E: render a 36x26 raw tile-type map at SP+4 with 2-column borders
 * into 0x630000 (32-byte 4bpp glyphs from 0x0020A0) and 0x61C000 (attributes
 * 0x2000/0x2100), and initialize palette entries at 0x440404..0x440488. */
#include "bb_auto.h"

static void write_border_glyph(const f3mem_t *m, uint32_t a1)
{
    int i;
    wr32(m, a1 + 0x00u, 0x00000000u);
    for (i = 1; i <= 6; i++)
        wr32(m, a1 + (uint32_t)(i * 4), 0x02222220u);
    wr32(m, a1 + 0x1Cu, 0x00000000u);
}

int Bb_001F2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv[13];
    uint32_t a0 = rd32(m, sp + 0x04u);         /* 0x001F32 movea.l $38(a7),a0 */
    uint32_t a1 = 0x00630000u;                 /* 0x001F36 */
    uint32_t a2 = a1;                          /* 0x001F3C */
    uint32_t d6 = 0x0061C000u;                 /* 0x001F3E-0x001F44 */
    uint16_t d0 = 0x0019u;                     /* 0x001F46 */
    uint16_t d3 = 0x0023u;                     /* 0x001F4A-0x001F4E */
    int i;

    for (i = 0; i < 8; i++)                    /* 0x001F2E movem.l d0-d7/a0-a4,-(a7) */
        sv[i] = r->d[i];
    sv[8] = r->a[0]; sv[9] = r->a[1]; sv[10] = r->a[2];
    sv[11] = r->a[3]; sv[12] = r->a[4];
    /* the 13-long save frame the movem writes at SP-0x34 (d0 lowest address);
     * the routine reads its argument at 0x38(a7), i.e. SP+4 after the push. */
    r->a[7] = sp - 0x34u;
    for (i = 0; i < 13; i++)
        wr32(m, r->a[7] + (uint32_t)(i * 4), sv[i]);

    for (;;) {
        uint32_t a4 = d6;                      /* 0x001F50 movea.l d6,a4 */
        uint16_t d1;

        wr32(m, a4, 0x20002000u);              /* 0x001F52 */
        a4 += 4u;
        write_border_glyph(m, a1);             /* 0x001F58-0x001F82 */
        a1 += 0x400u;                          /* 0x001F88 */
        write_border_glyph(m, a1);             /* 0x001F8C-0x001FB6 */
        a1 += 0x400u;                          /* 0x001FBC */

        d1 = d3;                               /* 0x001FC0 move.w d3,d1 */
        for (;;) {
            uint16_t d2 = rd8(m, a0++);        /* 0x001FC2-0x001FC4 */
            uint32_t a3;
            int k;

            wr16(m, a4, 0x2100u);              /* 0x001FC6 */
            a4 += 2u;
            d2 = (uint16_t)(d2 << 5);          /* 0x001FCA */
            a3 = 0x000020A0u + (uint32_t)(int32_t)(int16_t)d2; /* 0x001FCC */
            for (k = 0; k < 8; k++) {          /* 0x001FD2-0x001FD8 */
                wr32(m, a1, rd32(m, a3));
                a3 += 4u;
                a1 += 4u;
            }
            a1 += 0x3E0u;                      /* 0x001FDC */
            if (d1-- == 0u)                    /* 0x001FE0 dbra d1 */
                break;
        }

        wr32(m, a4, 0x20002000u);              /* 0x001FE4 */
        write_border_glyph(m, a1);             /* 0x001FEA-0x002014 */
        a1 += 0x400u;                          /* 0x00201A */
        write_border_glyph(m, a1);             /* 0x00201E-0x002048 */

        d6 += 0x80u;                           /* 0x00204E */
        a2 += 0x20u;                           /* 0x002054 */
        a1 = a2;                               /* 0x002058 */
        if (d0-- == 0u)                        /* 0x00205A dbra d0 */
            break;
    }

    wr32(m, 0x00440404u, 0x00FFFFFFu);         /* 0x00205E */
    wr32(m, 0x00440408u, 0x0088FF88u);         /* 0x002068 */
    wr32(m, 0x00440444u, 0x00000000u);         /* 0x002072 */
    wr32(m, 0x00440448u, 0x00000000u);         /* 0x00207C */
    wr32(m, 0x00440484u, 0x00FF0000u);         /* 0x002086 */
    wr32(m, 0x00440488u, 0x00FF0000u);         /* 0x002090 */

    for (i = 0; i < 8; i++)                    /* 0x00209A movem.l (a7)+ */
        r->d[i] = sv[i];
    r->a[0] = sv[8]; r->a[1] = sv[9]; r->a[2] = sv[10];
    r->a[3] = sv[11]; r->a[4] = sv[12];
    r->a[7] = sp + 4u;                         /* 0x00209E rts */
    return 0;
}
