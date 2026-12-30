/* ROM 0x097B06: draw the current player's character portrait frame and name banner via Pb_002A70. */
#include "pb_auto.h"

int Pb_097B06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = (uint32_t)rd8(m, a5 + 0x308Au);    /* 0x097B06-0x097B08 moveq #0, d7 ; move.b $308a(a5), d7 */
    uint32_t slot_ptr = rd32(m, 0x00096AFCu + (uint32_t)(int32_t)(int16_t)(uint16_t)d7 * 4u); /* 0x097B0C-0x097B10 */
    uint8_t idx = rd8(m, slot_ptr);
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | idx;    /* 0x097B10 move.b ([a0, d7.w * 4]), d0 */
    int32_t d0_idx = (int32_t)(int16_t)(uint16_t)d0;
    uint32_t d1 = rd32(m, 0x00097B7Eu + (uint32_t)(d0_idx * 4)); /* 0x097B14-0x097B18 move.l (a0, d0.w * 4), d1 */
    uint16_t d5 = rd16(m, 0x00097B76u + (uint32_t)(int32_t)(int16_t)(uint16_t)d7 * 4u); /* 0x097B1C-0x097B20 */
    uint16_t d6 = rd16(m, 0x00097B78u + (uint32_t)(int32_t)(int16_t)(uint16_t)d7 * 4u); /* 0x097B24 move.w $2(a0, d7.w * 4), d6 */

    r->d[7] = d7;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);

    push_long(m, r, r->d[6]);                       /* 0x097B28 movem.l d5-d6, -(a7) */
    push_long(m, r, r->d[5]);

    d5 = (uint16_t)(d5 - 8u);                       /* 0x097B2C subq.w #$8, d5 */
    d6 = (uint16_t)(d6 - 8u);                       /* 0x097B2E subq.w #$8, d6 */
    r->d[5] = set_word(r->d[5], d5);
    r->d[6] = set_word(r->d[6], d6);

    push_word(m, r, 0x0000u);                       /* 0x097B30 move.w #$0, -(a7) */
    push_word(m, r, 0x01B1u);                       /* 0x097B34 move.w #$1b1, -(a7) */
    push_word(m, r, d6);                            /* 0x097B38 move.w d6, -(a7) */
    push_word(m, r, d5);                            /* 0x097B3A move.w d5, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x097B3C move.w #$0, -(a7) */
    push_long(m, r, 0x0001F06Au);                   /* 0x097B40 move.l #$1f06a, -(a7) */
    push_long(m, r, 0x00097B4Cu);                   /* 0x097B46 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x097B4C lea.l $e(a7), a7 */

    r->d[5] = rd32(m, r->a[7] + 0u);                /* 0x097B50 movem.l (a7)+, d5-d6 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    d5 = (uint16_t)r->d[5];
    d6 = (uint16_t)r->d[6];

    r->a[0] = 0x00097B9Eu;                          /* 0x097B54 lea.l $97b9e(pc), a0 */
    push_word(m, r, 0x0000u);                       /* 0x097B58 move.w #$0, -(a7) */
    push_word(m, r, rd16(m, 0x00097B9Eu + (uint32_t)(d0_idx * 2))); /* 0x097B5C move.w (a0, d0.w * 2), -(a7) */
    push_word(m, r, d6);                            /* 0x097B60 move.w d6, -(a7) */
    push_word(m, r, d5);                            /* 0x097B62 move.w d5, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x097B64 move.w #$0, -(a7) */
    push_long(m, r, d1);                            /* 0x097B68 move.l d1, -(a7) */
    push_long(m, r, 0x00097B70u);                   /* 0x097B6A jsr $2a70.l */
    if (Pb_002A70(m, r) != 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x097B70 lea.l $e(a7), a7 */

    r->a[7] += 4u;                                  /* 0x097B74 rts */
    return 0;
}
