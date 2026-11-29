/* ROM 0x135A72: check global flag, iterate table entries, and push script/data blocks onto A1/A0 stacks */
#include "ea_auto.h"

int Ea_135A72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint16_t d7_low = (uint16_t)r->d[7];
    uint32_t d7_high = r->d[7] & 0xFFFF0000u;
    uint16_t flag;

    /* 0x135A72 cmpi.w #$1, $1ffffe.l */
    if (rd16(m, 0x1FFFFE) != 1) goto skip_main;

    /* 0x135A7E move.w -$6104(a5), d0 */
    d0 = rd16(m, a5 - 0x6104u);
    /* 0x135A82 andi.w #$7, d0 */
    d0 &= 7u;
    /* 0x135A86 tst.w $ae(a16, d0.w * 2) */
    if (rd16(m, a5 + 0xAEu + (d0 << 1)) == 0) goto skip_main;

    /* 0x135A92 move.w $a2(a16, d0.w * 2), d1 */
    d1 = rd16(m, a5 + 0xA2u + (d0 << 1));
    /* 0x135A9A lea.l $367c(a5), a4 */
    a4 = a5 + 0x367Cu;
    /* 0x135A9E move.w #$8, d7 */
    d7_low = 8;

    /* 0x135AA2 loop start */
    for (;;) {
        /* 0x135AA2 tst.w (a4) */
        if (rd16(m, a4) == 0) goto next_entry;

        /* 0x135AA8 move.w $2(a4), d0 */
        d0 = rd16(m, a4 + 2);
        /* 0x135AAC movea.l $6(a4), a0 */
        a0 = rd32(m, a4 + 6);

        /* 0x135AB0 tst.w $1cf0(a5) */
        if (rd16(m, a5 + 0x1CF0u) == 0) goto next_entry;

        /* 0x135AB6 movea.l $1d00(a5), a1 */
        a1 = rd32(m, a5 + 0x1D00u);

        /* 0x135ABA..135ACA push sequence */
        wr16(m, a1 -= 2, 0);
        wr16(m, a1 -= 2, 0);
        wr16(m, a1 -= 2, d1);
        wr16(m, a1 -= 2, 0xBAu);
        wr16(m, a1 -= 2, d0);
        wr16(m, a1 -= 2, 0);
        wr16(m, a1 -= 2, 0);
        wr32(m, a1 -= 4, a0);

        /* 0x135ACC subq.w #$1, $1cf0(a5) */
        flag = rd16(m, a5 + 0x1CF0u);
        wr16(m, a5 + 0x1CF0u, flag - 1);
        /* 0x135AD0 move.l a1, $1d00(a5) */
        wr32(m, a5 + 0x1D00u, a1);

        goto next_entry;

    next_entry:
        /* 0x135AD4 lea.l $a(a4), a4 */
        a4 += 10;
        /* 0x135AD8 dbra d7, $135aa2 */
        if (--d7_low != 0xFFFF) continue;
    }

skip_main:
    /* 0x135ADC tst.w $1cf0(a5) */
    if (rd16(m, a5 + 0x1CF0u) == 0) goto skip_block2;

    /* 0x135AE2 movea.l $1d00(a5), a0 */
    a0 = rd32(m, a5 + 0x1D00u);

    /* 0x135AE6..135AFA push sequence */
    wr16(m, a0 -= 2, 0);
    wr16(m, a0 -= 2, 0);
    wr16(m, a0 -= 2, 0x40u);
    wr16(m, a0 -= 2, 0xBAu);
    wr16(m, a0 -= 2, 0);
    wr16(m, a0 -= 2, 0);
    wr16(m, a0 -= 2, 0);
    wr32(m, a0 -= 4, 0x3409Eu);

    /* 0x135B00 subq.w #$1, $1cf0(a5) */
    flag = rd16(m, a5 + 0x1CF0u);
    wr16(m, a5 + 0x1CF0u, flag - 1);
    /* 0x135B04 move.l a0, $1d00(a5) */
    wr32(m, a5 + 0x1D00u, a0);

skip_block2:
    /* 0x135B08 tst.w $1cf0(a5) */
    if (rd16(m, a5 + 0x1CF0u) == 0) goto done;

    /* 0x135B0E movea.l $1d00(a5), a0 */
    a0 = rd32(m, a5 + 0x1D00u);

    /* 0x135B12..135B26 push sequence */
    wr16(m, a0 -= 2, 0);
    wr16(m, a0 -= 2, 0);
    wr16(m, a0 -= 2, 0x40u);
    wr16(m, a0 -= 2, 0xBAu);
    wr16(m, a0 -= 2, 0x130u);
    wr16(m, a0 -= 2, 0);
    wr16(m, a0 -= 2, 0);
    wr32(m, a0 -= 4, 0x3409Eu);

    /* 0x135B2C subq.w #$1, $1cf0(a5) */
    flag = rd16(m, a5 + 0x1CF0u);
    wr16(m, a5 + 0x1CF0u, flag - 1);
    /* 0x135B30 move.l a0, $1d00(a5) */
    wr32(m, a5 + 0x1D00u, a0);

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7_high | d7_low;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->a[7] = r->a[7] + 4;
    return 0;
}
