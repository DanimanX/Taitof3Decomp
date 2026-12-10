/* ROM 0x09E3C6: Scroll the remaining particles and enqueue the emitter during shutdown. */
#include "gl_auto.h"

/* ROM 0x03CDB8: Translate the eight particle positions by the scroll delta. */
static void scroll_particles(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x9Cu; /* 0x03CDB8 */
    r->d[1] = 7u; /* 0x03CDBC */
    r->d[0] = rd32(m, r->a[5] - 0x294Cu); /* 0x03CDBE */
    do {
        wr32(m, r->a[0], rd32(m, r->a[0]) + r->d[0]); /* 0x03CDC2 */
        r->a[0] += 0x20u; /* 0x03CDC4 */
        r->d[1] = set_word(r->d[1], r->d[1] - 1u); /* 0x03CDC8 */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u; /* 0x03CDCC */
}

int Gl_09E3C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    push_long(m, r, 0x09E3CCu); /* 0x09E3C6 */
    scroll_particles(m, r);
    r->d[0] = rd32(m, obj + 0x10u); /* 0x09E3CC */
    r->d[1] = set_word(r->d[1], 0x80u); /* 0x09E3D0 */
    wr32(m, obj + 4u, 0x09E3AEu); /* 0x09E3D4 */
    return Gl_03D044(m, r); /* 0x09E3DC */
}
