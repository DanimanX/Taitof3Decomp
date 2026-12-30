/* ROM 0x0B25D0: step table-driven XY motion for effect slot at A0 using random table index. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG seed at A5-0x250A (d0 = seed * 7 + 5) and return swapped words in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);                    /* 0x000F1E move.l -$250a(a5), d0 */

    d0 = (uint32_t)((int32_t)d0 * 7);               /* 0x000F22 muls.l #$7, d0 */
    d0 += 5u;                                       /* 0x000F2A addq.l #$5, d0 */
    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

int Pb_0B25D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0;
    uint32_t a1;
    uint32_t a2;
    uint8_t step;

    if (rd8(m, a0 + 3u) == 0u) {                    /* 0x0B25D0..0x0B25D4 tst.b $3(a0) ; bne.b $b25e4 */
        push_long(m, r, 0x000B25DCu);               /* 0x0B25D6 jsr $f1e.l */
        sub_000F1E(m, r);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x0Fu); /* 0x0B25DC andi.b #$f, d0 */
        wr8(m, a0 + 3u, (uint8_t)r->d[0]);          /* 0x0B25E0 move.b d0, $3(a0) */
    }

    d0 = (uint32_t)rd8(m, a0 + 3u);                 /* 0x0B25E4..0x0B25E6 moveq #$0, d0 ; move.b $3(a0), d0 */
    a1 = 0x000B264Au;                               /* 0x0B25EA lea.l $b264a.l, a1 */
    a2 = rd32(m, a1 + d0 * 8u);                     /* 0x0B25F0 movea.l (a1, d0.w * 8), a2 */
    a1 = rd32(m, a1 + 4u + d0 * 8u);                /* 0x0B25F4 movea.l $4(a1, d0.w * 8), a1 */

    d0 = (uint32_t)rd8(m, a0 + 9u);                 /* 0x0B25F8..0x0B25FA moveq #$0, d0 ; move.b $9(a0), d0 */
    step = rd8(m, a2 + d0);                         /* 0x0B25FE move.b (a2, d0.w), d0 */
    d0 = step;
    if (step != 0x40u) {                            /* 0x0B2602..0x0B2606 cmpi.b #$40, d0 ; beq.b $b2614 */
        d0 = (uint16_t)(int16_t)(int8_t)step;       /* 0x0B2608 ext.w d0 */
        wr16(m, a0 + 12u, (uint16_t)(rd16(m, a0 + 12u) + (uint16_t)d0)); /* 0x0B260A add.w d0, $c(a0) */
        wr8(m, a0 + 9u, (uint8_t)(rd8(m, a0 + 9u) + 1u)); /* 0x0B260E addi.b #$1, $9(a0) */
    }

    d0 = (uint32_t)rd8(m, a0 + 11u);                /* 0x0B2614..0x0B2616 moveq #$0, d0 ; move.b $b(a0), d0 */
    step = rd8(m, a1 + d0);                         /* 0x0B261A move.b (a1, d0.w), d0 */
    d0 = step;
    if (step != 0x40u) {                            /* 0x0B261E..0x0B2622 cmpi.b #$40, d0 ; beq.b $b2630 */
        d0 = (uint16_t)(int16_t)(int8_t)step;       /* 0x0B2624 ext.w d0 */
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) + (uint16_t)d0)); /* 0x0B2626 add.w d0, $e(a0) */
        wr8(m, a0 + 11u, (uint8_t)(rd8(m, a0 + 11u) + 1u)); /* 0x0B262A addi.b #$1, $b(a0) */
    }

    {
        uint16_t y = rd16(m, a0 + 14u);             /* 0x0B2630 tst.w $e(a0) */
        if ((int16_t)y >= 0 && y >= 0x00E0u) {      /* 0x0B2634..0x0B263C bmi.b $b2648 ; cmpi.w #$e0, $e(a0) ; bcs.b $b2648 */
            wr8(m, a0 + 0u, 0u);                    /* 0x0B263E clr.b (a0) */
            wr8(m, a0 + 1u, 0u);                    /* 0x0B2640 clr.b $1(a0) */
            wr8(m, a0 + 2u, 0u);                    /* 0x0B2644 clr.b $2(a0) */
        }
    }

    r->d[0] = d0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x0B2648 rts */
    return 0;
}
