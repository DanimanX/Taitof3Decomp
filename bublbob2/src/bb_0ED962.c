/* ROM 0x0ED962: load a strided-copy descriptor from A6 and copy its elements. */
#include "bb_auto.h"

/* ROM 0x0ED98A: copy strided elements of one, two or four bytes. */
static int copy_strided(const f3mem_t *m, f3regs_t *r)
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

int Bb_0ED962(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint32_t saved_sp = r->a[7] - 24u;                       /* 0x0ED962 movem.l */
    r->a[7] = saved_sp;
    for (unsigned i = 0; i < 4u; ++i)
        wr32(m, saved_sp + 4u * i, r->d[i + 1u]);
    wr32(m, saved_sp + 16u, r->a[1]);
    wr32(m, saved_sp + 20u, r->a[2]);

    r->a[1] = rd32(m, frame + 0x18u);                        /* 0x0ED966 */
    r->a[2] = rd32(m, frame + 0x14u);                        /* 0x0ED96A */
    r->d[1] = set_word(r->d[1], rd16(m, frame + 0x10u));               /* 0x0ED96E */
    r->d[2] = set_word(r->d[2], rd16(m, frame + 0x0Eu));               /* 0x0ED972 */
    r->d[3] = set_word(r->d[3], rd16(m, frame + 0x12u));               /* 0x0ED976 */
    r->d[4] = set_word(r->d[4], rd16(m, frame + 0x0Cu));               /* 0x0ED97A */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x0ED97E */
    push_long(m, r, 0x0ED984u);                              /* 0x0ED980 */
    copy_strided(m, r);

    for (unsigned i = 0; i < 4u; ++i)                        /* 0x0ED984 movem.l */
        r->d[i + 1u] = rd32(m, saved_sp + 4u * i);
    r->a[1] = rd32(m, saved_sp + 16u);
    r->a[2] = rd32(m, saved_sp + 20u);
    r->a[7] = saved_sp + 28u;                                /* 0x0ED988 rts */
    return 0;
}
