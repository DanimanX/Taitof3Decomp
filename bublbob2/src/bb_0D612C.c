/* ROM 0x0D612C: initialize the enemy's palette, animation, timers and mode.
 * Fixed (stack compare): palette helper (ROM 0x01BC70) movem.l d0-d2/a0 frame added (own copy, palette_slot)
 */
/* Stack fix: palette_slot (ROM 0x01BC70) now pushes its movem.l d0-d2/a0 frame. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette slot to the caller. */
static int palette_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    int16_t index;
    uint8_t slot;
    uint16_t result = 0;

    push_movem(m, r, 0x0107u); /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    sp = r->a[7];
    r->d[1] = set_word(r->d[1], rd16(m, sp + 0x14u)); /* 0x01BC74 */
    index = (int16_t)rd16(m, sp + 0x14u);
    slot = rd8(m, r->a[5] + 0x32Bu + (uint32_t)(int32_t)index); /* 0x01BC78 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | slot;
    if (slot != 0u) { /* 0x01BC7E */
        result = (uint16_t)(r->d[2] & 0xFFFFu); /* 0x01BCCA */
    } else if (!((uint8_t)(rd8(m, r->a[5] + 0x32Au) - 8u) & 0x80u)) {
        result = 0; /* 0x01BC80-0x01BC8A / 0x01BCD0: palette pool full */
    } else {
        return -1; /* 0x01BC8C-0x01BCC8: uncaptured palette upload via Line-A */
    }
    wr16(m, sp + 0x14u, result);
    r->d[0] = rd32(m, sp); /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;
    r->a[7] += 4u; /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: select the next two enemy timer values from cyclic tables. */
static void load_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t cursor = r->a[5] + 0x6EC8u;
    uint32_t object = r->a[6];
    uint8_t first = rd8(m, cursor), second = rd8(m, cursor + 1u);
    if ((int8_t)first > 0x14) first = 0; /* 0x0C95B2-0x0C95BA */
    if ((int8_t)second > 0x14) second = 0; /* 0x0C95BE-0x0C95C6 */
    uint16_t timer = rd16(m, 0x0C94F4u + 2u * first); /* 0x0C95CA-0x0C95CE */
    if (timer & 0x80u) { /* 0x0C95D4-0x0C95DC */
        timer = rd16(m, 0x0C94F4u);
        first = 0;
    }
    wr16(m, object + 0x7Au, timer); /* 0x0C95E0 */
    timer = rd16(m, 0x0C951Eu + 2u * ((timer & 0xFF00u) | second)); /* 0x0C95E4-0x0C95E8 */
    if (timer & 0x80u) { /* 0x0C95EE-0x0C95F6 */
        timer = rd16(m, 0x0C951Eu);
        second = 0;
    }
    wr16(m, object + 0x78u, timer); /* 0x0C95FA */
    wr8(m, cursor, (uint8_t)(first + 1u)); /* 0x0C95FE */
    wr8(m, cursor + 1u, (uint8_t)(second + 1u)); /* 0x0C9602 */
    r->a[7] += 4u; /* 0x0C9606-0x0C960A */
}

int Bb_0D612C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], object = r->a[6], saved_d0 = r->d[0];
    uint32_t counter = r->a[5] + 0x6E7Au;
    push_long(m, r, saved_d0); /* 0x0D612C */
    push_long(m, r, 0x0D6222u); /* 0x0D6130 */
    push_word(m, r, 1u); /* 0x0D6134 */
    push_long(m, r, 0x0D613Eu); /* 0x0D6138 */
    if (palette_slot(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]); /* 0x0D613E */
    r->a[7] += 6u; /* 0x0D6140 */
    if (slot == 0u) { /* 0x0D6144-0x0D6146 */
        wr32(m, object, 0u); /* 0x0D614A-0x0D614C */
    } else {
        wr8(m, object + 0x0Eu, (uint8_t)slot); /* 0x0D6150 */
        wr8(m, object + 0x5Eu, (uint8_t)slot); /* 0x0D6154 */
        wr16(m, object + 4u, 0x14u); /* 0x0D6158 */
        wr16(m, object + 0x10u, 0u); /* 0x0D615E */
        wr16(m, object + 0x18u, 0x8082u); /* 0x0D616A */
        uint16_t phase = rd16(m, counter); /* 0x0D6170 */
        wr16(m, object + 0x12u, (uint16_t)(0x100u + (phase & 0x3Fu))); /* 0x0D6164 / 0x0D6174-0x0D6178 */
        wr16(m, counter, (uint16_t)(phase + 2u)); /* 0x0D617C */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (phase & 0x3Fu);
        push_long(m, r, 0x0D6186u); /* 0x0D6180 */
        load_timers(m, r);
        wr16(m, object + 0x76u, 0u); /* 0x0D6186 */
        wr16(m, object + 0x64u, 0u); /* 0x0D6192 / 0x0D61C8 */
        for (unsigned off = 0x66u; off <= 0x70u; ++off)
            wr8(m, object + off, 0u); /* 0x0D6196-0x0D61D0 / 0x0D61EC-0x0D61F8 */
        wr8(m, object + 0x68u, (rd8(m, object) >> 1) & 1u); /* 0x0D61D4-0x0D61DA */
        wr8(m, object + 0x67u, 0x40u); /* 0x0D61E0 */
        wr8(m, object + 0x6Au, 0x10u); /* 0x0D61E6 */
        wr16(m, object + 0x62u, rd16(m, object + 0x78u)); /* 0x0D618E / 0x0D61FC */
        uint16_t timer = (uint16_t)(rd16(m, object + 0x7Au) << 2); /* 0x0D6202-0x0D6206 */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | timer;
        wr16(m, object + 0x60u, timer); /* 0x0D618A / 0x0D6208 */
        push_long(m, r, object); /* 0x0D620C */
        push_word(m, r, 1u); /* 0x0D620E */
        push_long(m, r, 0x0D6218u); /* 0x0D6212 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u; /* 0x0D6218 */
    }
    r->d[0] = saved_d0; /* 0x0D621C */
    r->a[7] = sp + 4u; /* 0x0D6220 */
    return 0;
}
