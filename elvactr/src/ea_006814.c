/* ROM 0x006814: XOR-decode a rectangular plane out of a packed tile stream.
 * Stack args: (8,A6) = source words, (0xC,A6) = destination, (0x10,A6) = 9-bit
 * XOR key whose bits 8..0 replace the top 2 bits of the key word at (0x12,A6).
 * The source starts with width D0 and height D1; the top 2 bits of the key
 * word pick one of four plane layouts (0x68C0/0x68CA/0x68D8/0x68EA) that set
 * the per-tile step D2 (+-4) and the per-row step D3 (+-0x100) and may shift
 * the destination for the right-to-left / bottom-up variants. All registers are
 * restored; only the destination plane is written. */
#include "ea_auto.h"

/* The four layout handlers of the 0x68B0 jump table. Each one is entered by
 * `jsr (a2)` and returns with rts, so it pops its own return address. */
static void s_68c0(f3regs_t *r)
{
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;            /* 0x68C0 move.w #$4,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0100u;            /* 0x68C4 move.w #$100,d3 */
}

static void s_68ca(f3regs_t *r)
{
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFCu;            /* 0x68CA move.w #$fffc,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0100u;            /* 0x68CE move.w #$100,d3 */
    /* 0x68D2 lea.l -$4(a1,d1.w*4),a1 */
    r->a[1] += (uint32_t)((int32_t)(int16_t)r->d[1] * 4) - 4u;
}

static void s_68d8(f3regs_t *r)
{
    uint32_t d4;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;            /* 0x68D8 move.w #$4,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFF00u;            /* 0x68DC move.w #$ff00,d3 */
    /* 0x68E0 move.w d0,d4 ; 0x68E2 subq.w #$1,d4 ; 0x68E4 lsl.w #$7,d4 ; adda.w d4,a1 */
    d4 = (uint16_t)((uint16_t)r->d[0] - 1u);
    d4 = (uint16_t)(d4 << 7);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->a[1] += (uint32_t)(int32_t)(int16_t)d4;
}

static void s_68ea(f3regs_t *r)
{
    uint32_t d4;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFCu;            /* 0x68EA move.w #$fffc,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFF00u;            /* 0x68EE move.w #$ff00,d3 */
    r->a[1] += (uint32_t)((int32_t)(int16_t)r->d[1] * 4) - 4u;    /* 0x68F2 lea.l -$4(a1,d1.w*4),a1 */
    /* 0x68F6 move.w d0,d4 ; 0x68F8 subq.w #$1,d4 ; 0x68FA lsl.w #$7,d4 ; 0x68FC adda.w d4,a1 */
    d4 = (uint16_t)((uint16_t)r->d[0] - 1u);
    d4 = (uint16_t)(d4 << 7);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->a[1] += (uint32_t)(int32_t)(int16_t)d4;
}

int Ea_006814(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t a6 = sp - 4u;                        /* 0x006814 link.w a6,#0 */
    uint32_t a0, a1, a2;
    uint32_t d0, d1, d2, d3, d4, d5, d6;
    uint16_t key;

    /* 0x00681C..0x00682C: arguments out of the linked frame */
    a0 = rd32(m, a6 + 0x0008u);
    a1 = rd32(m, a6 + 0x000Cu);
    d6 = rd16(m, a6 + 0x0010u);
    d0 = rd16(m, a0);
    a0 += 2u;                                           /* 0x006828 move.w (a0)+,d0 */
    d1 = rd16(m, a0);
    a0 += 2u;                                           /* 0x00682A move.w (a0)+,d1 */
    key = rd16(m, a6 + 0x0012u);                        /* 0x00682C move.l $12(a6),d5 */
    d5 = (uint32_t)key << 16;                           /* 0x006830 clr.w d5 */

    /* 0x006832 bfextu d5{0:2},d4 -- the word's top two bits select the layout */
    d4 = (d5 >> 30) & 3u;
    d2 = r->d[2];
    d3 = r->d[3];
    {
        f3regs_t t = *r;
        t.a[1] = a1;
        t.d[0] = d0;
        t.d[1] = d1;
        t.d[2] = d2;
        t.d[3] = d3;
        switch (d4) {                                   /* 0x00683C movea.l (a2,d4.w*4),a2 ; jsr (a2) */
        case 0: s_68c0(&t); break;
        case 1: s_68ca(&t); break;
        case 2: s_68d8(&t); break;
        default: s_68ea(&t); break;
        }
        a1 = t.a[1];
        d2 = t.d[2];
        d3 = t.d[3];
    }

    /* 0x006842 bfins d6,d5{7:9} -- D5 bits 24..16 = D6 bits 8..0 */
    d5 = (d5 & ~0x01FF0000u) | ((d6 & 0x01FFu) << 16);

    for (;;) {
        a2 = a1;                                        /* 0x006846 movea.l a1,a2 */
        d4 = (uint16_t)d1;                              /* 0x006848 move.w d1,d4 */
        for (;;) {
            d6 = rd32(m, a0);                           /* 0x00684A move.l (a0)+,d6 */
            a0 += 4u;
            d6 ^= d5;                                   /* 0x00684C eor.l d5,d6 */
            wr32(m, a1, d6);                            /* 0x00684E move.l d6,(a1) */
            a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x006850 adda.w d2,a1 */
            d4 = (uint16_t)(d4 - 1u);                   /* 0x006852 subq.w #$1,d4 */
            if ((int16_t)d4 <= 0)                       /* 0x006854 bgt.b $684a */
                break;
        }
        a1 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3; /* 0x006856 lea.l (a2,d3.w),a1 */
        d0 = (uint16_t)(d0 - 1u);                       /* 0x00685A subq.w #$1,d0 */
        if ((int16_t)d0 <= 0)                           /* 0x00685C bgt.b $6846 */
            break;
    }

    /* 0x00685E..0x006864: every register is restored, then rts */
    r->a[7] = sp + 4u;
    return 0;
}
