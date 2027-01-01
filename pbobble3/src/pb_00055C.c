/* ROM 0x00055C: fatal error handler; mask interrupts, clear I/O ports 0x4A0004/0x4A0014, init tile/scroll/palette/planes, print string at A0 to 0x61C792 via Pb_005688, and halt at 0x0005A6. */
#include "pb_auto.h"

/* ROM 0x005B96: fill 256 words at (A1)+ with D0.w, leaving D1.w = 0xFFFF. */
static int sub_005B96(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = 0x00FFu;                         /* 0x005B96 move.w #$ff, d1 */
    uint16_t d0w = (uint16_t)r->d[0];

    do {
        wr16(m, r->a[1], d0w);                      /* 0x005B9A move.w d0, (a1)+ */
        r->a[1] += 2u;
    } while (d1w-- != 0u);                          /* 0x005B9C dbra d1, $5b9a */

    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x005BA0 rts */
    return 0;
}

/* ROM 0x005AD2: initialize F3 tilemap line/control RAM (0x624000..0x62BFFF and 0x620000..0x621FFF) and flip offsets A5-0x626/0x624. */
static int sub_005AD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint16_t d1w;
    uint16_t d3w;
    int i;
    int rc;
    static const uint32_t ret_pcs[4] = {
        0x00005AFCu, 0x00005B02u, 0x00005B08u, 0x00005B0Eu
    };

    r->a[0] = 0x00005BA2u;                          /* 0x005AD2 lea.l $5ba2(pc), a0 */
    r->a[1] = 0x00624000u;                          /* 0x005AD6 lea.l $624000.l, a1 */
    d3w = 0x0007u;                                  /* 0x005ADC move.w #$7, d3 */
    r->d[0] = 0u;                                   /* 0x005AE0 moveq #$0, d0 */
    if (rd16(m, a5 - 0x0628u) == 0u) {              /* 0x005AE2..0x005AE6 tst.w -$628(a5) ; bne.b $5aea */
        r->d[0] = 0x00000030u;                      /* 0x005AE8 moveq #$30, d0 */
    }
    d0w = (uint16_t)r->d[0];
    wr16(m, a5 - 0x0626u, d0w);                     /* 0x005AEA move.w d0, -$626(a5) */
    d0w = (uint16_t)(d0w + 0x01CEu);                /* 0x005AEE addi.w #$1ce, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x0624u, d0w);                     /* 0x005AF2 move.w d0, -$624(a5) */

    do {
        for (i = 0; i < 4; i++) {
            d0w = rd16(m, r->a[0]);                 /* 0x005AF6/5AFC/5B02/5B08 move.w (a0)+, d0 */
            r->a[0] += 2u;
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, ret_pcs[i]);            /* 0x005AF8/5AFE/5B04/5B0A bsr.w $5b96 */
            if ((rc = sub_005B96(m, r)) < 0) return rc;
        }
        r->a[1] += 0x0800u;                         /* 0x005B0E lea.l $800(a1), a1 */
    } while (d3w-- != 0u);                          /* 0x005B12 dbra d3, $5af6 */

    r->a[1] = 0x00620000u;                          /* 0x005B16 lea.l $620000.l, a1 */
    d3w = 0x0007u;                                  /* 0x005B1C moveq #$7, d3 */
    r->d[0] = 0x00624000u;                          /* 0x005B1E move.l #$624000, d0 */
    r->d[0] >>= 8;                                  /* 0x005B24 lsr.l #$8, d0 */
    r->d[0] >>= 4;                                  /* 0x005B26 lsr.l #$4, d0 */
    r->d[0] <<= 8;                                  /* 0x005B28 lsl.l #$8, d0 */
    r->d[0] <<= 2;                                  /* 0x005B2A lsl.l #$2, d0 */
    d0w = (uint16_t)(((uint16_t)r->d[0] + 0x000Fu) & 0x7FFFu); /* 0x005B2C..0x005B30 addi.w #$f, d0 ; andi.w #$7fff, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    do {
        d1w = 0x00FFu;                              /* 0x005B34 move.w #$ff, d1 */
        do {
            wr16(m, r->a[1], d0w);                  /* 0x005B38 move.w d0, (a1)+ */
            r->a[1] += 2u;
        } while (d1w-- != 0u);                      /* 0x005B3A dbra d1, $5b38 */
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28); /* 0x005B3E ror.l #$4, d2 */
        d0w = (uint16_t)(d0w + 0x0400u);            /* 0x005B40 addi.w #$400, d0 */
        r->d[0] = set_word(r->d[0], d0w);
    } while (d3w-- != 0u);                          /* 0x005B44 dbra d3, $5b34 */

    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = set_word(r->d[3], d3w);

    if (rd16(m, a5 - 0x0628u) == 0u) {              /* 0x005B48..0x005B4C tst.w -$628(a5) ; bne.w $5b74 */
        wr16(m, 0x00626000u, 0x0800u);              /* 0x005B50 move.w #$800, $626000.l */
        wr16(m, 0x0062B02Eu, 0u);                   /* 0x005B58 clr.w $62b02e.l */
        wr16(m, 0x0062B22Eu, 0u);                   /* 0x005B5E clr.w $62b22e.l */
        wr16(m, 0x0062B42Eu, 0u);                   /* 0x005B64 clr.w $62b42e.l */
        wr16(m, 0x0062B62Eu, 0u);                   /* 0x005B6A clr.w $62b62e.l */
    } else {
        wr16(m, 0x006261FEu, 0x0800u);              /* 0x005B74 move.w #$800, $6261fe.l */
        wr16(m, 0x0062B1D0u, 0u);                   /* 0x005B7C clr.w $62b1d0.l */
        wr16(m, 0x0062B3D0u, 0u);                   /* 0x005B82 clr.w $62b3d0.l */
        wr16(m, 0x0062B5D0u, 0u);                   /* 0x005B88 clr.w $62b5d0.l */
        wr16(m, 0x0062B7D0u, 0u);                   /* 0x005B8E clr.w $62b7d0.l */
    }

    r->a[7] += 4u;                                  /* 0x005B94 rts */
    return 0;
}

/* ROM 0x00593C: clear all playfield and text planes (Pb_00580C, Pb_00585C, Pb_005886, Pb_0058B0, Pb_0058DA). */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

int Pb_00055C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->sr |= 0x0700u;                               /* 0x00055C ori.w #$700, sr */
    r->d[0] = 0u;                                   /* 0x000560 moveq #$0, d0 */
    /* 0x000562 movec d0, cacr */
    wr8(m, 0x004A0004u, 0u);                        /* 0x000566 move.b #$0, $4a0004.l */
    wr8(m, 0x004A0014u, 0u);                        /* 0x00056E move.b #$0, $4a0014.l */
    push_long(m, r, r->a[0]);                       /* 0x000576 move.l a0, -(a7) */

    push_long(m, r, 0x0000057Cu);                   /* 0x000578 jsr $5ad2.w */
    if ((rc = sub_005AD2(m, r)) < 0) return rc;
    push_long(m, r, 0x00000580u);                   /* 0x00057C jsr $2d2c.w */
    if ((rc = Pb_002D2C(m, r)) < 0) return rc;
    push_long(m, r, 0x00000584u);                   /* 0x000580 jsr $294c.w */
    if ((rc = Pb_00294C(m, r)) < 0) return rc;
    push_long(m, r, 0x00000588u);                   /* 0x000584 jsr $5964.w */
    if ((rc = Pb_005964(m, r)) < 0) return rc;
    push_long(m, r, 0x0000058Cu);                   /* 0x000588 jsr $593c.w */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    push_long(m, r, 0x00000590u);                   /* 0x00058C jsr $17c4.w */
    if ((rc = Pb_0017C4(m, r)) < 0) return rc;

    r->a[0] = rd32(m, r->a[7]);                     /* 0x000590 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    push_word(m, r, 0x0008u);                       /* 0x000592 move.w #$8, -(a7) */
    push_long(m, r, 0x0061C792u);                   /* 0x000596 move.l #$61c792, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x00059C pea.l (a0) */
    push_long(m, r, 0x000005A2u);                   /* 0x00059E jsr $5688.w */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 0x0Au;                               /* 0x0005A2 lea.l $a(a7), a7 */

    /* 0x0005A6 jmp $5a6.l: capture stops at 0x0005A6 halt loop, SP stays at entry_SP. */
    return 0;
}
