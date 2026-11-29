/* ROM 0x13AF58: integrate up to four 0x18-byte particle records that start at
 * A4+0x5E. A record whose state word +4 is in 6..0x13 (open) gets its two
 * position longs (+8/+0xC) advanced by the velocity longs at +0x10/+0x14, its
 * +0x14 velocity accelerated by the per-state long table at 0x13AFBE, the
 * velocity clamped at 0xFFFC0000 and the state killed (0xFFFF) once the Y
 * position word +0xC drops to 0xF718 or below.
 *
 *   13AF58  A0 = A4+0x5E, D0 = 3 (dbra counter)
 *   13AF60  D1 = record state; outside 6..0x13 the record is skipped
 *   13AF74  +8 += +0x10, +0xC += +0x14, +0x14 += table[state], clamp, kill
 *   13AFB4  next record (+0x18) */
#include "ea_auto.h"

int Ea_13AF58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x5Eu;                     /* 0x13AF58 lea.l $5e(a4),a0 */
    uint32_t d0 = set_word(r->d[0], 3u);               /* 0x13AF5C move.w #$3,d0 */
    uint32_t d1 = r->d[1], d2 = r->d[2];

    for (;;) {
        d1 = set_word(d1, rd16(m, a0 + 0x04u));        /* 0x13AF60 move.w $4(a0),d1 */
        if (!((int16_t)d1 <= 5 || (int16_t)d1 >= 0x14)) { /* 0x13AF64 ble / 0x13AF6C bge */
            d2 = rd32(m, a0 + 0x10u);                  /* 0x13AF74 move.l $10(a0),d2 */
            wr32(m, a0 + 0x08u, rd32(m, a0 + 0x08u) + d2); /* 0x13AF78 add.l d2,$8(a0) */
            d2 = rd32(m, a0 + 0x14u);                  /* 0x13AF7C move.l $14(a0),d2 */
            wr32(m, a0 + 0x0Cu, rd32(m, a0 + 0x0Cu) + d2); /* 0x13AF80 add.l d2,$c(a0) */
            /* 0x13AF84 move.l $13afbe(pc,d1.w),d1 (brief ext 0x1438: D1.w, scale 4) */
            d1 = rd32(m, 0x13AFBEu + (uint32_t)(int16_t)(uint16_t)d1 * 4u);
            wr32(m, a0 + 0x14u, rd32(m, a0 + 0x14u) + d1); /* 0x13AF8C add.l d1,$14(a0) */
            if ((int32_t)rd32(m, a0 + 0x14u) < -0x40000)   /* 0x13AF90 cmpi.l ; bge */
                wr32(m, a0 + 0x14u, 0xFFFC0000u);      /* 0x13AF9C move.l #$fffc0000 */
            if ((int16_t)rd16(m, a0 + 0x0Cu) <= -0x8E8)    /* 0x13AFA4 cmpi.w #$f718 ; bgt */
                wr16(m, a0 + 0x04u, 0xFFFFu);          /* 0x13AFAE move.w #$ffff,$4(a0) */
        }
        a0 += 0x18u;                                   /* 0x13AFB4 lea.l $18(a0),a0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x13AFB8 dbra d0,$13af60 */
        if ((uint16_t)d0 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                            /* 0x13AFBC rts */
    return 0;
}
