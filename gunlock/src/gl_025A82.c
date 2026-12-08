/* ROM 0x025A82: convert a world position (D0/D1) into sprite-RAM tile
 * coordinates using the scale byte at A5-0x7F32 and the offsets at
 * A5-0x44F2/A5-0x44F0, then probe the 4 neighbouring tile slots in 0x612000
 * until one is free (word at +2 zero). D2 ends as the tested index. */
#include "gl_auto.h"

int Gl_025A82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a2;

    d2 = (d2 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F32u);     /* 0x025A82 move.b -$7f32(a5),d2 */
    if ((d2 & 0xFFu) != 0u) {                           /* 0x025A86 beq.b $25a9a */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 & 0x00FFu); /* 0x025A88 andi.w #$ff,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d2); /* 0x025A8C neg.w d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + 0x0100u); /* 0x025A8E addi.w #$100 */
        d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)(int16_t)(uint16_t)d2); /* 0x025A92 muls.w */
        d0 = (uint32_t)((int32_t)d0 >> 8);              /* 0x025A94 asr.l #8,d0 */
        d1 = (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * (int32_t)(int16_t)(uint16_t)d2); /* 0x025A96 muls.w */
        d1 = (uint32_t)((int32_t)d1 >> 8);              /* 0x025A98 asr.l #8,d1 */
    }
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0068u); /* 0x025A9A addi.w #$68,d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x0098u); /* 0x025A9E addi.w #$98,d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a5 - 0x44F2u)); /* 0x025AA2 add.w */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4);     /* 0x025AA6 asl.w #4,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x1F00u); /* 0x025AA8 andi.w #$1f00,d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + rd16(m, a5 - 0x44F0u)); /* 0x025AAC add.w */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((int16_t)(uint16_t)d1 >> 2);        /* 0x025AB0 asr.w #2,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x00FCu); /* 0x025AB2 andi.w #$fc,d1 */
    a2 = 0x00612000u;                                   /* 0x025AB6 lea.l $612000.l,a2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;             /* 0x025ABC move.w d0,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d1); /* 0x025ABE add.w d1,d2 */
    if (rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 + 2u) != 0u) { /* 0x025AC0 tst.w */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 4u); /* 0x025AC6 addq.w #4,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x00FCu); /* 0x025AC8 andi.w #$fc,d1 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;         /* 0x025ACC move.w d0,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d1); /* 0x025ACE add.w */
        if (rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 + 2u) != 0u) { /* 0x025AD0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0100u); /* 0x025AD6 addi.w #$100 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x1F00u); /* 0x025ADA andi.w #$1f00 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)d0;     /* 0x025ADE move.w d0,d2 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d1); /* 0x025AE0 */
            if (rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 + 2u) != 0u) { /* 0x025AE2 */
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 4u); /* 0x025AE8 subq.w #4,d1 */
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 & 0x00FCu); /* 0x025AEA andi.w #$fc */
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1); /* 0x025AEE add.w */
                (void)rd16(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 + 2u); /* 0x025AF0 tst.w */
            }
        }
    }
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x025AF4 rts */
    return 0;
}
