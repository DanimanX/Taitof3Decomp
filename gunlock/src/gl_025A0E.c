/* ROM 0x025A0E: convert a world position (D0/D1) into sprite-RAM tile
 * coordinates using the scale byte at A5-0x7F34 and the offsets at
 * A5-0x46F2/A5-0x46F0, then probe the 4 neighbouring tile slots in 0x610000
 * until one is free (word at +2 zero). D2 ends as the tested index. */
#include "gl_auto.h"

int Gl_025A0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a2;

    d2 = (d2 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F34u);     /* 0x025A0E move.b -$7f34(a5),d2 */
    if ((d2 & 0xFFu) != 0u) {                           /* 0x025A12 beq.b $25a26 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 & 0x00FFu); /* 0x025A14 andi.w #$ff,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d2); /* 0x025A18 neg.w d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u); /* 0x025A1A addi.w #$100 */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d2); /* 0x025A1E muls.w */
        d0 = (uint32_t)((int32_t)d0 >> 8);              /* 0x025A20 asr.l #8,d0 */
        d1 = (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * (int32_t)(int16_t)(uint16_t)d2); /* 0x025A22 muls.w */
        d1 = (uint32_t)((int32_t)d1 >> 8);              /* 0x025A24 asr.l #8,d1 */
    }
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0068u); /* 0x025A26 addi.w #$68,d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x0098u); /* 0x025A2A addi.w #$98,d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x46F2u)); /* 0x025A2E add.w */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4);     /* 0x025A32 asl.w #4,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x1F00u); /* 0x025A34 andi.w #$1f00,d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + rd16(m, a5 - 0x46F0u)); /* 0x025A38 add.w */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((int16_t)(uint16_t)d1 >> 2);        /* 0x025A3C asr.w #2,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x00FCu); /* 0x025A3E andi.w #$fc,d1 */
    a2 = 0x00610000u;                                   /* 0x025A42 lea.l $610000.l,a2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;             /* 0x025A48 move.w d0,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d1); /* 0x025A4A add.w d1,d2 */
    if (rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 + 2u) != 0u) { /* 0x025A4C tst.w */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 4u); /* 0x025A52 addq.w #4,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x00FCu); /* 0x025A54 andi.w #$fc,d1 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;         /* 0x025A58 move.w d0,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d1); /* 0x025A5A add.w */
        if (rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 + 2u) != 0u) { /* 0x025A5C */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0100u); /* 0x025A62 addi.w #$100 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x1F00u); /* 0x025A66 andi.w #$1f00 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;     /* 0x025A6A move.w d0,d2 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d1); /* 0x025A6C */
            if (rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 + 2u) != 0u) { /* 0x025A6E */
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 4u); /* 0x025A74 subq.w #4,d1 */
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x00FCu); /* 0x025A76 andi.w #$fc */
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1); /* 0x025A7A add.w */
                (void)rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 + 2u); /* 0x025A7C tst.w */
            }
        }
    }
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x025A80 rts */
    return 0;
}
