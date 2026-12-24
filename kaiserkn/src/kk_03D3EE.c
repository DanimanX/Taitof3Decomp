/* ROM 0x03D3EE: allocate a slot in A5+0x4488..0x4507 for effect D0.w at (D2.w, D3.w), decrementing other active slots. */
#include "kk_auto.h"

/* ROM 0x0211F6: allocate a slot in A5+0x3FEE for hit effect. */
static void sKk_0211F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d1w;
    int16_t d3w;

    if ((rd8(m, a5 + 0x3161u) & 0x04u) == 0u) {                    /* 0x0211F6..0x0211FC */
        /* not counted: impossible, the only call (0x03D408) comes after the test of the same bit at 0x03D3EE, with nothing written in between but the stack */
        { r->a[7] += 4u; return; }
    }

    a0 = a5 + 0x3FEEu;                                             /* 0x0211FE */
    d1w = 9u;                                                      /* 0x021202 */
    for (;;) {
        if (rd16(m, a0) == 0u) {                                   /* 0x021206..0x021208 */
            break;
        }
        a0 += 0x14u;                                               /* 0x02120A */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x02120E */
        if (d1w == 0xFFFFu) {
            r->d[1] = set_word(r->d[1], d1w);
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x021212 */
            return;
        }
    }

    wr16(m, a0, (uint16_t)r->d[0]);                                /* 0x021214 */
    wr32(m, a0 + 4u, 0u);                                          /* 0x021216 */
    wr16(m, a0 + 4u, (uint16_t)r->d[2]);                           /* 0x02121A */
    wr32(m, a0 + 8u, 0u);                                          /* 0x02121E */
    d3w = (int16_t)(uint16_t)r->d[3];
    wr16(m, a0 + 8u, (uint16_t)d3w);                               /* 0x021222..0x021226 */
    if (d3w <= 0) {
        wr16(m, a0 + 8u, 0x0008u);                                 /* 0x021228 */
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x02122E */
}

int Kk_03D3EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0, a1;
    uint16_t d1w;

    if ((rd8(m, a5 + 0x3161u) & 0x04u) != 0u) {                    /* 0x03D3EE..0x03D3F4 btst.b #$2,$3161(a5) ; beq.b $3d410 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0xFFE8u));             /* 0x03D3F6 */
        if (rd8(m, 0x0003D3EEu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) != 0u) { /* 0x03D3FA..0x03D3FE */
            push_long(m, r, d0);                                   /* 0x03D400 */
            d0 = (d0 << 16) | (d0 >> 16);                          /* 0x03D402 */
            d0 = set_word(d0, (uint16_t)(-(int16_t)(uint16_t)d0));  /* 0x03D404 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 2u));       /* 0x03D406 */
            r->d[0] = d0;
            push_long(m, r, 0x0003D40Eu);                          /* 0x03D408 */
            sKk_0211F6(m, r);
            d0 = rd32(m, r->a[7]);                                 /* 0x03D40E */
            r->a[7] += 4u;
        }
    }

    a0 = a5 + 0x4488u;                                             /* 0x03D410 lea.l $4488(a5),a0 */
    d1w = 7u;                                                      /* 0x03D414 moveq #$7,d1 */
    for (;;) {
        uint16_t v = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x03D416 subq.w #$1,(a0) */
        wr16(m, a0, v);
        if ((int16_t)v < 0) {                                      /* 0x03D418 bmi.b $3d424 */
            break;
        }
        a0 += 0x10u;                                               /* 0x03D41A..0x03D422 */
        d1w = (uint16_t)(d1w - 1u);
        if (d1w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1w;                                             /* moveq cleared the high word */
            r->a[0] = a0;
            r->a[7] += 4u;
            return 0;
        }
    }

    wr16(m, a0, 0x0007u);                                          /* 0x03D424 move.w #$7,(a0) */
    wr16(m, a0 + 2u, (uint16_t)r->d[2]);                           /* 0x03D428 move.w d2,$2(a0) */
    wr16(m, a0 + 4u, (uint16_t)r->d[3]);                           /* 0x03D42C move.w d3,$4(a0) */
    a1 = rd32(m, 0x0003D376u +                                     /* 0x03D430 movea.l $ff44(pc,d0.w*4),a1 */
              (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    wr16(m, a0 + 6u, rd16(m, a1));                                 /* 0x03D436 move.w (a1)+,$6(a0) */
    a1 += 2u;
    wr16(m, a0 + 0xCu, rd16(m, a1));                               /* 0x03D43A move.w (a1)+,$c(a0) */
    a1 += 2u;
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03D43E swap d0 */
    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) ^ (uint8_t)d0));     /* 0x03D440 eor.b d0,$6(a0) */
    wr32(m, a0 + 8u, a1);                                          /* 0x03D444 move.l a1,$8(a0) */
    wr8(m, a0 + 0xEu, 0u);                                         /* 0x03D448 clr.b $e(a0) */

    for (;;) {                                                     /* 0x03D44C bra.b $3d454 */
        a0 += 0x10u;                                               /* 0x03D454 lea.l $10(a0),a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x03D458 dbra d1,$3d44e */
        if (d1w == 0xFFFFu) {
            break;
        }
        if ((int16_t)rd16(m, a0) >= 0) {                           /* 0x03D44E..0x03D450 tst.w (a0) ; bmi.b $3d454 */
            wr16(m, a0, (uint16_t)(rd16(m, a0) - 1u));             /* 0x03D452 */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1w;                                             /* moveq cleared the high word */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x03D45C rts */
    return 0;
}
