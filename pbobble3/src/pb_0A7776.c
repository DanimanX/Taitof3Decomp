/* ROM 0x0A7776: clear active entries in both bubble grids (0x413610 and 0x4148D0) whose type is 0x00 or 0xFF. */
#include "pb_auto.h"

static uint32_t clear_empty_cells(const f3mem_t *m, uint32_t a0, uint16_t count)
{
    uint16_t d0w = count;

    do {
        if ((rd8(m, a0) & 0x80u) != 0u) {           /* 0x0A7782 / 0x0A77B4 btst.b #$7,(a0) */
            uint8_t t = rd8(m, a0 + 2u);
            if (t == 0u || t == 0xFFu) {            /* 0x0A7788..0x0A7796 */
                wr8(m, a0 + 0u, 0u);                /* 0x0A7798 / 0x0A77CA */
                wr8(m, a0 + 1u, 0u);                /* 0x0A779A / 0x0A77CC */
            }
        }
        a0 += 0x10u;                                /* 0x0A779E / 0x0A77D0 */
    } while (d0w-- != 0u);                          /* 0x0A77A4 / 0x0A77D6 dbra */
    return a0;
}

int Pb_0A7776(const f3mem_t *m, f3regs_t *r)
{
    uint16_t count;
    uint32_t a0;

    count = rd16(m, 0x0041F788u);                   /* 0x0A777C */
    a0 = clear_empty_cells(m, 0x00413610u, count);  /* 0x0A7776..0x0A77A4 */

    count = rd16(m, 0x0041F788u);                   /* 0x0A77AE */
    a0 = clear_empty_cells(m, 0x004148D0u, count);  /* 0x0A77A8..0x0A77D6 */

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0A77DA rts */
    return 0;
}
