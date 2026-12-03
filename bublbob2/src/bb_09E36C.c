/* ROM 0x09E36C: select the ending dialogue index at A5+0x2446 (1..14) from
 * the active round/stage table at A5+0x12E indexed by A5+0x14E, the clear
 * flag A5-0x3272, and the flag A5+0x6CED. */
#include "bb_auto.h"

int Bb_09E36C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x12Eu;                 /* 0x09E36C lea $12E(a5),a0 */
    uint32_t d0 = set_word(r->d[0], rd16(m, a5 + 0x14Eu)); /* 0x09E374 */
    uint32_t d1 = r->d[1];
    uint16_t w;

    r->a[0] = a0;
    if ((uint16_t)d0 == 0xFFFFu) {             /* 0x09E37C */
        wr16(m, a5 + 0x2446u, 9u);             /* 0x09E382 */
        r->d[0] = d0;
        r->a[7] += 4u;                         /* 0x09E38C rts */
        return 0;
    }
    w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u);
    if (!((uint16_t)(w - 0x10u) & 0x8000u)) {  /* 0x09E38E cmpi.w #$10 ; bmi */
        d0 = (d0 & 0xFFFFFF00u) | (rd16(m, a5 - 0x3272u) == 0u ? 0xFFu : 0u); /* 0x09E396 */
        d1 = (d1 & 0xFFFFFF00u) | (rd8(m, a5 + 0x6CEDu) == 0u ? 0xFFu : 0u);  /* 0x09E3A0 */
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 * 2u + (uint8_t)d1); /* 0x09E3AA-0x09E3AC */
        d0 = set_word(d0, (uint16_t)((int16_t)(int8_t)(uint8_t)d0 + 0x0E)); /* 0x09E3AE-0x09E3B0 */
        wr16(m, a5 + 0x2446u, (uint16_t)d0);   /* 0x09E3B4 */
    } else {
        uint16_t q, rem, tbl;

        d0 = (uint16_t)(w - 0x0Bu);            /* 0x09E3BE-0x09E3C6 */
        q = (uint16_t)(d0 / 5u);               /* 0x09E3CC divu.w #$5,d0 */
        rem = (uint16_t)(d0 % 5u);
        d0 = ((uint32_t)q << 16) | rem;        /* 0x09E3D0 swap d0 */
        d1 = (d1 & 0xFFFFFF00u) | (rd8(m, a5 + 0x6CEDu) == 0u ? 0xFFu : 0u); /* 0x09E3D2 */
        d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)(uint8_t)d1); /* 0x09E3DC ext.w d1 */
        tbl = rd16(m, 0x0009E3F2u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u); /* 0x09E3DE */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + tbl + 1u)); /* 0x09E3E4 */
        wr16(m, a5 + 0x2446u, (uint16_t)d0);   /* 0x09E3E6 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                             /* 0x09E3BC / 0x09E3EE rts */
    return 0;
}
