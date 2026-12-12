/* ROM 0x062AA2: Spawn a type 15 object and install its update callback. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a full-size 0x180-byte object slot from 0x414208..0x418A08. */
static void alloc_object(const f3mem_t *m, f3regs_t *r)
{
    uint32_t toggle = r->a[5] + 0x6209u;
    uint8_t dir;

    push_long(m, r, r->d[7]);                       /* 0x03A3B8 move.l d7,-(a7) */
    dir = (uint8_t)~rd8(m, toggle);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, toggle, dir);
    r->a[1] = 0u;
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = 0x414208u + 0x180u * ((dir & 0x80u) != 0u ? 47u - i : i);
        if (rd16(m, slot) != 0u)
            continue;
        r->a[1] = slot;
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x03904Cu + 4u * (uint32_t)(int16_t)r->d[3]));
        wr32(m, slot + 8u, r->d[0]);
        wr32(m, slot + 12u, r->d[1]);
        wr32(m, slot + 16u, r->d[2]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x7FFu);
        wr16(m, slot + 0x26u, 0x7FFu);
        break;
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;                                  /* 0x03A42C rts */
}

int Gl_062AA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    r->d[0] = rd32(m, obj + 8u); /* 0x062AA2 */
    r->d[1] = rd32(m, obj + 0xa0u); /* 0x062AA6 */
    r->d[2] = rd32(m, obj + 0xa4u); /* 0x062AAA */
    r->d[3] = 15; /* 0x062AAE */
    r->d[4] = 0x300000u | (rd16(m, r->a[5] - 0x7f08u) & 3u); /* 0x062AB0..0x062ABA */
    push_long(m, r, 0x062AC4u); /* 0x062ABE */
    alloc_object(m, r);
    if (r->a[1]) { /* 0x062AC4 */
        for (unsigned i = 0x18; i <= 0x20; i += 4)
            wr32(m, r->a[1] + i, 0); /* 0x062AC6..0x062ACE */
        wr32(m, r->a[1] + 0x28u, 0x062ADCu); /* 0x062AD2 */
    }
    r->a[7] += 4u; /* 0x062ADA */
    return 0;
}
