/* ROM 0x002C50: Queue palette copy command (cmd 0) converting RGB555 entries to 24-bit RGB */
#include "gl_auto.h"

static uint32_t rgb555_to_rgb888(const f3mem_t *m, uint16_t w)
{
    uint32_t r_idx = (uint32_t)((w & 0x7C00u) >> 10);
    uint32_t g_idx = (uint32_t)((w & 0x03E0u) >> 5);
    uint32_t b_idx = (uint32_t)(w & 0x001Fu);

    return rd32(m, 0x0029A8u + r_idx * 4u)
         + rd32(m, 0x002A28u + g_idx * 4u)
         + rd32(m, 0x002AA8u + b_idx * 4u);
}

int Gl_002C50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d1 = r->d[1] & 0xFFFFu;             /* 0x002C58 andi.l #$ffff, d1 */
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d4;
    uint16_t d7;

    r->a[7] = sp - 36u;                          /* 0x002C50 movem.l d0-d5/d7/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[7]);
    wr32(m, r->a[7] + 28u, r->a[0]);
    wr32(m, r->a[7] + 32u, r->a[1]);

    wr8(m, a5 - 0x6A68u, 0xFFu);                 /* 0x002C54 st.b -$6a68(a5) */
    a1 = rd32(m, a5 - 0x5DA4u);                  /* 0x002C64 movea.l -$5da4(a5), a1 */
    d4 = a1 + (d1 * 4u);                         /* 0x002C5E..0x002C6A */
    if (d4 > 0x00402250u) {                      /* 0x002C6C..0x002C7C (no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x6A68u, 0u);
        r->a[7] = sp + 4u;
        return 0;
    }

    wr16(m, a1, 0u);                             /* 0x002C7E move.w #0, (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)d1);              /* 0x002C82 move.w d1, (a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[0]);         /* 0x002C84 move.w d0, (a1)+ */
    a1 += 8u;                                    /* 0x002C86 addq.l #2, a1 */

    d7 = (uint16_t)d1;                           /* 0x002C92 move.w d1, d7 */
    do {                                         /* 0x002C94..0x002CB8 */
        uint16_t w = rd16(m, a0);
        a0 += 2u;
        wr32(m, a1, rgb555_to_rgb888(m, w));
        a1 += 4u;
    } while (d7-- != 0u);

    wr32(m, a5 - 0x5DA4u, a1);                   /* 0x002CBC move.l a1, -$5da4(a5) */
    wr8(m, a5 - 0x6A68u, 0u);                    /* 0x002CC0 sf.b -$6a68(a5) */
    r->a[7] = sp + 4u;                           /* 0x002CC4..0x002CC8 movem.l; rts */
    return 0;
}
