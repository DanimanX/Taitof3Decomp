/* ROM 0x01BACE: complete enemy landing/spawn transition when bit 6 of +1 is
 * clear: clear bit 6 of +2; if A5+0x1B0 is non-zero enter hit/freeze mode 0
 * with +0x58=4 via 0x01BE54, else run the type init routine *(-4 + *(+0x32)),
 * reset +0x12 to 0x100, step script via 0x01B34E, and enter mode +0x54 via
 * 0x01BE54. */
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

int Bb_01BACE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if ((rd8(m, a6 + 1u) & 0x40u) == 0u) {                /* 0x01BACE */
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x01BAD6 */
        if (rd16(m, a5 + 0x01B0u) != 0u) {                /* 0x01BADC */
            wr16(m, a6 + 0x58u, 4u);                      /* 0x01BAE2 */
            push_long(m, r, a6);                          /* 0x01BAE8 */
            push_word(m, r, 0u);                          /* 0x01BAEA */
            push_long(m, r, 0x0001BAF4u);                 /* 0x01BAEE */
            Bb_01BE54(m, r);
            r->a[7] += 6u;                                /* 0x01BAF4 */
        } else {
            uint32_t a0 = rd32(m, a6 + 0x32u);            /* 0x01BAFA */
            uint32_t fn = rd32(m, a0 - 4u);
            r->a[0] = a0;
            if (call_enemy_init(m, r, fn, 0x0001BB04u) < 0) /* 0x01BAFE */
                return -1;
            wr16(m, a6 + 0x12u, 0x0100u);                 /* 0x01BB04 */
            push_long(m, r, a6);                          /* 0x01BB0A */
            push_long(m, r, 0x0001BB12u);                 /* 0x01BB0C */
            Bb_01B34E(m, r);
            r->a[7] += 4u;                                /* 0x01BB12 */
            push_long(m, r, a6);                          /* 0x01BB16 */
            push_word(m, r, rd16(m, a6 + 0x54u));         /* 0x01BB18 */
            push_long(m, r, 0x0001BB22u);                 /* 0x01BB1C */
            Bb_01BE54(m, r);
            r->a[7] += 6u;                                /* 0x01BB22 */
        }
    }
    r->a[7] += 4u;                                        /* 0x01BB26 rts */
    return 0;
}
