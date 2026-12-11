/* ROM 0x0ADDA2: Spawn 3 child 0x70 objects with parameters from 0x0ADE0C via 0x03A3B8, linking their parent pointer A4+0x14, and clear (A4) when timer > 0x380. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a free 0x180-byte object slot from 0x414208..0x418A08. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w = 0x002Fu;
    uint8_t dir;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7, -(a7) */
    dir = (uint8_t)~rd8(m, a5 + 0x6209u);               /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, dir);

    if ((dir & 0x80u) == 0u) {
        a1 = 0x00414208u;                               /* 0x03A3C0 */
        for (;;) {
            if (rd16(m, a1) == 0u)
                goto found;
            a1 += 0x0180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu)
                goto empty;
        }
    } else {
        a1 = 0x00418A08u;                               /* 0x03A3DE */
        for (;;) {
            a1 -= 0x0180u;
            if (rd16(m, a1) == 0u)
                goto found;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu)
                goto empty;
        }
    }

empty:
    /* 0x03A3D6 / 0x03A3F4 (no capture reaches it yet, not counted) */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return;

found:
    /* 0x03A3FC..0x03A42C */
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
}

int Gl_0ADDA2(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_addrs[3] = {0x000ADDC2u, 0x000ADDDAu, 0x000ADDF2u};
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x000ADE0Cu;                          /* 0x0ADDAA lea.l $ade0c.l, a0 */
    uint32_t timer;

    /* 0x0ADDA2  move.l #$addf8, $4(a4) */
    wr32(m, a4 + 0x04u, 0x000ADDF8u);

    /* 0x0ADDB0..0ADDF2  spawn 3 objects */
    for (unsigned i = 0; i < 3u; ++i) {
        r->d[0] = 0x14u;
        r->d[1] = rd32(m, a0);
        a0 += 4u;
        r->d[2] = 0x00000380u;
        r->d[3] = 0x70u;
        r->a[0] = a0;
        push_long(m, r, ret_addrs[i]);
        sGl_03A3B8(m, r);
        wr32(m, r->a[1] + 0x14u, rd32(m, a4 + 0x14u));
    }

    /* 0x0ADDF8..0ADE0A */
    timer = rd32(m, rd32(m, a4 + 0x14u) + 0x68u);
    if (timer > 0x0380u)
        wr16(m, a4, 0u);                                /* 0x0ADE08 clr.w (a4) */
    r->a[7] = sp + 4u;                                  /* 0x0ADE06 / 0x0ADE0A rts */
    return 0;
}
