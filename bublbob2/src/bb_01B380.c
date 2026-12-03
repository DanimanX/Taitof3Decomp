/* ROM 0x01B380: restart the object script at A0 and update its facing bit. */
#include "bb_auto.h"

int Bb_01B380(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6], sp = r->a[7];
    uint8_t flags, facing;

    wr32(m, obj + 0x26u, r->a[0]);             /* 0x01B380 move.l */
    wr32(m, obj + 0x2Au, rd32(m, obj + 0x26u)); /* 0x01B384 move.l */
    wr16(m, obj + 0x2Eu, 0u);                  /* 0x01B38A move.w; 0x01B390 bra */
    facing = rd8(m, obj + 3u) & 1u;            /* 0x01B3C6-0x01B3CC btst; sne */
    flags = rd8(m, obj);                       /* 0x01B3CE-0x01B3D2 btst; sne */
    facing ^= (flags >> 4) & 1u;               /* 0x01B3D4 eor */
    wr8(m, obj, (uint8_t)((flags & ~2u) | (facing << 1))); /* 0x01B3D6 bfins */

    r->d[0] = rd32(m, sp);                     /* 0x01B3DA movem.l */
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[6] = rd32(m, sp + 12u);
    r->pc = rd32(m, sp + 16u) & 0xFFFFFFu;    /* 0x01B3DE rts */
    r->a[7] = sp + 20u;
    return 0;
}
