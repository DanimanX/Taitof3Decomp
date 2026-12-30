/* ROM 0x097AC4: adjust current player's character index (mod 8) from left/right input bits into 0x41F858/0x41F859. */
#include "pb_auto.h"

int Pb_097AC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = (uint32_t)rd8(m, a5 + 0x308Au);    /* 0x097AC4-0x097AC6 moveq #0, d7 ; move.b $308a(a5), d7 */
    uint32_t a0 = rd32(m, 0x00080880u + (uint32_t)(int32_t)(int16_t)(uint16_t)d7 * 4u); /* 0x097ACA-0x097AD0 */
    uint32_t a1 = rd32(m, 0x00096AFCu + (uint32_t)(int32_t)(int16_t)(uint16_t)d7 * 4u); /* 0x097AD4-0x097ADA */
    uint8_t d0b = rd8(m, a1);                       /* 0x097ADE move.b (a1), d0 */
    uint8_t in = rd8(m, a0);
    uint16_t d0w;

    if ((in & 0x01u) != 0u)                         /* 0x097AE0-0x097AE4 btst.b #0, (a0) ; beq.w $97aea */
        d0b = (uint8_t)(d0b - 1u);                  /* 0x097AE8 (no capture reaches it yet, not counted) */
    if ((in & 0x02u) != 0u)                         /* 0x097AEA-0x097AEE btst.b #1, (a0) ; beq.w $97af4 */
        d0b = (uint8_t)(d0b + 1u);                  /* 0x097AF2 (no capture reaches it yet, not counted) */

    d0w = (uint16_t)(d0b & 0x07u);                  /* 0x097AF4 andi.w #$7, d0 */
    wr8(m, 0x0041F858u, (uint8_t)d0w);              /* 0x097AF8 move.b d0, $41f858.l */
    wr8(m, 0x0041F859u, (uint8_t)d0w);              /* 0x097AFE move.b d0, $41f859.l */

    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                  /* 0x097B04 rts */
    return 0;
}
