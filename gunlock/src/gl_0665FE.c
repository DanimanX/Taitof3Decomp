/* ROM 0x0665FE: initialize the object's timing fields, clear velocity, and start its delay. */
#include "gl_auto.h"

int Gl_0665FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x0665FE move.w; 0x066602 andi.w */
    uint16_t phase = rd16(m, r->a[5] - 0x7F0Au) & 0xFF00u;
    r->d[0] = set_word(r->d[0], phase);
    /* 0x066606 / 0x06660A / 0x06660E / 0x066612 move.w */
    wr16(m, obj + 0x38u, phase);
    wr16(m, obj + 0x98u, phase);
    wr16(m, obj + 0x9Au, phase);
    wr16(m, obj + 0x68u, phase);
    /* 0x066616 / 0x06661A / 0x06661E clr.l */
    wr32(m, obj + 0x18u, 0u);
    wr32(m, obj + 0x1Cu, 0u);
    wr32(m, obj + 0x20u, 0u);
    /* 0x066622 bra; 0x066660 move.l; 0x066668 move.w; 0x06666E subq.w */
    wr32(m, obj + 4u, 0x06666Eu);
    wr16(m, obj + 0x60u, 0x20u);
    wr16(m, obj + 0x60u, rd16(m, obj + 0x60u) - 1u);
    /* 0x066672 bmi cannot be taken after loading $20; 0x066674 rts */
    r->a[7] += 4u;
    return 0;
}
