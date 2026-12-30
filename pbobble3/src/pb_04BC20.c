/* ROM 0x04BC20: write symmetric 9-bit ramp values into plane (arg0 & 3) columns arg1..arg3..arg2 using Pb_04B976(arg4). */
#include "pb_auto.h"

/* ROM 0x04B84A: select gfx RAM plane base for (D0 & 3) and offset by (A5-0x626) + 2*D1.w. */
static int sPb_04B84A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x04B84A andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B860u + (d0 & 3u) * 4u);        /* 0x04B84E movea.l $4b860(pc, d0.w*4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u);    /* 0x04B856 adda.w -$626(a5), a0 */
    a0 += d1_ext;                                               /* 0x04B85A adda.w d1, a0 */
    a0 += d1_ext;                                               /* 0x04B85C adda.w d1, a0 */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x04B85E rts */
    return 0;
}

int Pb_04BC20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t d0, d4, a0;
    int16_t d1w, d2w, d3w;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x04BC20 link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 28u;
    r->a[7] = save_sp;                              /* 0x04BC24 movem.l d0-d5/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x04BC28 move.w $8(a6), d0 */
    r->d[1] = 0u;                                   /* 0x04BC2C moveq #$0, d1 */
    push_long(m, r, 0x0004BC32u);                   /* 0x04BC2E bsr.w $4b84a */
    if ((rc = sPb_04B84A(m, r)) < 0) {
        return rc;
    }
    a0 = r->a[0];

    r->d[0] = rd32(m, a6 + 0x10u);                  /* 0x04BC32 move.l $10(a6), d0 */
    push_long(m, r, 0x0004BC3Au);                   /* 0x04BC36 bsr.w $4b976 */
    if ((rc = Pb_04B976(m, r)) < 0) {
        return rc;
    }
    d0 = r->d[0];

    d1w = (int16_t)rd16(m, a6 + 0x0Eu);             /* 0x04BC3A move.w $e(a6), d1 */
    d2w = (int16_t)rd16(m, a6 + 0x0Au);             /* 0x04BC3E move.w $a(a6), d2 */
    d3w = d1w;                                      /* 0x04BC42 move.w d1, d3 */
    d4 = 0x00008000u;                               /* 0x04BC44 move.l #$8000, d4 */

    while (d3w > d2w) {                             /* 0x04BC4A..0x04BC4C cmp.w d2, d3 ; ble.b $4bc64 */
        uint32_t addr;
        uint16_t d5w;
        d3w = (int16_t)(d3w - 1);                   /* 0x04BC4E subq.w #$1, d3 */
        d4 += d0;                                   /* 0x04BC50 add.l d0, d4 */
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x04BC52 swap d4 */
        addr = a0 + (uint32_t)((int32_t)d3w * 2);
        d5w = rd16(m, addr);                        /* 0x04BC54 move.w (a0, d3.w * 2), d5 */
        d5w = (uint16_t)((d5w & 0xFE00u) | (d4 & 0x01FFu)); /* 0x04BC58 bfins d4, d5{23:9} */
        wr16(m, addr, d5w);                         /* 0x04BC5C move.w d5, (a0, d3.w * 2) */
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x04BC60 swap d4 */
    }

    d2w = (int16_t)rd16(m, a6 + 0x0Cu);             /* 0x04BC64 move.w $c(a6), d2 */
    d3w = d1w;                                      /* 0x04BC68 move.w d1, d3 */
    d4 = 0x00008000u;                               /* 0x04BC6A move.l #$8000, d4 */

    do {                                            /* 0x04BC70..0x04BC86 */
        uint32_t addr;
        uint16_t d5w;
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x04BC70 swap d4 */
        addr = a0 + (uint32_t)((int32_t)d3w * 2);
        d5w = rd16(m, addr);                        /* 0x04BC72 move.w (a0, d3.w * 2), d5 */
        d5w = (uint16_t)((d5w & 0xFE00u) | (d4 & 0x01FFu)); /* 0x04BC76 bfins d4, d5{23:9} */
        wr16(m, addr, d5w);                         /* 0x04BC7A move.w d5, (a0, d3.w * 2) */
        d4 = (d4 >> 16) | (d4 << 16);               /* 0x04BC7E swap d4 */
        d3w = (int16_t)(d3w + 1);                   /* 0x04BC80 addq.w #$1, d3 */
        d4 -= d0;                                   /* 0x04BC82 sub.l d0, d4 */
    } while (d3w <= d2w);                           /* 0x04BC84..0x04BC86 cmp.w d2, d3 ; ble.b $4bc70 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BC88 movem.l (a7)+, d0-d5/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[6] = rd32(m, a6);                          /* 0x04BC8C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BC8E rts */
    return 0;
}
