/* ROM 0x0BDAE0: find the highest boundary within a horizontal span at the given Y. */
#include "ea_auto.h"

static uint16_t strip_index(int16_t delta, uint16_t count)
{
    if (delta < 0)
        return 0;
    uint16_t index = (uint16_t)delta >> 2;
    return index < count ? index : (uint16_t)(count - 1u);
}

int Ea_0BDAE0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0BDAE0: save D0-D4/A0-A2. */
    push_movem(m, r, 0x071Fu);
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    int16_t y = (int16_t)rd16(m, sp + 0x24u);
    int16_t left = (int16_t)rd16(m, sp + 0x26u);
    int16_t right = (int16_t)rd16(m, sp + 0x28u);
    int16_t best = INT16_MIN;
    uint32_t record = 0x0BD5AEu;

    /* 0x0BDAE4..0x0BDB34: convert coordinates to table indices. */
    int16_t y_delta = (int16_t)(y - rd16(m, a5 + 0x99Au));
    if ((uint16_t)(y_delta >> 1) < rd16(m, a5 + 0x99Eu)) {
        uint16_t origin = rd16(m, a5 + 0x998u);
        uint16_t count = rd16(m, a5 + 0x99Cu);
        uint16_t last = strip_index((int16_t)(right - origin), count);
        uint16_t first = strip_index((int16_t)(left - origin), count);
        uint32_t table = rd32(m, a5 + 0x984u);

        /* 0x0BDB8C..0x0BDBC4: seek the first boundary at or below Y in each strip. */
        first = rd16(m, table + (int16_t)first * 2);
        last = rd16(m, table + (int16_t)last * 2);
        uint16_t remaining = (uint16_t)(last - first);
        uint16_t offset = (uint16_t)(-2 * (first + 1));
        do {
            uint32_t entry = table + (int16_t)rd16(m, table + (int16_t)offset);
            while (y < (int16_t)rd16(m, entry))
                entry += 4u;
            int16_t key = (int16_t)rd16(m, entry);
            if (best < key) {
                best = key;
                record = entry + 2u + (int16_t)rd16(m, entry + 2u);
            }
            offset -= 2u;
        } while (remaining-- != 0);
    }

    /* 0x0BDBC8, 0x0BDC48..0x0BDC96: consider boundary records from active objects. */
    int16_t objects = (int16_t)rd16(m, 0x41B818u);
    for (int i = 0; i <= objects; ++i) {
        uint32_t obj = rd32(m, 0x41B81Cu + 4u * i);
        for (unsigned slot = 0x24u; slot <= 0x34u; slot += 0x10u) {
            uint32_t box = obj + slot;
            if (slot == 0x24u && rd32(m, box) == 0)
                continue;
            int16_t key = (int16_t)rd16(m, box + 0xAu);
            if (right >= (int16_t)rd16(m, box) &&
                left <= (int16_t)rd16(m, box + 2u) && best < key && y >= key) {
                best = key;
                record = box;
            }
        }
    }

    /* 0x0BDC9A..0x0BDCA6: write stack results and restore registers. */
    wr16(m, sp + 0x24u, (uint16_t)best);
    wr32(m, sp + 0x26u, record);
    for (unsigned i = 0; i < 5; ++i)
        r->d[i] = rd32(m, sp + 4u * i);
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = rd32(m, sp + 20u + 4u * i);
    r->a[7] = sp + 36u;
    return 0;
}
