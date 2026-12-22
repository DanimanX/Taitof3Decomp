/* ROM 0x04D0B6: attenuate D0.w+1 RGB longs from A2 to A0 by subtracting 1/4 and 1/16 (to 11/16) per lower 3 bytes, then queue palette DMA via 0x002CC2. */
#include "kk_auto.h"

/* ROM 0x002CC2: allocate a free 18-byte DMA/task slot in A5-0x28C..+0x12*15 and queue callback 0x002DB2 with (D0, A0, A1). */
static int sKk_002CC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x028Cu;                                    /* 0x002C9A lea.l -$28c(a5),a0 */
    uint16_t d1w = 15u;                                            /* 0x002C9E moveq #$f,d1 */
    uint32_t saved_a0 = r->a[0];
    uint32_t saved_a1 = r->a[1];
    uint8_t found = 0u;

    /* 0x002CC2 bsr.b $2c92 ; 0x002C92..0x002C98 save a0-a1 on stack */
    push_long(m, r, saved_a1);
    push_long(m, r, saved_a0);
    wr32(m, r->a[7] - 4u, 0x00002CC4u);

    for (;;) {
        if (rd32(m, a0) == 0u) {                                   /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1u;
            break;
        }
        a0 += 0x12u;                                               /* 0x002CA4 lea.l $12(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1,$2ca0 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    if (found == 0u) {
        /* 0x002C8C..0x002C90 (no capture reaches it yet, not counted) */
        r->a[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[1] = d1w;
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a0 + 6u, r->d[0]);                                     /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, a0 + 0x0Au, rd32(m, r->a[7] + 0u));                    /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, a0 + 0x0Eu, rd32(m, r->a[7] + 4u));                    /* 0x002C78 move.l $4(a7),$e(a0) */

    /* 0x002C7E bsr.b $2cae */
    wr32(m, r->a[7] - 4u, 0x00002C80u);
    a0 += 4u;                                                      /* 0x002CAE addq.l #$4,a0 */
    d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);                  /* 0x002CB0..0x002CB4 move.w -$16c(a5),d1 ; addq.w #1,d1 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        /* 0x002CB8 (no capture reaches it yet, not counted) */
        d1w = 1u;
    }
    wr16(m, a5 - 0x016Cu, d1w);                                    /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, a0, d1w);                                              /* 0x002CBE move.w d1,(a0) */

    wr32(m, a0 - 4u, 0x00002DB2u);                                 /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}

static uint32_t scale_rgb_11_16(uint32_t d1, uint32_t *d2_out)
{
    uint32_t d2 = *d2_out;
    uint8_t d2b;
    uint8_t b;
    int i;

    for (i = 0; i < 3; i++) {
        d2b = (uint8_t)(d1 & 0xFFu);
        d2b >>= 2;                                                 /* lsr.b #$2,d2 */
        b = (uint8_t)((uint8_t)d1 - d2b);                          /* sub.b d2,d1 */
        d2b >>= 2;                                                 /* lsr.b #$2,d2 */
        b = (uint8_t)(b - d2b);                                    /* sub.b d2,d1 */
        d1 = (d1 & 0xFFFFFF00u) | b;
        d2 = (d2 & 0xFFFFFF00u) | d2b;
        if (i < 2) {
            d1 = (d1 >> 8) | (d1 << 24);                           /* ror.l #$8,d1 */
        } else {
            d1 = (d1 >> 16) | (d1 << 16);                          /* swap d1 */
        }
    }
    *d2_out = d2;
    return d1;
}

int Kk_04D0B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[0];                                         /* 0x04D0B6 lea.l (a0),a3 */
    uint16_t d3w = (uint16_t)r->d[0];                              /* 0x04D0B8 move.w d0,d3 */
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];

    do {
        d1 = rd32(m, a2);                                          /* 0x04D0BA move.l (a2)+,d1 */
        a2 += 4u;
        d1 = scale_rgb_11_16(d1, &d2);                             /* 0x04D0BC..0x04D0E0 */
        wr32(m, a3, d1);                                           /* 0x04D0E2 move.l d1,(a3)+ */
        a3 += 4u;
        d3w = (uint16_t)(d3w - 1u);                                /* 0x04D0E4 dbra d3,$4d0ba */
    } while (d3w != 0xFFFFu);                                      /* 0x04D0E8 bra.w $4d19c */

    r->a[2] = a2;
    r->a[3] = a3;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = set_word(r->d[3], d3w);

    r->d[0] &= 0x0000FFFFu;                                        /* 0x04D19C..0x04D1A0 swap d0 ; clr.w d0 ; swap d0 */
    push_long(m, r, 0x0004D1A6u);                                  /* 0x04D1A2 jsr $2cc2.w */
    sKk_002CC2(m, r);
    if (r->d[1] != 0u) {                                           /* 0x04D1A6 beq.b $4d1b4 */
        push_word(m, r, 0x0001u);                                  /* 0x04D1A8 move.w #$1, -(a7) */
        push_long(m, r, 0x0004D1B0u);                              /* 0x04D1AC jsr $a86.w: the task goes on in Kk_04D176 at 0x04D1B0 */
        r->pc = 0x00000A86u;
        return 0;
    }

    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x04D1B4 rts */
    return 0;
}
