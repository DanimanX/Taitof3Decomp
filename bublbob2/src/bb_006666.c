/* ROM 0x006666: negate D4.w, scale D2.w/D3.w/D4.w/D5.w down until
 * D4.w and D5.w have bit 15 set after subtracting 0x100, then return the
 * two-stage table byte (0x0086E0 then 0x00A6A0) in D0. */
#include "bb_auto.h"

int Bb_006666(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint16_t d4 = (uint16_t)(-(int16_t)(uint16_t)r->d[4]); /* 0x006666 neg.w d4 */
    uint16_t d5 = d4;                          /* 0x006668 move.w d4,d5 */
    uint32_t d0;

    if (d5 & 0x8000u)                          /* 0x00666A bpl */
        d5 = (uint16_t)(-(int16_t)d5);         /* 0x00666C neg.w d5 */
    for (;;) {
        if (((uint16_t)(d4 - 0x0100u) & 0x8000u) == 0u || /* 0x00666E cmpi.w #$100,d4 ; bpl */
            ((uint16_t)(d5 - 0x0100u) & 0x8000u) == 0u) { /* 0x006674 cmpi.w #$100,d5 ; bmi */
            d2 = (uint16_t)((int16_t)d2 >> 1); /* 0x00667A asr.w #1,d2 */
            d3 = (uint16_t)((int16_t)d3 >> 1); /* 0x00667C asr.w #1,d3 */
            d4 >>= 1;                          /* 0x00667E lsr.w #1,d4 */
            d5 >>= 1;                          /* 0x006680 lsr.w #1,d5 */
        } else {
            break;
        }
    }
    d2 = (uint16_t)((int16_t)d2 >> 2);         /* 0x006684 asr.w #2,d2 */
    d3 = (uint16_t)((int16_t)d3 >> 2);         /* 0x006686 asr.w #2,d3 */
    d3 = (uint16_t)(d3 << 7);                  /* 0x006688 asl.w #7,d3 */
    d3 = (uint16_t)(d3 + d2);                  /* 0x00668A add.w d2,d3 */
    d0 = rd8(m, 0x000086E0u + (uint32_t)(int32_t)(int16_t)d3); /* 0x00668C-0x00668E */
    d0 = rd8(m, 0x0000A6A0u + (uint32_t)(int32_t)(int16_t)d0); /* 0x006696 */
    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->a[7] += 4u;                             /* 0x00669E rts */
    return 0;
}
