/* ROM 0x08BEE6: write symmetric 9-bit ramp values into tilemap plane (arg0 & 3) columns arg1..arg3..arg2 using Pb_08BC3C(arg4). */
#include "pb_auto.h"

/* ROM 0x08BB10: compute tilemap address A0 for plane (D0.w & 3) at word offset D1.w plus A5-0x626. */
static int sPb_08BB10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)(r->d[0] & 3u);         /* 0x08BB10 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BB26u + (uint32_t)d0 * 4u); /* 0x08BB14 movea.l $8bb26(pc, d0.w*4), a0 */
    int32_t d1 = (int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x08BB1C adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1;                             /* 0x08BB20 adda.w d1, a0 */
    a0 += (uint32_t)d1;                             /* 0x08BB22 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB24 rts */
    return 0;
}

int Pb_08BEE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t d0, d4, a0;
    int16_t d1w, d2w, d3w;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x08BEE6 link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 28u;
    r->a[7] = save_sp;                              /* 0x08BEEA movem.l d0-d5/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x08BEEE move.w $8(a6), d0 */
    r->d[1] = 0u;                                   /* 0x08BEF2 moveq #$0, d1 */
    push_long(m, r, 0x0008BEF8u);                   /* 0x08BEF4 bsr.w $8bb10 */
    if ((rc = sPb_08BB10(m, r)) < 0) {
        return rc;
    }
    a0 = r->a[0];

    r->d[0] = rd32(m, a6 + 0x10u);                  /* 0x08BEF8 move.l $10(a6), d0 */
    push_long(m, r, 0x0008BF00u);                   /* 0x08BEFC bsr.w $8bc3c */
    if ((rc = Pb_08BC3C(m, r)) < 0) {
        return rc;
    }
    d0 = r->d[0];

    d1w = (int16_t)rd16(m, a6 + 0x0Eu);             /* 0x08BF00 move.w $e(a6), d1 */
    d2w = (int16_t)rd16(m, a6 + 0x0Au);             /* 0x08BF04 move.w $a(a6), d2 */
    d3w = d1w;                                      /* 0x08BF08 move.w d1, d3 */
    d4 = 0x00008000u;                               /* 0x08BF0A move.l #$8000, d4 */

    while (d3w > d2w) {                             /* 0x08BF10..0x08BF12 cmp.w d2, d3 ; ble.b $8bf2a */
        uint32_t addr;
        uint16_t d5w;
        d3w = (int16_t)(d3w - 1);                   /* 0x08BF14 subq.w #$1, d3 */
        d4 += d0;                                   /* 0x08BF16 add.l d0, d4 */
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x08BF18 swap d4 */
        addr = a0 + (uint32_t)((int32_t)d3w * 2);
        d5w = rd16(m, addr);                        /* 0x08BF1A move.w (a0, d3.w * 2), d5 */
        d5w = (uint16_t)((d5w & 0xFE00u) | (d4 & 0x01FFu)); /* 0x08BF1E bfins d4, d5{23:9} */
        wr16(m, addr, d5w);                         /* 0x08BF22 move.w d5, (a0, d3.w * 2) */
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x08BF26 swap d4 */
    }

    d2w = (int16_t)rd16(m, a6 + 0x0Cu);             /* 0x08BF2A move.w $c(a6), d2 */
    d3w = d1w;                                      /* 0x08BF2E move.w d1, d3 */
    d4 = 0x00008000u;                               /* 0x08BF30 move.l #$8000, d4 */

    do {                                            /* 0x08BF36..0x08BF4C */
        uint32_t addr;
        uint16_t d5w;
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x08BF36 swap d4 */
        addr = a0 + (uint32_t)((int32_t)d3w * 2);
        d5w = rd16(m, addr);                        /* 0x08BF38 move.w (a0, d3.w * 2), d5 */
        d5w = (uint16_t)((d5w & 0xFE00u) | (d4 & 0x01FFu)); /* 0x08BF3C bfins d4, d5{23:9} */
        wr16(m, addr, d5w);                         /* 0x08BF40 move.w d5, (a0, d3.w * 2) */
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x08BF44 swap d4 */
        d3w = (int16_t)(d3w + 1);                   /* 0x08BF46 addq.w #$1, d3 */
        d4 -= d0;                                   /* 0x08BF48 sub.l d0, d4 */
    } while (d3w <= d2w);                           /* 0x08BF4A..0x08BF4C cmp.w d2, d3 ; ble.b $8bf36 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08BF4E movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6);                          /* 0x08BF52 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08BF54 rts */
    return 0;
}
