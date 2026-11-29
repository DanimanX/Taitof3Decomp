/* ROM 0x0A366E: stamp two 0x80-byte gfx tiles into the 0x61C000 block. D1
 * (word, doubled) and D2 (word, shifted left 7) pick the tile row/column; two
 * 16-byte literal strings at 0x0A3730 are expanded there through 0x0069F4
 * (count 8 -> 16 bytes), then two 16-word runs of the attribute word sequence
 * 0x7A08..0x7A17 / 0x7C08.. are written at +0x80 and +0x180:
 *
 *   0A3672  d3 = d2 ; 0A3678 0x69f4(0x0a3730, 0x61c000 + (d1+d2)<<1, 8)
 *   0A36A0  d2 += 3 ; same call again (the next tile row)
 *   0A36CE  a0 = 0x61c000 + (d3 << 7) + 0x80 + d1*2
 *   0A36E0  d1 = 0x7a08 ; 16 words at (a0)+ then 16 more at a0+0x180
 *   0A372A  movem.l (a7)+,d0-d3/a0-a1
 */
#include "ea_auto.h"

/* 0x69f4(fn, dst, count): copy the NUL-terminated byte string at fn into dst,
 * prefixing every byte with the doubled count byte. */
static void call_69f4(const f3mem_t *m, f3regs_t *r, uint32_t src,
                      uint32_t dst, uint16_t count, uint32_t ret)
{
    uint32_t sp0 = r->a[7];

    push_word(m, r, count);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret);
    Ea_0069F4(m, r);
    /* the shared 0x0069F4 model leaves the return address in A7 instead of the
     * unwound frame, so restore SP to the ROM's entry value (pushes + jsr -
     * rts - lea.l $a(a7),a7 cancel out) */
    r->a[7] = sp0;
}

/* one row of the attribute-word stamp, 16 words */
static uint32_t stamp16(const f3mem_t *m, uint32_t a0, uint32_t d1)
{
    int i;

    for (i = 0; i < 16; i++) {
        wr16(m, a0, (uint16_t)d1);                    /* 0x0A36F0 move.w d1,(a0)+ */
        a0 += 2u;
        d1 = (d1 & 0xFFFFFF00u) |                    /* 0x0A36F2 addq.b #1,d1 */
             (((d1 & 0xFFu) + 1u) & 0xFFu);
        if ((int8_t)(d1 & 0xFFu) > 0x16) {           /* 0x0A36F4 ble */
            d1 = (d1 & 0xFFFFFF00u) | 0x08u;         /* 0x0A36FC move.b #8 */
            d1 = (d1 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)d1 + 0x0200u); /* 0x0A3700 addi.w #$200 */
        }
    }
    return d1;
}

int Ea_0A366E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint32_t a0;

    d3 = (d3 & 0xFFFF0000u) | (uint16_t)d2;           /* 0x0A3672 move.w d2,d3 */

    /* 0x0A3674..0x0A3698: first expansion into 0x61C000 + (d1+d2)<<1 */
    {
        uint32_t d1w = (uint16_t)((uint16_t)d1 + (uint16_t)d1);
        uint16_t d2w = (uint16_t)((uint16_t)d2 << 7);
        uint32_t dst = (uint32_t)(int32_t)(int16_t)(uint16_t)(d1w + d2w);

        dst += 0x0061C000u;
        call_69f4(m, r, 0x000A3730u, dst, 8u, 0x0A3698u);
    }

    /* 0x0A36A0 addq.w #3,d2 ; 0x0A36A2..0x0A36C6 second expansion */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 3u);
    {
        uint32_t d1w = (uint16_t)((uint16_t)d1 + (uint16_t)d1);
        uint16_t d2w = (uint16_t)((uint16_t)d2 << 7);
        uint32_t dst = (uint32_t)(int32_t)(int16_t)(uint16_t)(d1w + d2w);

        dst += 0x0061C000u;
        call_69f4(m, r, 0x000A3730u, dst, 8u, 0x0A36C6u);
    }

    /* 0x0A36CE lea $61c000.l,a0 ; 0x0A36D4 lsl.w #7,d3 ; 0x0A36D6 adda.w d3,a0 ;
     * 0x0A36D8 lea $80(a0,d1.w*2),a0 */
    a0 = 0x0061C000u +
         (uint32_t)(int16_t)(uint16_t)((uint16_t)d3 << 7);
    a0 += 0x0080u + (uint32_t)(int16_t)(uint16_t)d1 * 2u;
    d3 = a0;                                          /* 0x0A36DE move.l a0,d3 */

    /* 0x0A36E0..0x0A36E8: d1 = 0x3d00<<1 = 0x7a00, low byte 8 */
    d1 = 0x003Du;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 8);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 << 1);
    d1 = (d1 & 0xFFFFFF00u) | 0x08u;

    /* 0x0A36EC..0x0A3704: first 16-word row */
    d1 = stamp16(m, a0, d1);

    /* 0x0A3708 movea.l d3,a0 ; 0x0A370A lea $180(a0),a0 ; 0x0A370E..0x0A3726 */
    d1 = stamp16(m, d3 + 0x180u, d1);

    /* 0x0A372A movem.l (a7)+,d0-d3/a0-a1: every register survives, including
     * the D0 that 0x0069F4 left pointing at the copied block */
    (void)d1;
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                                /* 0x0A372E rts */
    return 0;
}
