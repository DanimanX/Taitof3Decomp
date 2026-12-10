/* ROM 0x08B686: Clear the firing gate when the selected player is close enough. */
#include "gl_auto.h"

/* ROM 0x03A8EA: Pick the active player or the closer of two active players. */
static int target_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], player = r->a[5] - 0x34ECu;
    r->d[0] = rd32(m, obj + 8u); /* 0x03A8EA movem.l */
    r->d[1] = rd32(m, obj + 0xCu);
    uint8_t active = rd8(m, r->a[5] - 0x34EEu); /* 0x03A8F0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | active;
    if ((active & 2u) != 0) { /* 0x03A8F4–0x03A900 */
        if ((active & 1u) == 0) {
            player += 0x100u;
        } else {
            /* 0x03A902–0x03A912 */
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, player + 8u);
            r->d[3] = rd32(m, player + 0xCu);
            push_long(m, r, 0x03A912u);
            if (Gl_00B7B6(m, r) != 0)
                return -1;
            r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);

            /* 0x03A914–0x03A928 */
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, player + 0x108u);
            r->d[3] = rd32(m, player + 0x10Cu);
            push_long(m, r, 0x03A924u);
            if (Gl_00B7B6(m, r) != 0)
                return -1;
            if ((uint16_t)r->d[1] <= (uint16_t)r->d[4])
                player += 0x100u;
            else
                r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
        }
    }
    r->a[1] = player; /* 0x03A92A / 0x03A930 */
    r->a[7] += 4u; /* 0x03A92E / 0x03A934 */
    return 0;
}

int Gl_08B686(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    uint16_t players = rd8(m, a5 - 0x34EFu) & 3u; /* 0x08B686 / 0x08B68A */
    r->d[0] = set_word(r->d[0], players);
    if (players == 0u) { /* 0x08B68E */
        r->a[7] += 4u; /* 0x08B690 */
        return 0;
    }

    uint16_t choice = (uint16_t)(players - 1u); /* 0x08B692 */
    r->d[0] = set_word(r->d[0], choice);
    if (choice != 0u) { /* 0x08B694 / 0x08B6CE / 0x08B6D0 */
        push_long(m, r, 0x08B6E8u); /* 0x08B6E2 */
        if (target_player(m, r) != 0)
            return -1;
    } else {
        r->a[1] = a5 - 0x34ECu; /* 0x08B6D2 */
        if (rd16(m, r->a[1] + 2u) == 0) /* 0x08B6D6 / 0x08B6DA */
            r->a[1] += 0x100u; /* 0x08B6DC */
    }

    r->d[0] = rd32(m, r->a[1] + 8u); /* 0x08B6A4 */
    r->d[0] -= rd32(m, obj + 8u); /* 0x08B6A8 */
    if ((int32_t)r->d[0] < 0) /* 0x08B6AC */
        r->d[0] = 0u - r->d[0]; /* 0x08B6AE */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8); /* 0x08B6B0 */
    if ((int16_t)((uint16_t)r->d[0] - 0x10u) < 0) { /* 0x08B6B2 / 0x08B6B6 */
        wr8(m, obj + 0xA2u, 0); /* 0x08B6B8 */
        r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x5CF0u)); /* 0x08B6BC */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] * 2u)); /* 0x08B6C0 */
        r->d[0] = set_word(r->d[0], 0x50u); /* 0x08B6C2 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - r->d[1])); /* 0x08B6C6 */
        wr16(m, obj + 0x68u, (uint16_t)r->d[0]); /* 0x08B6C8 */
    }
    r->a[7] += 4u; /* 0x08B6CC */
    return 0;
}
