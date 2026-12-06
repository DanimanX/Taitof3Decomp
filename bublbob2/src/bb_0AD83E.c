/* ROM 0x0AD83E: lower the display levels and tear down the overlay
 * when the subtraction borrows.
 * Fixed (round 2): the inline 0x01B416 helper now writes its movem.l
 * d0/a0,-(a7) save frame (the ROM saves both, then restores them). */
#include "bb_auto.h"

/* ROM 0x01B416: clear the 0x2000-byte text plane at 0x616000. */
static void clear_text_plane(const f3mem_t *m, f3regs_t *r)
{
    /* 0x01B416 movem.l d0/a0,-(a7): d0 at the lowest address, a0 above it */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    for (uint32_t addr = 0x616000u; addr < 0x618000u; addr += 4u) /* 0x01B41A-0x01B42A */
        wr32(m, addr, 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;        /* 0x01B42A dbra -> 0xFFFF */
    r->a[0] = rd32(m, r->a[7] + 4u);                    /* 0x01B42E movem.l (a7)+,d0/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u + 4u;                                 /* 0x01B432 rts */
}

int Bb_0AD83E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], levels = a5 + 0x6D68u;
    uint16_t old = rd16(m, levels);

    wr16(m, levels, (uint16_t)(old - 0x0808u));        /* 0x0AD83E */
    if (old < 0x0808u) {                              /* 0x0AD844 */
        push_long(m, r, 0x0AD84Eu);                     /* 0x0AD848 */
        clear_text_plane(m, r);
        wr32(m, a5 - 0x7D78u, 0u);                     /* 0x0AD84E */
        wr32(m, a5 - 0x7D64u, 0u);                     /* 0x0AD852 */
        wr16(m, levels, 0u);                            /* 0x0AD856 */
        wr32(m, r->a[4], 0u);                           /* 0x0AD85A */
    }
    r->a[7] += 4u;                                      /* 0x0AD846 / 0x0AD85C */
    return 0;
}
