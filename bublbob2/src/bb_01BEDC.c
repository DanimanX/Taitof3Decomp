/* ROM 0x01BEDC: sink by the speed of the enemy in A6 unless its hold bit
 * was set. Clear that bit and continue to the callback and physics epilogue.
 * SP points at the six saved registers of the enclosing routine 0x01BEAC. */
#include "bb_auto.h"

int Bb_01BEDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], sp = r->a[7];
    uint32_t target = 0x0001BEDCu;

    for (;;) {
        if (target == 0x0001BEDCu) {
            uint8_t flags = rd8(m, enemy + 0x0Fu);

            wr8(m, enemy + 0x0Fu, (uint8_t)(flags & ~0x04u)); /* 0x01BEDC */
            if (!(flags & 0x04u)) {                         /* 0x01BEE2 */
                int16_t speed = (int16_t)rd16(m, enemy + 0x4Cu); /* 0x01BEE6 */

                r->d[0] = rd32(m, 0x0001BD24u + (uint32_t)(int32_t)speed * 4u); /* 0x01BEEA */
                wr32(m, enemy + 0x0Au, rd32(m, enemy + 0x0Au) + r->d[0]); /* 0x01BEF2 */
            }
        } else if (target != 0x0001C01Eu) {
            return -1; /* 0x01BEFA (no capture reaches it yet, not counted) */
        }

        r->a[4] = enemy + 0x3Au;                            /* 0x01BEF6 / 0x01C01E */
        uint32_t callback = rd32(m, r->a[4]);
        if (callback != 0u) {                               /* 0x01C022-0x01C024 */
            int (*handler)(const f3mem_t *, f3regs_t *);
            switch (callback) {
            case 0x00018D64u: handler = Bb_018D64; break;
            case 0x000BD71Cu: handler = Bb_0BD71C; break;
            case 0x000BDA2Au: handler = Bb_0BDA2A; break;
            default: return -1;
            }
            f3regs_t saved = *r;
            r->a[7] -= 60u;                                 /* 0x01C026 */
            for (unsigned i = 0; i < 8u; ++i)
                wr32(m, r->a[7] + i * 4u, r->d[i]);
            for (unsigned i = 0; i < 7u; ++i)
                wr32(m, r->a[7] + 32u + i * 4u, r->a[i]);
            push_long(m, r, 0x0001C02Eu);                    /* 0x01C02A */
            if (handler(m, r) < 0)
                return -1;
            saved.sr = r->sr;
            *r = saved;                                     /* 0x01C02E */
        }

        uint8_t flags = rd8(m, enemy + 1u);
        if (!(flags & 0x20u))                               /* 0x01C032-0x01C038 */
            break;
        wr8(m, enemy + 1u, (uint8_t)(flags & ~0x20u));        /* 0x01BECA */
        uint16_t mode = rd16(m, enemy + 0x3Eu);              /* 0x01BED0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | mode;
        target = rd32(m, 0x0001C042u + (uint32_t)(int32_t)(int16_t)mode * 4u); /* 0x01BED4 */
    }

    r->d[0] = rd32(m, sp);                                   /* 0x01C03C */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[4] = rd32(m, sp + 16u);
    r->a[6] = rd32(m, sp + 20u);
    r->a[7] = sp + 28u;                                      /* 0x01C040 */
    return 0;
}
