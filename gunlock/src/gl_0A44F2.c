/* ROM 0x0A44F2: high-score/credits task; clears local frame, loads palettes via 0x0A4600, and yields via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x0A4600: load 9 palette banks via 0x002C50. */
static int load_pal_banks(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t dst;
        uint32_t src;
        uint32_t ret_pc;
    } banks[] = {
        { 0x0444u, 0x000A4D08u, 0x000A4614u },
        { 0x0484u, 0x000A4D26u, 0x000A4628u },
        { 0x04C4u, 0x000A4D62u, 0x000A463Cu },
        { 0x05C4u, 0x000A4E16u, 0x000A4650u },
        { 0x0604u, 0x000A4E34u, 0x000A4664u },
        { 0x0644u, 0x000A4E70u, 0x000A4678u },
        { 0x0684u, 0x000A4E8Eu, 0x000A468Cu },
        { 0x06C4u, 0x000A4DDAu, 0x000A46A0u },
        { 0x0704u, 0x000A4DF8u, 0x000A46B4u },
    };

    for (unsigned i = 0; i < sizeof(banks) / sizeof(banks[0]); ++i) {
        r->d[0] = set_word(r->d[0], banks[i].dst);
        r->d[1] = set_word(r->d[1], 0x000Eu);
        r->a[0] = banks[i].src;
        push_long(m, r, banks[i].ret_pc);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                         /* 0x0A46B4 rts */
    return 0;
}

int Gl_0A44F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;

    push_long(m, r, r->a[1]);                              /* 0x0A44F2 link.w a1, #$ffea */
    a1 = r->a[7];
    r->a[1] = a1;
    r->a[7] -= 0x16u;

    r->d[0] = 0u;                                          /* 0x0A44F6 moveq #$0, d0 */
    wr32(m, a1 - 0x04u, 0u);                               /* 0x0A44F8 */
    wr32(m, a1 - 0x08u, 0u);                               /* 0x0A44FC */
    wr32(m, a1 - 0x0Cu, 0u);                               /* 0x0A4500 */
    wr32(m, a1 - 0x10u, 0u);                               /* 0x0A4504 */
    wr32(m, a1 - 0x14u, 0u);                               /* 0x0A4508 */
    wr16(m, a1 - 0x16u, 0u);                               /* 0x0A450C */

    push_long(m, r, 0x000A4514u);                          /* 0x0A4510 bsr.w $a4600 */
    if (load_pal_banks(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                   /* 0x0A4514 move.w #$1, -(a7) */
    push_long(m, r, 0x000A451Eu);                          /* 0x0A4518 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A451Eu)                              /* yielded to scheduler */
        return 0;

    /* 0x0A451E..0x0A45F6 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
