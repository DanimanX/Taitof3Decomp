/* ROM 0x001258: TRAP #9 handler; wake/wait task on semaphore slot arg0 (0..15) with payload arg1. */
#include "pb_auto.h"

int Pb_001258(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d0w, d2w, d3w;
    uint32_t d1, d3, a4;

    r->sr |= 0x0700u;                           /* 0x001258 ori.w #$700, sr */

    r->a[7] = save_sp;                          /* 0x00125C movem.l d0-d3/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    d2w = rd16(m, a5 - 0x29BAu);                /* 0x001260 move.w -$29ba(a5), d2 */
    if (d2w > 0x000Fu) {                        /* 0x001264..0x001268 cmpi.w #$f, d2 ; bhi.w $12ca */
        goto done;
    }

    d3 = rd32(m, save_sp + 0x1Cu);              /* 0x00126C move.l $1c(a7), d3 */
    d3w = (uint16_t)d3;
    if (d3w > 0x000Fu) {                        /* 0x001270..0x001274 cmpi.w #$f, d3 ; bhi.w $12ca */
        goto done;
    }

    a4 = a5 - 0x296Cu;                          /* 0x001278 lea.l -$296c(a5), a4 */
    d3w = (uint16_t)(d3w + d3w);                /* 0x00127C add.w d3, d3 */
    d0w = (uint16_t)(d3w + d3w);                /* 0x00127E..0x001280 move.w d3, d0 ; add.w d0, d0 */

    d1 = rd32(m, a4 - 0x40u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x001282 move.l -$40(a4, d0.w), d1 */
    if ((d1 & (1u << 30)) != 0u) {              /* 0x001286..0x00128A btst #$1e, d1 ; beq.b $12b4 */
        uint32_t mask = 1u << (d2w & 31u);
        uint32_t was_set = d1 & mask;
        d1 &= ~mask;                            /* 0x00128C bclr d2, d1 */
        if (was_set != 0u) {                    /* 0x00128E beq.b $12b4 */
            if ((uint16_t)d1 == 0u) {           /* 0x001290..0x001292 tst.w d1 ; bne.b $12a4 */
                d1 = (d1 >> 16) | (d1 << 16);   /* 0x001294 swap d1 */
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & 0x2000u); /* 0x001296 andi.w #$2000, d1 */
                d1 = (d1 & 0xFFFFFF00u) | (uint8_t)d2w; /* 0x00129A move.b d2, d1 */
                d1 = (d1 >> 16) | (d1 << 16);   /* 0x00129C swap d1 */
                wr32(m, a4 + (uint32_t)(int32_t)(int16_t)d0w, rd32(m, save_sp + 0x20u)); /* 0x00129E move.l $20(a7), (a4, d0.w) */
            }
            wr32(m, a4 - 0x40u + (uint32_t)(int32_t)(int16_t)d0w, d1); /* 0x0012A4 move.l d1, -$40(a4, d0.w) */
            d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x40u + (uint32_t)(int32_t)(int16_t)d3w); /* 0x0012A8 */
            d1 |= mask;                         /* 0x0012AC bset d2, d1 */
            wr16(m, a4 + 0x40u + (uint32_t)(int32_t)(int16_t)d3w, (uint16_t)d1); /* 0x0012AE */
            goto done;                          /* 0x0012B2 bra.b $12ca */
        }
    }

    /* 0x0012B4 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x40u + (uint32_t)(int32_t)(int16_t)d3w); /* 0x0012B4 */
    d1 &= ~(1u << (d2w & 31u));                 /* 0x0012B8 bclr d2, d1 */
    wr16(m, a4 + 0x40u + (uint32_t)(int32_t)(int16_t)d3w, (uint16_t)d1); /* 0x0012BA */
    d0w = (uint16_t)((int16_t)d0w << 2);        /* 0x0012BE asl.w #$2, d0 */
    d2w = (uint16_t)((int16_t)d2w << 2);        /* 0x0012C0 asl.w #$2, d2 */
    d0w = (uint16_t)(d0w + d2w);                /* 0x0012C2 add.w d2, d0 */
    wr32(m, a4 + 0x60u + (uint32_t)(int32_t)(int16_t)d0w, rd32(m, save_sp + 0x20u)); /* 0x0012C4 move.l $20(a7), $60(a4, d0.w) */

done:
    r->d[0] = rd32(m, save_sp + 0u);            /* 0x0012CA movem.l (a7)+, d0-d3/a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->sr = rd16(m, sp);                        /* 0x0012CE rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
