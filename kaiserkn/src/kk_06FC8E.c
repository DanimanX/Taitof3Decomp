/* ROM 0x06FC8E: signed sine/cosine lookup on 256-step angle D0.b using 64-word quarter table at 0x06FCE8. */
#include "kk_auto.h"

int Kk_06FC8E(const f3mem_t *m, f3regs_t *r)
{
    uint8_t angle = (uint8_t)(r->d[0] & 0xFFu);
    uint16_t d0w;
    uint32_t a0;

    if (angle >= 0xC0u) {                                          /* 0x06FC8E cmpi.b #$c0,d0 ; 0x06FC92 bcc.b $6fcd6 */
        d0w = (uint16_t)(angle & 0x3Fu);                           /* 0x06FCD6 andi.w #$3f,d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x06FCDA add.w d0,d0 */
        d0w = (uint16_t)(0u - d0w);                                /* 0x06FCDC neg.w d0 */
        a0 = 0x0006FD68u;                                          /* 0x06FCDE lea.l $6fd68(pc),a0 */
        d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w);       /* 0x06FCE2 move.w (a0,d0.w),d0 */
    } else if (angle >= 0x80u) {                                   /* 0x06FC94 cmpi.b #$80,d0 ; 0x06FC98 bcc.b $6fcc6 */
        /* 0x06FCC6 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(angle & 0x3Fu);
        d0w = (uint16_t)(d0w + d0w);
        a0 = 0x0006FCE8u;
        d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w);
    } else if (angle >= 0x40u) {                                   /* 0x06FC9A cmpi.b #$40,d0 ; 0x06FC9E bcc.b $6fcb2 */
        /* 0x06FCB2 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(angle & 0x3Fu);
        d0w = (uint16_t)(d0w + d0w);
        d0w = (uint16_t)(0u - d0w);
        a0 = 0x0006FD68u;
        d0w = (uint16_t)(0u - rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w));
    } else {
        /* 0x06FCA0 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(angle & 0x3Fu);
        d0w = (uint16_t)(d0w + d0w);
        a0 = 0x0006FCE8u;
        d0w = (uint16_t)(0u - rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w));
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x06FCE6 rts */
    return 0;
}
