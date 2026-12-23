/* ROM 0x003F5A: compute sprite anchor position with scaling/flipping, then emit sprite block via 0x002F52. */
#include "kk_auto.h"

int Kk_003F5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a1 = r->a[1];
    uint16_t d7 = rd16(m, a4 + 6u);                /* 0x003F5A move.w $6(a4), d7 */
    uint16_t d6 = rd16(m, a4 + 4u);                /* 0x003F5E move.w $4(a4), d6 */
    uint32_t d0 = r->d[0];
    uint16_t d5 = (uint16_t)r->d[5];
    uint16_t sc;

    if (((r->d[4] >> 8) & 1u) == 0u) {             /* 0x003F62..0x003F66 btst.b #8, d4 ; bne */
        uint8_t b = (uint8_t)(1u + rd8(m, a1));    /* 0x003F68..0x003F6A */
        d0 = 0x00000001u;
        d0 = (d0 & 0xFFFFFF00u) | b;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 4); /* 0x003F6C */
        d6 = (uint16_t)(d6 + (uint16_t)d0);        /* 0x003F6E */
        d6 = (uint16_t)(-(int16_t)d6);             /* 0x003F70 neg.w d6 */
    }

    sc = (uint16_t)(d5 >> 8);                      /* 0x003F72..0x003F74 */
    d0 = (d0 & 0xFFFF0000u) | sc;
    if (sc != 0u) {                                /* 0x003F76 beq.b $3f7e */
        int32_t p = (int32_t)(int16_t)d7 * (int32_t)(int16_t)sc; /* 0x003F78 muls.w d7, d0 */
        d0 = (uint32_t)p;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)d0 >> 8); /* 0x003F7A asr.w #$8, d0 */
        d7 = (uint16_t)(d7 - (uint16_t)d0);        /* 0x003F7C sub.w d0, d7 */
    }

    d0 &= 0xFFFF0000u;                             /* 0x003F7E clr.w d0 */
    d0 |= (uint8_t)d5;                             /* 0x003F80 move.b d5, d0 */
    if ((uint8_t)d5 != 0u) {                       /* 0x003F82 beq.b $3f8a */
        int32_t p = (int32_t)(int16_t)d6 * (int32_t)(int16_t)(uint16_t)d0; /* 0x003F84 muls.w d6, d0 */
        d0 = (uint32_t)p;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)d0 >> 8); /* 0x003F86 asr.w #$8, d0 */
        d6 = (uint16_t)(d6 - (uint16_t)d0);        /* 0x003F88 sub.w d0, d6 */
    }

    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + d6); /* 0x003F8A */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] + d7); /* 0x003F8C */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    return Kk_002F52(m, r);                         /* 0x003F8E jmp $2f52.w */
}
