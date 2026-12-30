/* ROM 0x08EDF6: update particle/sprite object position by velocity, draw sprite
 * via Pb_002A70, and clear coroutine pointer (A6) if off-screen or re-arm 0x08EDF6. */
#include "pb_auto.h"

int Pb_08EDF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = rd32(m, a4 + 0x10u);              /* 0x08EDF6 move.l $10(a4), d0 */
    uint32_t d1 = rd32(m, a4 + 0x14u);              /* 0x08EDFA move.l $14(a4), d1 */
    uint16_t d0w, d1w;
    uint16_t lb, ub;

    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);  /* 0x08EDFE add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);  /* 0x08EE02 add.l d1, $c(a4) */

    d0w = rd16(m, a4 + 0x08u);                      /* 0x08EE06 move.w $8(a4), d0 */
    d1w = rd16(m, a4 + 0x0Cu);                      /* 0x08EE0A move.w $c(a4), d1 */
    r->d[0] = set_word(d0, d0w);
    r->d[1] = set_word(d1, d1w);

    push_word(m, r, 0x0000u);                       /* 0x08EE0E move.w #$0, -(a7) */
    push_word(m, r, 0x01A5u);                       /* 0x08EE12 move.w #$1a5, -(a7) */
    push_word(m, r, d1w);                           /* 0x08EE16 move.w d1, -(a7) */
    push_word(m, r, d0w);                           /* 0x08EE18 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08EE1A move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a4 + 0x1Cu));           /* 0x08EE1E move.l $1c(a4), -(a7) */
    push_long(m, r, 0x0008EE28u);                   /* 0x08EE22 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0)
        return -1;
    r->a[7] += 14u;                                 /* 0x08EE28 lea.l $e(a7), a7 */

    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)r->d[1];

    lb = rd16(m, 0x0008EE42u);                      /* 0x08EE2C..0x08EE32 cmp2.w $8ee42(pc), d0 ; bcs.b $8ee3e */
    ub = rd16(m, 0x0008EE44u);
    if ((uint16_t)(d0w - lb) > (uint16_t)(ub - lb)) {
        /* 0x08EE3E (no capture reaches it yet, not counted) */
        wr32(m, a6, 0u);
        r->a[7] += 4u;
        return 0;
    }

    lb = rd16(m, 0x0008EE46u);                      /* 0x08EE34..0x08EE3A cmp2.w $8ee46(pc), d1 ; bcs.b $8ee3e */
    ub = rd16(m, 0x0008EE48u);
    if ((uint16_t)(d1w - lb) > (uint16_t)(ub - lb)) {
        /* 0x08EE3E (no capture reaches it yet, not counted) */
        wr32(m, a6, 0u);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a6, 0x0008EDF6u);                       /* 0x08EE3C bra.b $8edee -> move.l #$8edf6, (a6) */
    r->a[7] += 4u;                                  /* 0x08EDF4 rts */
    return 0;
}
