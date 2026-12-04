/* ROM 0x0ED98A: copy strided elements of one, two or four bytes. */
#include "bb_auto.h"

int Bb_0ED98A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t width = (uint8_t)r->d[4];                         /* 0x0ED98A-0x0ED994 */
    uint16_t count = (uint16_t)r->d[3];
    uint32_t src_step = (uint32_t)(int32_t)(int16_t)r->d[1];
    uint32_t dst_step = (uint32_t)(int32_t)(int16_t)r->d[2];

    do {
        switch (width) {
        case 2:
            wr16(m, r->a[2], rd16(m, r->a[1]));             /* 0x0ED9AE */
            break;
        case 4:
            wr32(m, r->a[2], rd32(m, r->a[1]));             /* 0x0ED9A2 */
            break;
        default:
            wr8(m, r->a[2], rd8(m, r->a[1]));               /* 0x0ED996 */
            break;
        }
        r->a[1] += src_step;                                 /* 0x0ED998 / 0x0ED9A4 / 0x0ED9B0 */
        r->a[2] += dst_step;                                 /* 0x0ED99A / 0x0ED9A6 / 0x0ED9B2 */
    } while (count-- != 0u);                                 /* 0x0ED99C / 0x0ED9A8 / 0x0ED9B4 */
    r->d[3] = set_word(r->d[3], count);
    r->a[7] += 4u;                                          /* 0x0ED9A0 / 0x0ED9AC / 0x0ED9B8 rts */
    return 0;
}
