/* ROM 0x04602C: bubble attachment sprite for player D6 when state byte
 * A5-0x3280+D6 == 2; places sprite at player X/Y-0x16 and sways X using
 * sine table 0x005D16 indexed by frame counter A5-0x7FFE. */
#include "bb_auto.h"

int Bb_04602C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t d0, q, rem;
    int32_t p;

    if (rd8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)r->d[6]) != 2u) { /* 0x04602C */
        r->a[7] += 4u;                         /* 0x046096 rts */
        return 0;
    }
    wr8(m, a4, 0x84u);                         /* 0x046038 */
    wr16(m, a4 + 6u, rd16(m, a3 + 6u));        /* 0x04603C */
    wr16(m, a4 + 0x0Au, (uint16_t)(rd16(m, a3 + 0x0Au) - 0x16u)); /* 0x046042-0x046048 */
    wr16(m, a4 + 4u, 0x0D6Au);                 /* 0x04604E */
    wr8(m, a4 + 0x0Eu, 0x10u);                 /* 0x046054 */
    wr16(m, a6 + 0x10u, 0x4000u);              /* 0x04605A */
    wr16(m, a4 + 0x12u, (uint16_t)(rd16(m, a3 + 0x12u) - 1u)); /* 0x046060-0x046066 */
    r->d[1] = 0u;                              /* 0x04606C moveq #0,d1 */
    d0 = rd16(m, a5 - 0x7FFEu);                /* 0x04606A-0x04606E */
    q = d0 / 0x28u;
    rem = d0 % 0x28u;                          /* 0x046072 divu.w #$28 */
    d0 = (q << 16) | rem;                      /* 0x046076 swap */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x046078 ext.l */
    d0 <<= 8;                                  /* 0x04607A lsl.l #8 */
    q = d0 / 0x28u;
    rem = d0 % 0x28u;                          /* 0x04607C divu.w #$28 */
    d0 = (rem << 16) | (q & 0xFFu);            /* 0x046080 andi.w #$ff */
    r->d[0] = d0;
    p = (int32_t)(int16_t)rd16(m, 0x005D16u + (uint32_t)(int32_t)(int16_t)d0 * 2u) * 8; /* 0x046084-0x04608C */
    r->d[2] = ((uint32_t)p >> 16) | ((uint32_t)p << 16); /* 0x046090 swap */
    wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) + (uint16_t)r->d[2])); /* 0x046092 */
    r->a[7] += 4u;                             /* 0x046096 rts */
    return 0;
}
