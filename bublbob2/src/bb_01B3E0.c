/* ROM 0x01B3E0: clear the four tilemap/gfx RAM banks at 0x610000, 0x612000
 * (0x01B3FE), 0x614000 (0x01B40A), and 0x616000 (0x800 longs each). */
#include "bb_auto.h"

/* clear 0x800 longs starting at base, preserving d0 and a0 */
static void clear_bank(const f3mem_t *m, f3regs_t *r, uint32_t base)
{
    uint32_t sp = r->a[7], sv0 = r->d[0], sva0 = r->a[0];
    uint32_t a0 = base;
    int i;

    wr32(m, sp - 8u, sv0); wr32(m, sp - 4u, sva0); /* movem.l d0/a0,-(a7) */
    for (i = 0; i < 0x800; i++, a0 += 4u)          /* 0x01B420-0x01B42A */
        wr32(m, a0, 0u);
    r->d[0] = sv0; r->a[0] = sva0;                 /* 0x01B42E movem.l (a7)+ */
    r->a[7] = sp + 4u;                             /* 0x01B432 rts */
}

/* ROM 0x01B3F2: clear 0x800 longs at 0x610000. */
static void h_01B3F2(const f3mem_t *m, f3regs_t *r)
{
    clear_bank(m, r, 0x00610000u);                 /* 0x01B3F6 */
}

/* ROM 0x01B416: clear 0x800 longs at 0x616000. */
static void h_01B416(const f3mem_t *m, f3regs_t *r)
{
    clear_bank(m, r, 0x00616000u);                 /* 0x01B41A */
}

int Bb_01B3E0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0001B3E4u);                  /* 0x01B3E0 bsr.w 0x01B3F2 */
    h_01B3F2(m, r);
    push_long(m, r, 0x0001B3E8u);                  /* 0x01B3E4 bsr.w 0x01B3FE */
    if (Bb_01B3FE(m, r) < 0) return -1;
    push_long(m, r, 0x0001B3ECu);                  /* 0x01B3E8 bsr.w 0x01B40A */
    if (Bb_01B40A(m, r) < 0) return -1;
    push_long(m, r, 0x0001B3F0u);                  /* 0x01B3EC bsr.w 0x01B416 */
    h_01B416(m, r);
    r->a[7] += 4u;                                 /* 0x01B3F0 rts */
    return 0;
}
