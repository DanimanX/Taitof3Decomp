/* ROM 0x097348: rebuild the local orientation basis of an object whose phase
 * counter A4+0xA4 changed (compared against A4+0xA6).  It integrates the two
 * per-step angle deltas A4+0xA8 / A4+0xAA from the bases 0xCB90 / 0xEA65 into
 * the words A4+0xB4/0xB6, derives their 10-bit sine/cosine (0x00A3F6 /
 * 0x00A454) scaled by 1/16 into A4+0xB8..A4+0xBE, and then fills the six
 * 0x84..0xA0 offset longs from the per-axis coefficients A4+0xAC..0xB2 times
 * the phase count. */
#include "gl_auto.h"

int Gl_097348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, d3;

    /* 0x097348 move.w $a4(a4), d0 ; 0x09734C cmp.w $a6(a4), d0 ;
     * 0x097350 beq.w $974a0 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0xA4u);
    if ((uint16_t)d0 == rd16(m, a4 + 0xA6u)) {
        r->d[0] = d0;                           /* D0 keeps A4+0xA4 in its low word */
        r->a[7] += 4u;                          /* 0x0974A0 rts */
        return 0;
    }

    /* 0x097354 move.l #$cb90, d0 ; 0x09735A move.w $a8(a4), d1 ; 0x09735E ext.l d1 ;
     * 0x097360 move.w $a4(a4), d2 ; 0x097364..0x09736C loop: d0 += d1, d2-- */
    d0 = 0x0000CB90u;
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0xA8u);
    d2 = (uint32_t)(uint16_t)rd16(m, a4 + 0xA4u);
    while ((uint16_t)d2 != 0u) {
        d0 += d1;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
    }
    d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x09736E asr.l #8, d0 */
    wr16(m, a4 + 0xB4u, (uint16_t)d0);          /* 0x097370 */
    d2 = (uint32_t)(uint16_t)d0;                /* 0x097374 move.w d0, d2 */
    r->d[0] = d0;
    push_long(m, r, 0x09737Cu);                 /* 0x097376 jsr $a3f6.l */
    Gl_00A3F6(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 4);     /* 0x09737C asr.l #4, d0 */
    wr16(m, a4 + 0xB8u, (uint16_t)d0);          /* 0x09737E */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;     /* 0x097382 move.w d2, d0 */
    r->d[0] = d0;
    push_long(m, r, 0x09738Au);                 /* 0x097384 jsr $a454.l */
    Gl_00A454(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 4);     /* 0x09738A asr.l #4, d0 */
    wr16(m, a4 + 0xBCu, (uint16_t)d0);          /* 0x09738C */

    /* 0x097390 move.l #$ea65, d0 ; 0x097396 move.w $aa(a4), d1 ; 0x09739A ext.l d1 ;
     * 0x09739C..0x0973A8 loop */
    d0 = 0x0000EA65u;
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0xAAu);
    d2 = (uint32_t)(uint16_t)rd16(m, a4 + 0xA4u);
    while ((uint16_t)d2 != 0u) {
        d0 += d1;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
    }
    d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x0973AA */
    wr16(m, a4 + 0xB6u, (uint16_t)d0);          /* 0x0973AC */
    d2 = (uint32_t)(uint16_t)d0;                /* 0x0973B0 */
    r->d[0] = d0;
    push_long(m, r, 0x0973B8u);                 /* 0x0973B2 jsr $a3f6.l */
    Gl_00A3F6(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 4);     /* 0x0973B8 */
    wr16(m, a4 + 0xBAu, (uint16_t)d0);          /* 0x0973BA */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;     /* 0x0973BE */
    r->d[0] = d0;
    push_long(m, r, 0x0973C6u);                 /* 0x0973C0 jsr $a454.l */
    Gl_00A454(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 4);     /* 0x0973C6 */
    wr16(m, a4 + 0xBEu, (uint16_t)d0);          /* 0x0973C8 */

    /* 0x0973CC move.w #$a, d3 : the 1/1024 shifts below */
    d3 = 0x0000000Au;

    /* --- 0x0973D0: axis A4+0xAC -> longs A4+0x84 / A4+0x88 --- */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xA4u);              /* 0x0973D0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0xACu);              /* 0x0973D4 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x0973D8 muls.w */
    d0 += 0x00000F07u;                                          /* 0x0973DA addi.l */
    d2 = d0;                                                    /* 0x0973E0 move.l d0, d2 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xBEu);              /* 0x0973E2 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x0973E6 muls.w */
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));               /* 0x0973E8 asr.l d3 */
    d0 &= 0xFFFFFF00u;                                          /* 0x0973EA move.b #0, d0 */
    wr32(m, a4 + 0x84u, d0);                                    /* 0x0973EE */
    d0 = d2;                                                    /* 0x0973F2 move.l d2, d0 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xBAu);              /* 0x0973F4 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x0973F8 */
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));               /* 0x0973FA */
    d0 &= 0xFFFFFF00u;                                          /* 0x0973FC */
    wr32(m, a4 + 0x88u, d0);                                    /* 0x097400 */

    /* --- 0x097404: axis A4+0xAE -> A4+0x8C / A4+0x90 --- */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xA4u);
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0xAEu);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 += 0x000010C2u;
    d2 = d0;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xBCu);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));
    d0 &= 0xFFFFFF00u;
    wr32(m, a4 + 0x8Cu, d0);
    d0 = d2;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xB8u);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));
    d0 &= 0xFFFFFF00u;
    wr32(m, a4 + 0x90u, d0);

    /* --- 0x097438: axis A4+0xB0 -> A4+0x94 / A4+0x98 --- */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xA4u);
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0xB0u);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 += 0x00000CA3u;
    d2 = d0;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xBCu);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));
    d0 &= 0xFFFFFF00u;
    wr32(m, a4 + 0x94u, d0);
    d0 = d2;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xB8u);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));
    d0 &= 0xFFFFFF00u;
    wr32(m, a4 + 0x98u, d0);

    /* --- 0x09746C: axis A4+0xB2 -> A4+0x9C / A4+0xA0 --- */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xA4u);
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0xB2u);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 += 0x0000083Du;
    d2 = d0;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xBCu);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));
    d0 &= 0xFFFFFF00u;
    wr32(m, a4 + 0x9Cu, d0);
    d0 = d2;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0xB8u);
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 = (uint32_t)((int32_t)d0 >> (d3 & 0x3Fu));
    d0 &= 0xFFFFFF00u;
    wr32(m, a4 + 0xA0u, d0);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                              /* 0x0974A0 rts */
    return 0;
}
