/* ROM 0x143494: append one 8-word sprite descriptor to the secondary display
 * list at A5+0x1D04 (downward), from the object pair (A0 = A5-area struct,
 * A1 = A4-relative sprite state):
 *
 *   143494  tst.w (A0) ; bpl -> rts          (A0+0 must have bit 15 set)
 *   14349A  tst.w 8(A1) ; beq -> rts         (no sprite -> nothing)
 *   1434A2  D0.w = word(A0+0x4E)             (sprite type 0..2)
 *   1434A6  A2 = long[0x143510 + D0.w*4]     (pointer table)
 *   1434AE  D2.w = word[0x14351C + D0.w*2]   (tile base word)
 *   1434B6  D0.w = word(A1+0x0E) ; D1.w = word(A1+0x12) ; D3.w = word(A1+0x0A)
 *   1434C2  if D3.w != 0: D0 += word(A4+0x12) ; D1 += word(A4+0x16)
 *                        D4 = word(A5+0x1C9E) - 0x41C ; D1 += D4.w
 *   1434D8  A2 += sign_ext(D3.w)*8 ; D3 = long(A2) ; D0 += word(A2+4)
 *           D1 += word(A2+6) ; D0 -= word(A5+0x1BC4) ; D1 -= word(A5+0x1BC6)
 *   1434EA  if word(A5+0x1CF2) == 0 -> rts    (no room in the list)
 *   1434F0  A3 = long(A5+0x1D04) ; 8 words pushed down:
 *           0, 1, D2.w, D1.w, D0.w, 0, 0, D3
 *           word(A5+0x1CF2)-- ; long(A5+0x1D04) = A3
 *
 * In play the gate word at A0+0 is never negative for these two A5 structs, so
 * the capture forces it (plus the A1/A4 objects and the free-list state). */
#include "ea_auto.h"

int Ea_143494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4];
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint16_t w0, w1, w3;

    if ((int16_t)rd16(m, a0) < 0 && rd16(m, a1 + 8u) != 0) {
        w0 = rd16(m, a0 + 0x4Eu);                  /* 0x1434A2 */
        d0 = (d0 & 0xFFFF0000u) | w0;
        a2 = rd32(m, 0x143510u + (uint32_t)((int32_t)(int16_t)w0 * 4)); /* 0x1434A6 */
        d2 = (d2 & 0xFFFF0000u) |
             rd16(m, 0x14351Cu + (uint32_t)((int32_t)(int16_t)w0 * 2)); /* 0x1434AE */

        w0 = rd16(m, a1 + 0x0Eu);                  /* 0x1434B6 */
        w1 = rd16(m, a1 + 0x12u);                  /* 0x1434BA */
        w3 = rd16(m, a1 + 0x0Au);                  /* 0x1434BE */
        d0 = (d0 & 0xFFFF0000u) | w0;
        d1 = (d1 & 0xFFFF0000u) | w1;
        d3 = (d3 & 0xFFFF0000u) | w3;

        if (w3 != 0u) {                            /* 0x1434C2 beq */
            uint16_t d4w;
            w0 = (uint16_t)(w0 + rd16(m, a4 + 0x12u));  /* 0x1434C6 */
            w1 = (uint16_t)(w1 + rd16(m, a4 + 0x16u));  /* 0x1434CA */
            d4w = (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x041Cu); /* 0x1434CE */
            w1 = (uint16_t)(w1 + d4w);             /* 0x1434D6 */
            d0 = (d0 & 0xFFFF0000u) | w0;
            d1 = (d1 & 0xFFFF0000u) | w1;
            d4 = (d4 & 0xFFFF0000u) | d4w;
        }

        a2 += (uint32_t)((int32_t)(int16_t)w3 * 8); /* 0x1434D8 lea */
        d3 = rd32(m, a2);                          /* 0x1434DC */
        a2 += 4u;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(w0 + rd16(m, a2)); /* 0x1434DE */
        a2 += 2u;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(w1 + rd16(m, a2)); /* 0x1434E0 */
        a2 += 2u;
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)); /* 0x1434E2 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)); /* 0x1434E6 */

        if (rd16(m, a5 + 0x1CF2u) != 0u) {         /* 0x1434EA */
            a3 = rd32(m, a5 + 0x1D04u);            /* 0x1434F0 */
            a3 -= 2u; wr16(m, a3, 0u);             /* 0x1434F4 */
            a3 -= 2u; wr16(m, a3, 1u);             /* 0x1434F6 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d2);   /* 0x1434FA */
            a3 -= 2u; wr16(m, a3, (uint16_t)d1);   /* 0x1434FC */
            a3 -= 2u; wr16(m, a3, (uint16_t)d0);   /* 0x1434FE */
            a3 -= 2u; wr16(m, a3, 0u);             /* 0x143500 */
            a3 -= 2u; wr16(m, a3, 0u);             /* 0x143502 */
            a3 -= 4u; wr32(m, a3, d3);             /* 0x143504 */
            wr16(m, a5 + 0x1CF2u,                  /* 0x143506 subq.w #1 */
                 (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
            wr32(m, a5 + 0x1D04u, a3);             /* 0x14350A */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                 /* 0x14350E rts */
    return 0;
}
