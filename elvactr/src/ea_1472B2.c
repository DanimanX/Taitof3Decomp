/* ROM 0x1472B2: ramp the 233-word line tables the F3 line scroll reads. One of
 * two 20-bit interpolation ramps is generated per call, selected by the word at
 * A5-0x7EC2 (0x40013E), and each step writes the same value into the two tables
 * (0x624630/0x624430 upward, or 0x6247D0/0x6245D0 downward):
 *
 *   1472B2  tst.w A5-0x7EC2 ; bne 1472F4
 *   1472BA  D0 = muls.w ((A4+0x10) - (A4+0x8)), (A4+0x18) ; asl.l #8
 *   1472CA  D1 = (A4+0x18).l asr.l #8
 *   1472E0  D2 = (swap D0) & 0x1FF ; (A3)+ = (A2)+ = D2.w ; D0 -= D1
 *   1472F4  the mirrored ramp, D0 = (A4+0x8) + 0xE8 - (A4+0x10), written
 *           with -(A3) / -(A2)
 * Both loops run D7 = 0xE7 down through 0 and leave D7 = 0xFFFF. */
#include "ea_auto.h"

int Ea_1472B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d7 = r->d[7];
    uint32_t a2, a3;
    uint16_t cnt;

    if (rd16(m, a5 - 0x7EC2u) == 0u) {                /* 0x1472B2 bne 0x1472F4 */
        /* 0x1472BA..0x1472C8: the step and the first sample */
        d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x0010u) - rd16(m, a4 + 0x0008u)));
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0
                        * (int32_t)(int16_t)rd16(m, a4 + 0x0018u));  /* muls.w d1,d0 */
        d0 = d0 << 8;                                  /* 0x1472C8 asl.l #$8,d0 */
        d1 = rd32(m, a4 + 0x0018u);                    /* 0x1472CA */
        d1 = (uint32_t)((int32_t)d1 >> 8);             /* 0x1472CE asr.l #$8,d1 */
        d7 = set_word(d7, 0x00E7u);                    /* 0x1472D0 */
        a3 = 0x00624630u;                              /* 0x1472D4 */
        a2 = 0x00624430u;                              /* 0x1472DA */
        cnt = 0x00E7u;
        do {
            d2 = d0;                                   /* 0x1472E0 move.l d0,d2 */
            d2 = (d2 << 16) | (d2 >> 16);              /* swap d2 */
            d2 = set_word(d2, (uint16_t)(d2 & 0x01FFu)); /* 0x1472E4 andi.w #$1ff */
            wr16(m, a3, (uint16_t)d2);                 /* 0x1472E8 move.w d2,(a3)+ */
            a3 += 2u;
            wr16(m, a2, (uint16_t)d2);                 /* 0x1472EA move.w d2,(a2)+ */
            a2 += 2u;
            d0 = d0 - d1;                              /* 0x1472EC sub.l d1,d0 */
            cnt = (uint16_t)(cnt - 1u);                /* 0x1472EE dbra d7 */
        } while (cnt != 0xFFFFu);
        d7 = set_word(d7, cnt);
    } else {
        /* 0x1472F4..0x147306: the mirrored ramp */
        d0 = set_word(d0, rd16(m, a4 + 0x0008u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x00E8u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x0010u)));
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0
                        * (int32_t)(int16_t)rd16(m, a4 + 0x0018u));
        d0 = d0 << 8;                                  /* 0x147306 asl.l #$8,d0 */
        d1 = rd32(m, a4 + 0x0018u);                    /* 0x147308 */
        d1 = (uint32_t)((int32_t)d1 >> 8);             /* 0x14730C asr.l #$8,d1 */
        d7 = set_word(d7, 0x00E7u);                    /* 0x14730E */
        a3 = 0x006247D0u;                              /* 0x147312 */
        a2 = 0x006245D0u;                              /* 0x147318 */
        cnt = 0x00E7u;
        do {
            d2 = d0;                                   /* 0x14731E */
            d2 = (d2 << 16) | (d2 >> 16);              /* swap d2 */
            d2 = set_word(d2, (uint16_t)(d2 & 0x01FFu)); /* 0x147322 */
            a3 -= 2u;                                  /* 0x147326 move.w d2,-(a3) */
            wr16(m, a3, (uint16_t)d2);
            a2 -= 2u;                                  /* 0x147328 move.w d2,-(a2) */
            wr16(m, a2, (uint16_t)d2);
            d0 = d0 - d1;                              /* 0x14732A sub.l d1,d0 */
            cnt = (uint16_t)(cnt - 1u);                /* 0x14732C dbra d7 */
        } while (cnt != 0xFFFFu);
        d7 = set_word(d7, cnt);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                 /* 0x1472F2/0x147330 rts */
    return 0;
}
