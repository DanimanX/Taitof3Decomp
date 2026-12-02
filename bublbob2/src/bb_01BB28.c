/* ROM 0x01BB28: enter enemy bubble-pop / drop state: clear bit 6 of +2, clear
 * hitbox +0x16, set action 0 via 0x01B308, arm state 0x01BB4A in (a4); while
 * neither bit 1 of +2 nor bit 5 of +3 is set, fall by +0x10000 in y (+0xA);
 * otherwise re-init via *(-4 + *(+0x32)), reset +0x12 to 0x100, step script
 * via 0x01B34E, and enter mode +0x54 via 0x01BE54. */
#include "bb_auto.h"

static int call_enemy_init(const f3mem_t *m, f3regs_t *r, uint32_t target, uint32_t ret)
{
    push_long(m, r, ret);
    switch (target) {
    case 0x000BD5A8u: return Bb_0BD5A8(m, r);
    case 0x000BEA6Cu: return Bb_0BEA6C(m, r);
    case 0x000BEEE8u: return Bb_0BEEE8(m, r);
    case 0x000BF25Cu: return Bb_0BF25C(m, r);
    case 0x000C2900u: return Bb_0C2900(m, r);
    default: return -1;
    }
}

int Bb_01BB28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4];

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x01BB28 */
    wr16(m, a6 + 0x16u, 0u);                              /* 0x01BB2E */
    push_long(m, r, a6);                                  /* 0x01BB34 */
    push_word(m, r, 0u);                                  /* 0x01BB36 */
    push_long(m, r, 0x0001BB40u);                         /* 0x01BB3A */
    Bb_01B308(m, r);
    r->a[7] += 6u;                                        /* 0x01BB40 */
    wr32(m, a4, 0x0001BB4Au);                             /* 0x01BB44 */

    if ((rd8(m, a6 + 2u) & 2u) == 0u && (rd8(m, a6 + 3u) & 0x20u) == 0u) { /* 0x01BB4A-0x01BB58 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x00010000u); /* 0x01BB5A */
    } else {
        uint32_t a0 = rd32(m, a6 + 0x32u);                /* 0x01BB64 */
        uint32_t fn = rd32(m, a0 - 4u);
        r->a[0] = a0;
        if (call_enemy_init(m, r, fn, 0x0001BB6Eu) < 0)   /* 0x01BB68 */
            return -1;
        wr16(m, a6 + 0x12u, 0x0100u);                     /* 0x01BB6E */
        push_long(m, r, a6);                              /* 0x01BB74 */
        push_long(m, r, 0x0001BB7Cu);                     /* 0x01BB76 */
        Bb_01B34E(m, r);
        r->a[7] += 4u;                                    /* 0x01BB7C */
        push_long(m, r, a6);                              /* 0x01BB80 */
        push_word(m, r, rd16(m, a6 + 0x54u));             /* 0x01BB82 */
        push_long(m, r, 0x0001BB8Cu);                     /* 0x01BB86 */
        Bb_01BE54(m, r);
        r->a[7] += 6u;                                    /* 0x01BB8C */
    }
    r->a[7] += 4u;                                        /* 0x01BB90 rts */
    return 0;
}
