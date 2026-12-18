/* ROM 0x0075F8: clamp object X via 0x007A12 and populate 5-word sprite/hitbox entry at (a0) from (a1), (a2), (a3). */
#include "kk_auto.h"

/* ROM 0x007A12: clamp object X position (a2+4) against camera X (a5+0x616A) with margin d1+a2+0x1C, setting edge flags in a2+1 and returning correction in d2. */
static int sub_007A12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];
    uint32_t d2;
    uint32_t cam_x;
    uint16_t hi;

    if ((rd8(m, a5 + 0x75E6u) & 0x80u) != 0u) {                    /* 0x007A18 (no capture reaches it yet, not counted) */
        r->sr &= (uint16_t)~0x04u;
        r->a[7] += 4u;
        return 0;
    }

    hi = (uint16_t)((d1 >> 16) + rd16(m, a2 + 0x1Cu));             /* 0x007A1A..0x007A20 swap d1 ; add.w $1c(a2),d1 ; swap d1 */
    d1 = ((uint32_t)hi << 16) | (d1 & 0xFFFFu);

    d2 = rd32(m, a2 + 4u) - d1;                                    /* 0x007A22..0x007A26 move.l $4(a2),d2 ; sub.l d1,d2 */
    cam_x = rd32(m, a5 + 0x616Au);
    if ((int32_t)d2 <= (int32_t)cam_x) {                           /* 0x007A40 (no capture reaches it yet, not counted) */
        d2 -= cam_x;
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x01u));
        d2 = (uint32_t)(-(int32_t)d2);
        if (d2 == 0u)
            r->sr |= 0x04u;
        else
            r->sr &= (uint16_t)~0x04u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[7] += 4u;
        return 0;
    }
    d2 -= cam_x;

    d1 += d1;                                                      /* 0x007A2E add.l d1,d1 */
    d1 = (uint32_t)(-(int32_t)d1);                                 /* 0x007A30 neg.l d1 */
    d1 += 0x01400000u;                                             /* 0x007A32 addi.l #$1400000,d1 */
    if ((int32_t)d2 >= (int32_t)d1) {                              /* 0x007A4A (no capture reaches it yet, not counted) */
        d2 -= d1;
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x02u));
        d2 = (uint32_t)(-(int32_t)d2);
        if (d2 == 0u)
            r->sr |= 0x04u;
        else
            r->sr &= (uint16_t)~0x04u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[7] += 4u;
        return 0;
    }

    r->sr |= 0x04u;
    r->d[1] = d1;
    r->d[2] = 0u;                                                  /* 0x007A3C moveq #$0,d2 */
    r->a[7] += 4u;                                                 /* 0x007A3E rts */
    return 0;
}

int Kk_0075F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d0_w;
    uint16_t d1_w;

    if (rd8(m, a5 + 0x3C24u) != 0u) {                              /* 0x0075F8 tst.b $3c24(a5) ; 0x0075FC beq.b $7600 */
        r->a[7] += 4u;                                             /* 0x0075FE rts */
        return 0;
    }

    r->d[1] = 0x00120000u;                                         /* 0x007600 move.l #$120000,d1 */
    push_long(m, r, 0x0000760Au);                                  /* 0x007606 jsr $7a12(pc) */
    if (sub_007A12(m, r) < 0)
        return -1;
    if ((r->sr & 0x04u) == 0u)                                     /* 0x00760C (no capture reaches it yet, not counted) */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[2]);

    d0_w = (uint16_t)(rd16(m, a1) + rd16(m, a3 + 0x16u));          /* 0x007610..0x007612 move.w (a1),d0 ; add.w $16(a3),d0 */
    wr16(m, a0, d0_w);                                             /* 0x007616 move.w d0,(a0)+ */
    a0 += 2u;

    d0_w = rd16(m, a1 + 4u);                                       /* 0x007618 move.w $4(a1),d0 */
    if (d0_w == 0x7000u) {                                         /* 0x00762E (no capture reaches it yet, not counted) */
        d0_w = (uint16_t)(rd16(m, a3 + 4u) - rd16(m, a2 + 4u));
    } else if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {               /* 0x00762A (no capture reaches it yet, not counted) */
        d0_w = (uint16_t)(-(int16_t)d0_w);
    }

    wr16(m, a0, d0_w);                                             /* 0x007636 move.w d0,(a0)+ */
    a0 += 2u;
    d0_w = (uint16_t)(d0_w + rd16(m, a2 + 4u));                    /* 0x007638 add.w $4(a2),d0 */
    wr16(m, a2 + 0xAEu, d0_w);                                     /* 0x00763C move.w d0,$ae(a2) */

    d0_w = rd16(m, a1 + 6u);                                       /* 0x007640 move.w $6(a1),d0 */
    wr16(m, a0, d0_w);                                             /* 0x007644 move.w d0,(a0)+ */
    a0 += 2u;
    wr16(m, a0, rd16(m, a3 + 0x10u));                              /* 0x007646 move.w $10(a3),(a0)+ */
    a0 += 2u;

    d0_w = (uint16_t)(rd16(m, a3 + 0x12u) | rd16(m, a2 + 0x0Cu));  /* 0x00764A..0x00764E move.w $12(a3),d0 ; or.w $c(a2),d0 */
    d1_w = rd16(m, a1 + 2u);                                       /* 0x007652 move.w $2(a1),d1 */
    d0_w ^= d1_w;                                                  /* 0x007656 eor.w d1,d0 */
    wr16(m, a0, d0_w);                                             /* 0x007658 move.w d0,(a0) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0_w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1_w;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x00765A rts */
    return 0;
}
