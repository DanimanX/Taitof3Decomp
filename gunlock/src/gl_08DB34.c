/* ROM 0x08DB34: Apply collision damage and trigger the boss component state changes. */
#include "gl_auto.h"

/* Each component scans the same two collision masks. Keep A1 at the next
 * entry after the last scan, as in 0x030830 / 0x030872. */
static int apply_hit(const f3mem_t *m, f3regs_t *r, uint32_t mask,
                     uint32_t health, uint32_t flash, uint32_t return_pc)
{
    r->a[0] = mask;
    uint8_t first = rd8(m, mask), second = rd8(m, mask + 2u);
    push_long(m, r, return_pc);
    if (Gl_0307F8(m, r) != 0)
        return -1;
    if (second != 0)
        r->a[1] = r->a[5] + 0x6248u;
    else if (first != 0)
        r->a[1] = r->a[5] + 0x5448u;
    uint16_t damage = (uint16_t)r->d[1]; /* 0x03087C tst.w d1 */
    if (damage == 0)
        return 0;

    damage &= 0x3FFFu;
    r->d[0] = set_word(r->d[0], damage);
    uint16_t life = (uint16_t)(rd16(m, health) - damage);
    wr16(m, health, life);
    if ((int16_t)life < 0)
        return 1;
    if ((int16_t)rd16(m, flash) < 0)
        wr16(m, flash, 1);
    return 0;
}

int Gl_08DB34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x08DB34–0x08DB70: damage to the central component. */
    if ((int16_t)rd16(m, obj + 0x1B8u) >= 0) {
        int hit = apply_hit(m, r, obj + 0x120u, obj + 0x1B8u, obj + 0x1CCu, 0x08DB44u);
        if (hit < 0)
            return -1;
        if (hit > 0) {
            r->d[0] = 0x10000u; /* 0x08DB52 */
            push_long(m, r, 0x08DB5Eu); /* 0x08DB58 */
            if (Gl_001F24(m, r) != 0)
                return -1;
            return -1; /* 0x08DB5E destruction effect at 0x08E0CA */
        }
    }
    /* 0x08DB70–0x08DB86: disable the detached central component. */
    if (rd16(m, obj + 0x21Cu) == 0 && (int16_t)rd16(m, obj + 0x1BEu) >= 0) {
        wr16(m, obj + 0x1BEu, 0xFFFFu);
        return -1; /* 0x08DB82 component effect at 0x08E1EA */
    }

    /* 0x08DB86–0x08DBD4: the body becomes vulnerable in state five. */
    if ((int16_t)rd16(m, obj + 0x22Eu) >= 5 && (int16_t)rd16(m, obj + 0x36u) >= 0) {
        if ((int16_t)rd16(m, obj + 0x246u) <= 0) {
            uint8_t players = rd8(m, r->a[5] - 0x34EFu) & 3u;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | players; /* 0x08DB9C / 0x08DBA0 */
            if (players != 0)
                return -1; /* 0x08DBA4 tail at 0x08E2F8 */
            wr16(m, obj + 0x246u, 1); /* 0x08DBA8 */
        }
        int hit = apply_hit(m, r, obj + 0x3Cu, obj + 0x36u, obj + 0x3Au, 0x08DBB8u);
        if (hit != 0)
            return -1; /* 0x08DBC4 destruction at 0x08E2E8 */
    }

    /* 0x08DBD4–0x08DBFA: detach both side components when their control clears. */
    if (rd16(m, obj + 0x21Au) == 0) {
        if ((int16_t)rd16(m, obj + 0x1C0u) >= 0) {
            wr16(m, obj + 0x1C0u, 0xFFFFu); /* 0x08DBE0 */
            return -1; /* 0x08DBE6 effect at 0x08E210 */
        }
        if ((int16_t)rd16(m, obj + 0x1C2u) >= 0) {
            wr16(m, obj + 0x1C2u, 0xFFFFu); /* 0x08DBF0 */
            return -1; /* 0x08DBF6 effect at 0x08E24A */
        }
    } else {
        /* 0x08DBFC–0x08DCEA: try the outer side component, then its replacement
         * if the outer component was already destroyed on entry. */
        static const struct {
            uint16_t health, mask, flash;
            uint32_t scan_return, score, score_return;
        } sides[2][2] = {
            {{0x1BAu, 0x124u, 0x1CEu, 0x08DC0Cu, 0x5000u, 0x08DC26u},
             {0x1C0u, 0x12Cu, 0x1D2u, 0x08DC4Au, 0x10000u, 0x08DC64u}},
            {{0x1BCu, 0x128u, 0x1D0u, 0x08DC86u, 0x5000u, 0x08DCA0u},
             {0x1C2u, 0x130u, 0x1D4u, 0x08DCC4u, 0x10000u, 0x08DCDEu}}
        };
        for (unsigned side = 0; side < 2u; ++side) {
            unsigned inner = (int16_t)rd16(m, obj + sides[side][0].health) < 0;
            uint32_t health = obj + sides[side][inner].health;
            if ((int16_t)rd16(m, health) < 0)
                continue;
            int hit = apply_hit(m, r, obj + sides[side][inner].mask, health,
                                obj + sides[side][inner].flash, sides[side][inner].scan_return);
            if (hit < 0)
                return -1;
            if (hit > 0) {
                r->d[0] = sides[side][inner].score;
                push_long(m, r, sides[side][inner].score_return);
                if (Gl_001F24(m, r) != 0)
                    return -1;
                return -1; /* 0x08DC26 / 0x08DC64 / 0x08DCA0 / 0x08DCDE effects */
            }
        }
    }
    r->a[7] += 4u; /* 0x08DBFA / 0x08DCF0 */
    return 0;
}
