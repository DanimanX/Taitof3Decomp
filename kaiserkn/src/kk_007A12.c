/* ROM 0x007A12: clamp object X position (a2+4) against camera X (a5+0x616A) with margin d1+a2+0x1C, setting edge flags in a2+1 and returning correction in d2. */
#include "kk_auto.h"

int Kk_007A12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];
    uint32_t d2;
    uint32_t cam_x;
    uint16_t hi;

    if ((rd8(m, a5 + 0x75E6u) & 0x80u) != 0u) {                    /* 0x007A12..0x007A18 */
        r->sr &= (uint16_t)~0x04u;                                 /* Z=0 (non-zero byte) */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x007A18 rts */
        return 0;
    }

    hi = (uint16_t)((d1 >> 16) + rd16(m, a2 + 0x1Cu));             /* 0x007A1A..0x007A20 swap d1 ; add.w $1c(a2),d1 ; swap d1 */
    d1 = ((uint32_t)hi << 16) | (d1 & 0xFFFFu);

    d2 = rd32(m, a2 + 4u) - d1;                                    /* 0x007A22..0x007A26 move.l $4(a2),d2 ; sub.l d1,d2 */
    cam_x = rd32(m, a5 + 0x616Au);
    if ((int32_t)d2 <= (int32_t)cam_x) {                           /* 0x007A28 sub.l $616a(a5),d2 ; 0x007A2C ble.b $7a40 */
        d2 -= cam_x;
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x01u));       /* 0x007A40 */
        d2 = (uint32_t)(-(int32_t)d2);                             /* 0x007A46 neg.l d2 */
        if (d2 == 0u)
            r->sr |= 0x04u;
        else
            r->sr &= (uint16_t)~0x04u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x007A48 rts */
        return 0;
    }
    d2 -= cam_x;

    d1 += d1;                                                      /* 0x007A2E add.l d1,d1 */
    d1 = (uint32_t)(-(int32_t)d1);                                 /* 0x007A30 neg.l d1 */
    d1 += 0x01400000u;                                             /* 0x007A32 addi.l #$1400000,d1 */
    if ((int32_t)d2 >= (int32_t)d1) {                              /* 0x007A38 sub.l d1,d2 ; 0x007A3A bge.b $7a4a */
        d2 -= d1;
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x02u));       /* 0x007A4A */
        d2 = (uint32_t)(-(int32_t)d2);                             /* 0x007A50 neg.l d2 */
        if (d2 == 0u)
            r->sr |= 0x04u;
        else
            r->sr &= (uint16_t)~0x04u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x007A52 rts */
        return 0;
    }

    r->sr |= 0x04u;                                                /* Z=1 from moveq #$0,d2 */
    r->d[1] = d1;
    r->d[2] = 0u;                                                  /* 0x007A3C moveq #$0,d2 */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x007A3E rts */
    return 0;
}
