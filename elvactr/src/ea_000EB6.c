/* ROM 0x000EB6: allocate a palette-ramp block through 0x0D54 - stack args are
 * (8,A6) = source ramp in ROM (A0), (0xC,A6) = base value, (0x10,A6) = shift,
 * (0x14,A6) = step count, with A1 pointing at the ROM ramp 0x0F60. Returns the
 * slot address in D0 (0xFFFFFFFF when the 0x416180 pool is full or the count
 * is zero). */
#include "ea_auto.h"

/* 0x000D54: find a free 6-byte record in the 32-entry pool at 0x416180, claim
 * it with (D2.w count, 1<<D1.w mask, D0.w base) and fill it through 0x0D9C
 * from the ramp at A1. A0 = the record, or -1 when the pool is full or the
 * count is zero. Everything but A0 is preserved. */
static void Sub_000D54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = 0x00416180u;
    uint16_t d6 = 0x0000u, d7 = 0x001Fu;
    uint32_t d0s = r->d[0], d1s = r->d[1], d2s = r->d[2], d3s = r->d[3];
    uint32_t d4s = r->d[4], d5s = r->d[5], d6s = r->d[6], d7s = r->d[7];
    uint32_t a1s = r->a[1], a2s = r->a[2], a3s = r->a[3];
    uint32_t base;

    /* 0x000D54 ori.w #$700,sr : interrupt mask only, not modelled. */

    /* 0x000D58 movem.l d0-d7/a1-a3,-(a7): A0 is NOT saved (it is an input). */
    base = sp - 44u;
    r->a[7] = base;
    wr32(m, base + 0x00u, d0s);                    /* D0 .. D7 */
    wr32(m, base + 0x04u, d1s);
    wr32(m, base + 0x08u, d2s);
    wr32(m, base + 0x0Cu, d3s);
    wr32(m, base + 0x10u, d4s);
    wr32(m, base + 0x14u, d5s);
    wr32(m, base + 0x18u, d6s);
    wr32(m, base + 0x1Cu, d7s);
    wr32(m, base + 0x20u, a1s);                    /* A1 .. A3 */
    wr32(m, base + 0x24u, a2s);
    wr32(m, base + 0x28u, a3s);

    for (;;) {
        if (rd16(m, a3) != 0u) {                   /* 0x000D66 tst.w (a3) */
            d6 = (uint16_t)(d6 + 0x0300u);         /* 0x000D82 addi.w #$300,d6 */
            a3 += 6u;                              /* 0x000D86 lea $6(a3),a3 */
            if ((uint16_t)--d7 != 0xFFFFu)         /* 0x000D8A dbra d7,$D66 */
                continue;
            r->a[0] = 0xFFFFFFFFu;                 /* 0x000D8E suba.l a0,a0 / subq.l #1 */
            break;
        }
        wr16(m, a3, (uint16_t)d2s);                /* 0x000D6A move.w d2,(a3) */
        if ((uint16_t)d2s == 0u) {                 /* 0x000D6C beq.b $D8E */
            r->a[0] = 0xFFFFFFFFu;
            break;
        }
        r->d[5] = set_word(r->d[5],                 /* 0x000D6E/0x000D70 lsl.w d1,d5 */
                           (uint16_t)(1u << (d1s & 0x3Fu)));
        wr16(m, a3 + 0x02u, (uint16_t)r->d[5]);    /* 0x000D72 */
        wr16(m, a3 + 0x04u, (uint16_t)d0s);        /* 0x000D76 move.w d0,$4(a3) */
        r->d[6] = set_word(r->d[6], d6);           /* the loop index goes in D6 */
        push_long(m, r, 0x000D7Eu);                /* 0x000D7A jsr $D9C(pc) */
        Ea_000D9C(m, r);
        r->a[0] = a3;                              /* 0x000D7E movea.l a3,a0 */
        break;
    }

    r->d[0] = rd32(m, base + 0x00u);               /* 0x000D92 movem.l (a7)+ */
    r->d[1] = rd32(m, base + 0x04u);
    r->d[2] = rd32(m, base + 0x08u);
    r->d[3] = rd32(m, base + 0x0Cu);
    r->d[4] = rd32(m, base + 0x10u);
    r->d[5] = rd32(m, base + 0x14u);
    r->d[6] = rd32(m, base + 0x18u);
    r->d[7] = rd32(m, base + 0x1Cu);
    r->a[1] = rd32(m, base + 0x20u);
    r->a[2] = rd32(m, base + 0x24u);
    r->a[3] = rd32(m, base + 0x28u);
    r->a[7] = sp;                                  /* 0x000D96/0x000D9A rts */
}

int Ea_000EB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6, fsp;

    r->a[7] -= 4u;                                 /* 0x000EB6 link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    a6 = r->a[6];

    r->a[7] -= 16u;                                /* 0x000EBA movem.l d1-d2/a0-a1 */
    wr32(m, r->a[7] + 0x00u, r->d[1]);
    wr32(m, r->a[7] + 0x04u, r->d[2]);
    wr32(m, r->a[7] + 0x08u, r->a[0]);
    wr32(m, r->a[7] + 0x0Cu, r->a[1]);
    fsp = r->a[7];

    r->a[0] = rd32(m, a6 + 0x08u);                 /* 0x000EBE movea.l $8(a6),a0 */
    r->d[0] = rd32(m, a6 + 0x0Cu);                 /* 0x000EC2 move.l $c(a6),d0 */
    r->d[1] = rd32(m, a6 + 0x10u);                 /* 0x000EC6 move.l $10(a6),d1 */
    r->d[2] = rd32(m, a6 + 0x14u);                 /* 0x000ECA move.l $14(a6),d2 */
    r->a[1] = 0x00000F60u;                         /* 0x000ECE lea $F60(pc),a1 */

    push_long(m, r, 0x000ED6u);                    /* 0x000ED2 jsr $D54.w */
    Sub_000D54(m, r);

    r->d[0] = r->a[0];                             /* 0x000ED6 move.l a0,d0 */

    r->d[1] = rd32(m, fsp + 0x00u);                /* 0x000ED8 movem.l (a7)+ */
    r->d[2] = rd32(m, fsp + 0x04u);
    r->a[0] = rd32(m, fsp + 0x08u);
    r->a[1] = rd32(m, fsp + 0x0Cu);
    r->a[7] = fsp + 16u;

    r->a[6] = rd32(m, r->a[7]);                    /* 0x000EDC unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x000EDE rts */
    return 0;
}
