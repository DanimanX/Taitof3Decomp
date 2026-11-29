/* ROM 0x0CD0BC: one animated sprite from the A5+0x1C7E script list:
 *
 *   0CD0BC  if word(A5+0x1BAC) <= 0x898 -> rts      (scroll out of range)
 *   0CD0C4  if word(A5+0x1BAC) >= 0xAE0 -> rts
 *   0CD0CC  if byte(A5+0x1C4A) == 0 -> 0CD0FC       (frozen: no frame step)
 *   0CD0D2  D0.w = word(A5+0x1C82) ; if it != word(A5+0x1C5A)
 *             and word(A5+0x1C5C) >= 0x1E -> rts   (player state mismatch)
 *   0CD0E4  word(A5+0x1C7C)-- ; if still > 0 -> 0CD0FC
 *   0CD0EA  A0 = long(A5+0x1C7E) ; A0 += sign_ext(word(A0+6)) ; store it
 *           word(A5+0x1C7C) = word(A0+4)            (advance the frame record)
 *   0CD0FC  D0.w = 0x1D0 - word(A5+0x1BC4) ; D1.w = 0x410 - word(A5+0x1BC6)
 *           D2 = long[long(A5+0x1C7E)]              (memory-indirect operand)
 *   0CD112  if word(A5+0x1CFE) == 0 -> rts          (sprite queue closed)
 *   0CD118  A0 = long(A5+0x1D1C) ; push 8 words down: 0,0,0x3A,D1,D0,0,0,D2
 *           word(A5+0x1CFE)-- ; long(A5+0x1D1C) = A0
 *
 * The capture forces the scroll window (A5+0x1BAC), the freeze byte and the
 * frame record, so all four exits and the descriptor write are exercised. */
#include "ea_auto.h"

int Ea_0CD0BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t w;

    if ((int16_t)rd16(m, a5 + 0x1BACu) <= (int16_t)0x0898) {   /* 0x0CD0BC */
        r->a[7] += 4u;
        return 0;
    }
    if ((int16_t)rd16(m, a5 + 0x1BACu) >= (int16_t)0x0AE0) {   /* 0x0CD0C4 */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 + 0x1C4Au) != 0u) {                          /* 0x0CD0CC */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x1C82u);       /* 0x0CD0D2 */
        if ((uint16_t)d0 != rd16(m, a5 + 0x1C5Au) &&
            rd16(m, a5 + 0x1C5Cu) >= 0x001Eu) {                /* 0x0CD0D2..DC */
            r->d[0] = d0;
            r->a[7] += 4u;
            return 0;
        }
        w = (uint16_t)(rd16(m, a5 + 0x1C7Cu) - 1u);            /* 0x0CD0E4 */
        wr16(m, a5 + 0x1C7Cu, w);
        if ((int16_t)w <= 0) {                                 /* 0x0CD0E8 bgt */
            a0 = rd32(m, a5 + 0x1C7Eu);                        /* 0x0CD0EA */
            a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + 6u);/* 0x0CD0EE adda.w */
            wr32(m, a5 + 0x1C7Eu, a0);                         /* 0x0CD0F2 */
            wr16(m, a5 + 0x1C7Cu, rd16(m, a0 + 4u));           /* 0x0CD0F6 */
        }
    }
    /* 0x0CD0FC: screen position from the scroll origin */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0x01D0u - rd16(m, a5 + 0x1BC4u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0x0410u - rd16(m, a5 + 0x1BC6u));
    d2 = rd32(m, rd32(m, a5 + 0x1C7Eu));                       /* 0x0CD10C */

    w = rd16(m, a5 + 0x1CFEu);                                 /* 0x0CD112 */
    if (w != 0u) {
        a0 = rd32(m, a5 + 0x1D1Cu);                            /* 0x0CD118 */
        a0 -= 2u; wr16(m, a0, 0u);                             /* 0x0CD11C */
        a0 -= 2u; wr16(m, a0, 0u);                             /* 0x0CD11E */
        a0 -= 2u; wr16(m, a0, 0x003Au);                        /* 0x0CD120 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);                   /* 0x0CD124 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);                   /* 0x0CD126 */
        a0 -= 2u; wr16(m, a0, 0u);                             /* 0x0CD128 */
        a0 -= 2u; wr16(m, a0, 0u);                             /* 0x0CD12A */
        a0 -= 4u; wr32(m, a0, d2);                             /* 0x0CD12C */
        wr16(m, a5 + 0x1CFEu, (uint16_t)(w - 1u));             /* 0x0CD12E */
        wr32(m, a5 + 0x1D1Cu, a0);                             /* 0x0CD132 */
        r->a[0] = a0;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                             /* 0x0CD136 rts */
    return 0;
}
