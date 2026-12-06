/* ROM 0x0B6524: tick the name-confirmation timer and finalize the entry
 * Fixed (stack pass 2): 0x0B6050 now writes its own movem.l d0-d7 save (no double push).
 * when the decremented timer has its sign bit set.
 * Fix: finalize_name's call to 0x0B6050 now writes its movem.l d0-d7 save. */
#include "bb_auto.h"

/* ROM 0x0B64D4: clear the cursor, resolve preset names, and redraw the entry. */
static int finalize_name(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t player, entry;

    push_long(m, r, 0x000B64D8u);                /* 0x0B64D4 */
    if (Bb_0B6034(m, r) < 0)
        return -1;
    push_long(m, r, 0x000B64DCu);                /* 0x0B64D8 */
    /* Whalefix: 0x0B6050 now writes its own movem.l d0-d7 save frame, so the
     * caller must not push a second copy. */
    if (Bb_0B6050(m, r) < 0)
        return -1;
    player = (uint32_t)(int32_t)(int16_t)r->d[7];
    wr8(m, a5 + 0x6DC8u + player, 0u);          /* 0x0B64DC */

    entry = (uint32_t)(int32_t)(int16_t)r->d[6]; /* 0x0B64E2 bra.w 0x0B62B0 */
    r->a[0] = rd32(m, 0x000B670Cu + entry * 4u); /* 0x0B62B0 */
    r->a[2] = a5 + 0x6DCCu + entry * 8u;         /* 0x0B62B6 */
    r->d[0] = rd32(m, a5 + 0x6D6Cu + entry * 4u); /* 0x0B62BC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x6DFCu + entry); /* 0x0B62C2 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] & 7u); /* 0x0B62C8 */
    push_long(m, r, 0x000B62D0u);                /* 0x0B62CC */
    Bb_0B67D0_draw(m, r);
    r->a[7] += 4u;                              /* 0x0B62D0 rts */
    return 0;
}

int Bb_0B6524(const f3mem_t *m, f3regs_t *r)
{
    uint32_t state_offset = (uint32_t)(int32_t)(int16_t)r->d[7] * 2u;
    uint32_t timer_addr = r->a[5] + 0x6DC2u + state_offset;
    uint16_t timer = (uint16_t)(rd16(m, timer_addr) - 1u);

    wr16(m, timer_addr, timer);                  /* 0x0B6524 */
    if (timer & 0x8000u) {                       /* 0x0B652A */
        wr16(m, r->a[5] + 0x6DBEu + state_offset, 0u); /* 0x0B652E */
        return finalize_name(m, r);             /* 0x0B6534 bra.b 0x0B64D4 */
    }
    r->a[7] += 4u;                              /* 0x0B652C rts */
    return 0;
}
