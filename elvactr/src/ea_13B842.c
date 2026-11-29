/* ROM 0x13B842: sprite-list pass of a 4-part display object: gated by the
 * word at A5+0x34FE (zero = pass enabled), it walks the four 0x18-byte part
 * records at A4+0x5E and, for every part whose frame index is >= 0x14 (the
 * sibling 0x13B80E does <= 0x13), appends an 0x12-byte entry to the sprite
 * list that A5+0x1D1C points into (growing down) and decrements A5+0x1CFE.
 *
 *   13B842  tst.w A5+0x34FE ; beq 13B84C ; rts        pass disabled -> nothing
 *   13B84C  movem.l d0-d7/a0-a4,-(SP)                  save the 13 registers
 *   13B850  bsr 13B876                                 base coords + tables
 *   13B854  move.w #3,-(SP)                            4-iteration counter
 *   13B858  cmpi.w #0x14,A4+4 ; bcs 13B866             part index < 0x14: skip
 *   13B862  bsr 13B894                                 emit that part
 *   13B866  lea 0x18(A4),A4 ; subq.w #1,(SP) ; bpl
 *   13B86E  addq.w #2,SP ; movem.l (SP)+ ; rts
 *
 * Every register is restored by the movem; only Work RAM changes. */
#include "ea_auto.h"

int Ea_13B842(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1, a2, a3, a4 = r->a[4];
    uint16_t w;

    /* 0x13B842 tst.w $34FE(A5) ; 0x13B846 beq ; 0x13B84A rts */
    if (rd16(m, a5 + 0x34FEu) != 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x13B84C movem.l d0-d7/a0-a4,-(A7): 13 longs, ascending register order */
    sp -= 52u;
    r->a[7] = sp;
    wr32(m, sp + 0u, d0);
    wr32(m, sp + 4u, d1);
    wr32(m, sp + 8u, d2);
    wr32(m, sp + 12u, d3);
    wr32(m, sp + 16u, d4);
    wr32(m, sp + 20u, d5);
    wr32(m, sp + 24u, d6);
    wr32(m, sp + 28u, d7);
    wr32(m, sp + 32u, a0);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);
    wr32(m, sp + 44u, r->a[3]);
    wr32(m, sp + 48u, a4);

    /* 0x13B850 bsr.w 0x13B876: base screen position minus the A5 camera, and
     * the two ROM tables: A1 = 0x13B8FC (per-frame fine offset), A2 = 0x13B904
     * (24 x {long sprite record, word x, word y}); A4 = first part record. */
    w = rd16(m, a4 + 0x1Eu);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
    w = rd16(m, a4 + 0x22u);
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)w;
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));
    a1 = 0x13B8FCu;
    a2 = 0x13B904u;
    a4 = a4 + 0x5Eu;

    /* 0x13B854 move.w #3,-(A7) */
    sp -= 2u;
    r->a[7] = sp;
    wr16(m, sp, 3u);

    /* 0x13B858 .. 0x13B86C: the counter starts at 3 and the bpl continues on
     * 0 too, so the body runs four times (parts at A4+0x5E, +0x76, +0x8E, +0xA6) */
    for (;;) {
        w = rd16(m, a4 + 4u);                  /* 0x13B858 cmpi.w #0x14,$4(A4) */
        if (w >= 0x14u) {                      /* 0x13B85E bcs: < 0x14 skips */
            if ((int16_t)w < 0) {
                /* 0x13B898 bmi: a negative part index emits nothing */
            } else {
                uint16_t w4 = w;

                /* 0x13B89C .. 0x13B8A4: part position = base + per-part delta */
                d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)d0;
                d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)d1;
                d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d2 + rd16(m, a4 + 8u));
                d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d3 + rd16(m, a4 + 0xCu));

                /* 0x13B8A8 .. 0x13B8B4: A2 + index*8 -> {A3, D4, D5} */
                d4 = (d4 & 0xFFFF0000u) | (uint32_t)w4;
                a0 = a2 + ((uint32_t)(int32_t)(int16_t)w4 << 3);
                a3 = rd32(m, a0);
                a0 += 4u;
                d4 = (d4 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);
                a0 += 2u;
                d5 = (d5 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);

                /* 0x13B8B6 .. 0x13B8C8: the A1 second-slot path */
                w = rd16(m, a4 + 2u);
                d6 = (d6 & 0xFFFF0000u) | (uint32_t)w;
                if (w != 0u) {
                    d7 = (d7 & 0xFFFF0000u) | (uint32_t)rd16(m, a3 + 2u);
                    d7 = (d7 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d7 + 1u);
                    d7 = (d7 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d7 << 4);
                    d4 = (d4 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d4 + d7);
                    d4 = (d4 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0u - (uint16_t)d4);
                }

                /* 0x13B8CA .. 0x13B8D4: A1 offsets; brief extension words
                 * 0x6400 and 0x6402 both carry scale 4 (bits 10-9 = 10) */
                d4 = (d4 & 0xFFFF0000u)
                   | (uint32_t)(uint16_t)(d4 + rd16(m, a1 + ((int32_t)(int16_t)d6 << 2)));
                d5 = (d5 & 0xFFFF0000u)
                   | (uint32_t)(uint16_t)(d5 + rd16(m, a1 + 2u + ((int32_t)(int16_t)d6 << 2)));
                d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d2 + d4);
                d3 = (d3 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d3 + d5);

                /* 0x13B8D6 tst.w A5+0x1CFE ; 0x13B8DA beq: list full */
                if (rd16(m, a5 + 0x1CFEu) != 0u) {
                    a0 = rd32(m, a5 + 0x1D1Cu);          /* 0x13B8DC */
                    a0 -= 2u; wr16(m, a0, 0u);           /* 0x13B8E0 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d6); /* 0x13B8E2 */
                    a0 -= 2u; wr16(m, a0, 0x008Cu);      /* 0x13B8E4 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d3); /* 0x13B8E8 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d2); /* 0x13B8EA */
                    a0 -= 2u; wr16(m, a0, 0u);           /* 0x13B8EC */
                    a0 -= 2u; wr16(m, a0, 0u);           /* 0x13B8EE */
                    a0 -= 4u; wr32(m, a0, a3);           /* 0x13B8F0 */
                    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
                    wr32(m, a5 + 0x1D1Cu, a0);           /* 0x13B8F6 */
                }
            }
        }

        a4 += 0x18u;                                       /* 0x13B866 */
        w = (uint16_t)(rd16(m, sp) - 1u);                   /* 0x13B86A subq.w */
        wr16(m, sp, w);
        if ((int16_t)w < 0)
            break;                                         /* 0x13B86C bpl */
    }

    sp += 2u;                                              /* 0x13B86E addq.w */

    /* 0x13B870 movem.l (A7)+,d0-d7/a0-a4: the entry register values */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[7] = sp + 52u + 4u;                                  /* 0x13B874 rts */
    return 0;
}
