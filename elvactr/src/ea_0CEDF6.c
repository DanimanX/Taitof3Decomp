/* ROM 0x0CEDF6: set an elevator's direction and next aligned stop. */
#include "ea_auto.h"

/* 0x0D0C38: return the zero flag used by the immediate-service test. */
static int service_test_is_zero(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_word(m, r, (uint16_t)r->d[0]);
    int locked = rd16(m, a5 + 0x34FAu) != 0;
    uint16_t direction = rd16(m, a5 + 0x1BD4u);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
    r->a[7] += 2u;
    if (locked || !(direction & 3u)) {              /* 0x0D0C50 / 0x0D0C58 */
        r->a[7] += 4u;
        return 1;
    }

    /* 0x0D0C62: determine which of the two controls is active. */
    for (unsigned reg = 3; reg > 0;)
        push_word(m, r, (uint16_t)r->d[--reg]);
    uint32_t first = a5 - 0x842u, second = a5 + 0x9Au;
    int16_t left = (int16_t)rd16(m, first + 2u);
    int16_t right = (int16_t)rd16(m, second + 2u);
    int first_active = left > 0 || (left < 0 && (int16_t)rd16(m, first) < 0);
    int second_active = right > 0 || (right < 0 && (int16_t)rd16(m, second) < 0);
    for (unsigned reg = 0; reg < 3; ++reg) {
        r->d[reg] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);
        r->a[7] += 2u;
    }
    if (first_active == second_active) {           /* 0x0D0C92 */
        int busy = rd16(m, a5 + 0x976u) != 0;
        Ea_0D0D0E(m, r);                          /* 0x0D0C92 tail branch */
        return busy || rd16(m, a5 + 0x976u) == 0;
    }

    /* 0x0D0C94: test the selected platform's position. */
    push_movem(m, r, 0x1001u);
    int negative = (int16_t)rd16(m, r->a[7] + 12u) < 0;
    int requested = direction & (negative ? 1u : 2u);
    int zero = 1;
    if (requested || rd8(m, a5 + 0x1BD9u)) {
        uint32_t platform = first_active ? first : second;
        uint16_t position = rd16(m, platform + 0x66u);
        if (!rd16(m, platform + 0x46u))
            position = (uint16_t)(position - 2u);
        position = (uint16_t)(position - rd16(m, a5 + 0x1BCAu));
        uint16_t target = (negative == (requested != 0)) ? 0xA8u : 0x70u;
        zero = position != target;
    }
    r->d[0] = rd32(m, r->a[7]);                    /* 0x0D0CDC / 0x0D0D08 */
    r->a[4] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;
    return zero;
}

/* 0x0CEE62 / 0x0CEEBE / 0x0CEEE6: align the next stop to 56-pixel increments. */
static void set_stop(const f3mem_t *m, f3regs_t *r, uint16_t direction)
{
    uint16_t origin = rd16(m, r->a[5] + 0x1C0Cu);
    int16_t offset = (int16_t)(rd16(m, r->a[0] + 0x10u) - origin
                              + ((int16_t)direction < 0 ? -1 : 56));
    uint32_t dividend = (uint32_t)(offset + 0x38000);
    int16_t increment = (int16_t)(dividend / 56u - 0x1000u);
    r->d[0] = set_word((uint32_t)(increment * 56), (uint16_t)(increment * 56 + origin));
    wr16(m, r->a[0] + 0x16u, (uint16_t)r->d[0]);
}

int Ea_0CEDF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];
    uint32_t sp = r->a[7];
    if (rd16(m, a0 + 0x1Eu))                       /* 0x0CEDF6 */
        goto done;
    uint16_t command = rd16(m, sp + 4u);
    uint16_t direction = rd16(m, sp + 6u);
    if ((int16_t)command < 0) {                    /* 0x0CEEA6 */
        if ((int16_t)rd16(m, a0 + 4u) > 0)
            goto done;
        wr16(m, a0 + 4u, 0xFFFFu);
        wr16(m, a0 + 8u, 0);
    } else {                                       /* 0x0CEE06 */
        wr16(m, a0 + 4u, 1);
        wr16(m, a0 + 8u, 0xFFFFu);
        if (!rd32(m, a5 + 0x1BDCu)) {
            int16_t delta = (int16_t)(rd16(m, a0 + 0x10u) - rd16(m, a5 + 0x1C0Cu));
            r->d[0] = ((uint32_t)(uint16_t)(delta / 56) << 16) | (uint16_t)(delta % 56);
            if (delta % 56 == 0) {                 /* 0x0CEE30 */
                push_word(m, r, command);
                push_word(m, r, direction);
                push_long(m, r, 0x0CEE3Eu);
                int zero = service_test_is_zero(m, r);
                r->a[7] += 4u;
                if (!zero) {
                    wr16(m, a0 + 0x1Eu, direction);
                    if (!rd8(m, a0 + ((int16_t)direction < 0 ? 0x48u : 0x49u))) {
                        /* 0x0CEE82: dispatch immediate elevator movement. */
                        set_stop(m, r, direction);
                        wr16(m, a0 + 8u, 1);
                        push_movem(m, r, 0x1FFFu);
                        r->a[4] = a0;
                        push_long(m, r, 0x0CEE96u);
                        Ea_0CE834(m, r);
                        wr16(m, r->a[4] + 4u, 0xFFFFu);
                        wr16(m, r->a[4] + 8u, 0);
                        for (unsigned reg = 0; reg < 13; ++reg) {
                            uint32_t *slot = reg < 8 ? &r->d[reg] : &r->a[reg - 8];
                            *slot = rd32(m, r->a[7]);
                            r->a[7] += 4u;
                        }
                        goto done;
                    }
                }
            }
        }
    }
    /* 0x0CEEB6: store the regular movement command. */
    wr16(m, a0 + 0x1Eu, direction);
    set_stop(m, r, direction);
done:
    r->a[7] += 4u;                                  /* 0x0CEF0E */
    return 0;
}
