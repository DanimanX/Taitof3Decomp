/* ROM 0x004F82: blanks both sprite-RAM halves (0x600000 and 0x608000) with the
 * 8-word empty sprite record and re-seeds the A5+0x1CE2 sprite queue pointers:
 *
 *   004F82  movem.l {D0 A0 A1},-(SP)
 *   004F86  A0 = 0x600000 ; A1 = 0x608000 (lea (bd,A0),A1 with the index
 *           suppressed: full-format extension word 0x8170, bd = 0x00008000)
 *   004F94  D0 = 0x7FF
 *   004F98..004FE8  per 16-byte record: 0, 0xFFFF, 0xFF0, 0xFF0, 0, 0, 0, 0
 *           at (A0) and the same at (A1); A0 += 0x10 ; A1 += 0x10 ; dbra D0
 *   004FEC  A5+0x1CE2 = 0x600310 ; A5+0x1CE6 = 0x600310 ; A5+0x1CEA = 0x608310
 *   005004  A5+0x1CD6 = 0 ; A5+0x1CDA = 0 ; A5+0x1CDE &= 0xFFED
 *   005012  movem.l (SP)+ ; rts
 *
 * 0x800 records x 0x10 bytes = the whole 0x8000-byte half. Every register is
 * restored; only sprite RAM and the A5 queue block change. */
#include "ea_auto.h"

int Ea_004F82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, base;
    uint16_t v;

    r->a[7] = sp - 12u;                            /* 0x004F82 movem.l */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 = 0x600000u;                                /* 0x004F86 */
    a1 = 0x608000u;                                /* 0x004F8C */

    for (base = 0u; base < 0x8000u; base += 0x10u) { /* 0x004F98..0x004FE8 */
        wr16(m, a0 + base + 0x0u, 0x0000u);
        wr16(m, a1 + base + 0x0u, 0x0000u);
        wr16(m, a0 + base + 0x2u, 0xFFFFu);
        wr16(m, a1 + base + 0x2u, 0xFFFFu);
        wr16(m, a0 + base + 0x4u, 0x0FF0u);
        wr16(m, a1 + base + 0x4u, 0x0FF0u);
        wr16(m, a0 + base + 0x6u, 0x0FF0u);
        wr16(m, a1 + base + 0x6u, 0x0FF0u);
        wr16(m, a0 + base + 0x8u, 0x0000u);
        wr16(m, a1 + base + 0x8u, 0x0000u);
        wr16(m, a0 + base + 0xAu, 0x0000u);
        wr16(m, a1 + base + 0xAu, 0x0000u);
        wr16(m, a0 + base + 0xCu, 0x0000u);
        wr16(m, a1 + base + 0xCu, 0x0000u);
        wr16(m, a0 + base + 0xEu, 0x0000u);
        wr16(m, a1 + base + 0xEu, 0x0000u);
    }

    wr32(m, a5 + 0x1CE2u, 0x00600310u);            /* 0x004FEC */
    wr32(m, a5 + 0x1CE6u, 0x00600310u);            /* 0x004FF4 */
    wr32(m, a5 + 0x1CEAu, 0x00608310u);            /* 0x004FFC */
    wr32(m, a5 + 0x1CD6u, 0u);                     /* 0x005004 */
    wr32(m, a5 + 0x1CDAu, 0u);                     /* 0x005008 */
    v = (uint16_t)(rd16(m, a5 + 0x1CDEu) & 0xFFEDu); /* 0x00500C */
    wr16(m, a5 + 0x1CDEu, v);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x005012 movem.l (SP)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;
    return 0;
}
