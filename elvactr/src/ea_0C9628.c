/* ROM 0x0C9628: stage-2 intro trigger table — arms the 0x4095B2 flag block
 * from the A5+0x1BAC timer and swaps the four A5+0x984..0x994 script pointers. */
#include "ea_auto.h"

int Ea_0C9628(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t timer;

    if (rd8(m, a5 + 0x1C59u) == 0) {                 /* 0x0C9628 tst.b/bne */
        wr32(m, a5 - 0x084Eu, rd32(m, a5 - 0x084Eu) & 0xFFFFFE00u);
        wr32(m, a5 - 0x084Au, 0u);                   /* 0x0C9636 clr.l */
        wr32(m, a5 - 0x0846u, 0u);                   /* 0x0C963A clr.l */
        if ((int16_t)rd16(m, a5 + 0x1BACu) > 0x0560) {
            wr8(m, a5 + 0x1C59u, 0xFFu);             /* 0x0C9646 st.b */
            wr32(m, a5 - 0x084Eu, rd32(m, a5 - 0x084Eu) | 0x000001FFu);
            wr32(m, a5 - 0x084Au, 0xFFFFFFFFu);      /* 0x0C9652 */
            wr32(m, a5 - 0x0846u, 0xFFFFFFFFu);      /* 0x0C965A */
        }
    }

    timer = rd16(m, a5 + 0x1BACu);

    if ((int16_t)rd16(m, a5 + 0x1C58u) >= 0 &&       /* 0x0C9662 tst.w/bmi */
        (int16_t)timer >= 0x01D8) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x80u));
        wr16(m, a5 + 0x1BC2u, 0x0001u);              /* 0x0C9676 */
    }

    if ((rd8(m, a5 + 0x1C58u) & 0x40u) == 0 &&       /* 0x0C967C btst.b #6 */
        (int16_t)timer >= 0x0350) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x40u));
        wr16(m, a5 + 0x1BC2u, 0x0001u);              /* 0x0C9692 */
        wr32(m, a5 + 0x0984u, 0x000FC0F6u);          /* 0x0C9698 */
        wr32(m, a5 + 0x0988u, 0x000FC1C8u);
        wr32(m, a5 + 0x098Cu, 0x000FC2B4u);
        wr32(m, a5 + 0x0990u, 0x000FC4DCu);
        wr16(m, a5 + 0x0998u, 0x0000u);              /* 0x0C96B8 */
        wr16(m, a5 + 0x099Au, 0xFDE0u);
        wr16(m, a5 + 0x099Cu, 0x005Cu);
        wr16(m, a5 + 0x099Eu, 0x0100u);
        wr32(m, a5 + 0x0994u, 0x000FCE1Cu);          /* 0x0C96D0 */
    }

    if ((rd8(m, a5 + 0x1C58u) & 0x20u) == 0 &&       /* 0x0C96D8 btst.b #5 */
        (int16_t)timer >= 0x0758) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x20u));
        wr16(m, a5 + 0x1BC2u, 0x0001u);              /* 0x0C96EE */
    }

    if ((rd8(m, a5 + 0x1C58u) & 0x10u) == 0 &&       /* 0x0C96F4 btst.b #4 */
        (int16_t)timer >= 0x0988) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x10u));
        wr16(m, a5 + 0x1BC2u, 0x0001u);              /* 0x0C970A */
    }

    if ((rd8(m, a5 + 0x1C58u) & 0x08u) == 0 &&       /* 0x0C9710 btst.b #3 */
        (int16_t)timer >= 0x09F8) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x08u));
        wr16(m, a5 + 0x1BC2u, 0x0001u);              /* 0x0C9726 */
    }

    if ((rd8(m, a5 + 0x1C58u) & 0x04u) == 0 &&       /* 0x0C972C btst.b #2 */
        (int16_t)timer >= 0x0B48) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x04u));
        wr16(m, a5 + 0x1BC2u, 0x0001u);              /* 0x0C9742 */
    }

    if ((rd8(m, a5 + 0x1C58u) & 0x02u) == 0 &&       /* 0x0C9748 btst.b #1 */
        (int16_t)timer >= 0x0918) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x02u));
        wr16(m, a5 + 0x1BC2u, 0x0001u);              /* 0x0C975E */
        wr32(m, a5 + 0x0984u, 0x000FD0D4u);          /* 0x0C9764 */
        wr32(m, a5 + 0x0988u, 0x000FD19Cu);
        wr32(m, a5 + 0x098Cu, 0x000FD28Eu);
        wr32(m, a5 + 0x0990u, 0x000FD670u);
        wr16(m, a5 + 0x0998u, 0x0060u);              /* 0x0C9784 */
        wr16(m, a5 + 0x099Au, 0xF740u);
        wr16(m, a5 + 0x099Cu, 0x0050u);
        wr16(m, a5 + 0x099Eu, 0x01C8u);
        wr32(m, a5 + 0x0994u, 0x000FEAA8u);          /* 0x0C979C */
    }

    if ((rd8(m, a5 + 0x1C58u) & 0x01u) == 0 &&       /* 0x0C97A4 btst.b #0 */
        (int16_t)timer > 0x0420) {
        wr8(m, a5 + 0x1C58u, (uint8_t)(rd8(m, a5 + 0x1C58u) | 0x01u));
        wr32(m, a5 + 0x0984u, 0x000FEF48u);          /* 0x0C97BA */
        wr32(m, a5 + 0x0988u, 0x000FF036u);
        wr32(m, a5 + 0x098Cu, 0x000FF154u);
        wr32(m, a5 + 0x0990u, 0x000FF584u);
        wr16(m, a5 + 0x0998u, 0x0000u);              /* 0x0C97DA */
        wr16(m, a5 + 0x099Au, 0xFB50u);
        wr16(m, a5 + 0x099Cu, 0x0068u);
        wr16(m, a5 + 0x099Eu, 0x01F0u);
        wr32(m, a5 + 0x0994u, 0x00100454u);          /* 0x0C97F2 */
    }

    r->a[7] += 4u;                                   /* 0x0C97FA rts */
    return 0;
}
