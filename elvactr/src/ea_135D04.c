/* ROM 0x135D04: queue the two 0x9E/0x9D display entries of the object in A0.
 * D1.w picks one of the four picture longs at 0x135D84 (the object's live word at
 * A0 forces 3 when it is not negative, otherwise its A0+0x4E phase & 3) and the
 * A5+0x6104 selector plus that phase index the attribute words at 0x135D94. */
#include "ea_auto.h"

int Ea_135D04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1, d2, d3 = r->d[3], a0 = r->a[0];

    d1 = 0x00000003u;                                   /* 0x135D04 moveq #3,d1 */
    if ((int16_t)rd16(m, a0) >= 0)                      /* 0x135D08 bpl.w */
        goto L_135D14;
    d1 = set_word(d1, (uint16_t)(rd16(m, a0 + 0x004Eu) & 0x0003u)); /* 0x135D0C/0x135D10 */

L_135D14:
    d2 = set_word(r->d[2], (uint16_t)d1);               /* 0x135D14 move.w d1,d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 3));   /* 0x135D16 lsl.w #3 */
    d3 = set_word(d3, rd16(m, a5 - 0x6104u));           /* 0x135D18 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 & 7u));   /* 0x135D1C andi.w #$7 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3)); /* 0x135D20 add.w */

    if (rd16(m, a5 + 0x1CF0u) != 0u) {                  /* 0x135D22 beq */
        a0 = rd32(m, a5 + 0x1D00u);                     /* 0x135D28 */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D2C clr.w */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D2E clr.w */
        a0 -= 2u; wr16(m, a0,                          /* 0x135D30 $135d94(pc,d2.w*2) */
                       rd16(m, 0x00135D94u
                            + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 2u));
        a0 -= 2u; wr16(m, a0, 0x009Eu);                 /* 0x135D38 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);            /* 0x135D3C */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D3E clr.w */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D40 clr.w */
        a0 -= 4u; wr32(m, a0,                           /* 0x135D42 $135d84(pc,d1.w*4) */
                       rd32(m, 0x00135D84u
                            + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u));
        wr16(m, a5 + 0x1CF0u,                           /* 0x135D4A */
             (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);                      /* 0x135D4E */
    }

    if (rd16(m, a5 + 0x1CF0u) != 0u) {                  /* 0x135D52 beq */
        a0 = rd32(m, a5 + 0x1D00u);                     /* 0x135D58 */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D5C clr.w */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D5E clr.w */
        a0 -= 2u; wr16(m, a0,                          /* 0x135D60 $135d94(pc,d2.w*2) */
                       rd16(m, 0x00135D94u
                            + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 2u));
        a0 -= 2u; wr16(m, a0, 0x009Du);                 /* 0x135D68 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);            /* 0x135D6C */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D6E clr.w */
        a0 -= 2u; wr16(m, a0, 0u);                      /* 0x135D70 clr.w */
        a0 -= 4u; wr32(m, a0,                           /* 0x135D72 $135d84(pc,d1.w*4) */
                       rd32(m, 0x00135D84u
                            + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u));
        wr16(m, a5 + 0x1CF0u,                           /* 0x135D7A */
             (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);                      /* 0x135D7E */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
