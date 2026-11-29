/* ROM 0x006CA2: clear the second pair of character-plane blocks - 0x2000
 * bytes of longs at 0x612000 (0x800 longs of 0) and 0x200 bytes of words at
 * 0x62A200 - and zero the four word latches at A5-0x7F0A, A5-0x7F06,
 * A5-0x7EE2 and A5-0x7EDE. D0/D1/A0/A1 are saved and restored, so only memory
 * changes.
 *
 *   006CA2  movem.l d0-d1/a0-a1,-(sp)
 *   006CA6  a0 = 0x612000 ; d0.w = 0x7FF ; d1 = 0 ; (a0)+ longs, dbra
 *   006CB8  a0 = 0x62A200 ; d0.w = 0x0FF ; (a0)+ words, dbra
 *   006CC8  four word clears at A5-0x7F0A / -0x7F06 / -0x7EE2 / -0x7EDE
 *   006CD8  movem.l (a7)+,d0-d1/a0-a1 ; rts
 */
#include "ea_auto.h"

int Ea_006CA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int i;

    /* 0x006CA2 movem.l d0-d1/a0-a1,-(a7): a1, a0, d1, d0 downward */
    r->a[7] = sp - 16u;
    wr32(m, sp - 16u, d0);
    wr32(m, sp - 12u, d1);
    wr32(m, sp - 8u, a0);
    wr32(m, sp - 4u, a1);

    d1 = 0u;                                        /* 0x006C74 moveq #0,d1 */
    a0 = 0x00612000u;                               /* 0x006CA6 lea $612000.l,a0 */
    for (i = 0; i < 0x800; i++) {                   /* 0x006C70/76/78 dbra d0 */
        wr32(m, a0, d1);
        a0 += 4u;
    }
    a0 = 0x0062A200u;                               /* 0x006CB8 lea $62A200.l,a0 */
    for (i = 0; i < 0x100; i++) {                   /* 0x006C82/86/88 dbra d0 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
    }

    wr16(m, a5 - 0x7F0Au, (uint16_t)d1);            /* 0x006CC8 */
    wr16(m, a5 - 0x7F06u, (uint16_t)d1);            /* 0x006CCC */
    wr16(m, a5 - 0x7EE2u, (uint16_t)d1);            /* 0x006CD0 */
    wr16(m, a5 - 0x7EDEu, (uint16_t)d1);            /* 0x006CD4 */

    /* 0x006CD8 movem.l (a7)+: d0/d1/a0/a1 in ascending order */
    r->d[0] = rd32(m, sp - 16u);
    r->d[1] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* the rts pops the caller PC */
    return 0;
}
