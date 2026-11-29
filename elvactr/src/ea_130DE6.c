/* ROM 0x130DE6: advance a timed descriptor sequence and enqueue its current record. */
#include "ea_auto.h"

int Ea_130DE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t timer = rd16(m, a5 + 0x34E8u);

    /* 0x130DE6: SUBQ.W/BGT uses the signed result with overflow accounted for. */
    wr16(m, a5 + 0x34E8u, (uint16_t)(timer - 1u));
    if ((int16_t)timer <= 1) {
        /* 0x130DEE: load the next descriptor and its duration. */
        uint16_t step = rd16(m, a5 + 0x34ECu);
        uint32_t offset = (uint32_t)((int32_t)(int16_t)step * 4);
        uint16_t descriptor = rd16(m, 0x130E42u + offset);
        r->d[0] = set_word(r->d[0], step);
        wr16(m, a5 + 0x34EAu, descriptor);
        if ((int16_t)descriptor < 0)
            goto done;
        wr16(m, a5 + 0x34E8u, rd16(m, 0x130E44u + offset));
        wr16(m, a5 + 0x34ECu, (uint16_t)(rd16(m, a5 + 0x34ECu) + 1u));
    }

    /* 0x130E0E: emit one record if the queue has space. */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34EAu));
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        uint32_t a0 = rd32(m, a5 + 0x1D00u);
        uint32_t offset = (uint32_t)((int32_t)(int16_t)r->d[0] * 4);

        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0x100u);
        a0 -= 2u; wr16(m, a0, 0x50u);
        a0 -= 2u; wr16(m, a0, 0x40u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 2u; wr16(m, a0, 0u);
        a0 -= 4u; wr32(m, a0, rd32(m, 0x130E50u + offset));
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
        r->a[0] = a0;
    }

done:
    r->a[7] += 4u; /* 0x130E40 */
    return 0;
}
