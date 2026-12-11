/* ROM 0x03D3C4: Initialize the sprite animation and run its first update. */
#include "gl_auto.h"

int Gl_03D3C4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    wr8(m, a4 + 0x62u, 0u);                          /* 0x03D3C4 clr.b */
    if (rd8(m, a4 + 0x40u) == 0u)                   /* 0x03D3C8 tst.b, 0x03D3CC bne */
        wr32(m, a4 + 0x64u, 0xC596Eu);              /* 0x03D3CE move.l, 0x03D3D6 bra */
    else
        wr32(m, a4 + 0x64u, 0xC566Eu);              /* 0x03D3D8 (no capture reaches it yet, not counted) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x03D3E0 move.b */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xC0u);   /* 0x03D3E4 andi.w */
    r->d[0] += 0x12u;                                /* 0x03D3E8 addi.w */
    wr16(m, a4 + 0x46u, r->d[0]);                    /* 0x03D3EC move.w */
    r->d[0] = 0u;                                    /* 0x03D3F0 moveq */
    r->d[0] = rd8(m, a4 + 0x42u);                    /* 0x03D3F2 move.b */
    wr16(m, a4 + 0x44u, r->d[0]);                    /* 0x03D3F6 move.w */
    r->d[0] = rd8(m, a4 + 0x43u);                    /* 0x03D3FA move.b */
    r->d[0] = (uint8_t)(r->d[0] + 4u);               /* 0x03D3FE addq.b */
    r->d[0] >>= 3;                                   /* 0x03D400 lsr.b */
    r->d[0] &= 0x1Fu;                                /* 0x03D402 andi.w */
    wr16(m, a4 + 0x60u, r->d[0]);                    /* 0x03D406 move.w */
    wr32(m, a4 + 4u, 0x03D412u);                    /* 0x03D40A move.l */
    return Gl_03D412(m, r);
}
