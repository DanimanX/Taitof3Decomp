/* ROM 0x006C66: clear the two character-plane blocks - 0x2000 bytes of longs
 * at 0x610000 (0x800 words of 0) and 0x200 bytes of words at 0x62A000 - and
 * zero the four word latches at A5-0x7F12, A5-0x7F0E, A5-0x7EEA and A5-0x7EE6.
 * D0/D1/A0/A1 are saved and restored, so only memory changes.
 *
 *   006C66  movem.l d0-d1/a0-a1,-(sp)
 *   006C6A  a0 = 0x610000 ; d0.w = 0x7FF ; d1 = 0 ; (a0)+ longs, dbra
 *   006C7C  a0 = 0x62A000 ; d0.w = 0x0FF ; (a0)+ words, dbra
 *   006C8C  four word clears at A5-0x7F12 / -0x7F0E / -0x7EEA / -0x7EE6
 *   006C9C  movem.l (a7)+,d0-d1/a0-a1 ; rts
 */
#include "ea_auto.h"

int Ea_006C66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int i;

    /* 0x006C66 movem.l d0-d1/a0-a1,-(a7): a1, a0, d1, d0 downward */
    r->a[7] = sp - 16u;
    wr32(m, sp - 16u, d0);
    wr32(m, sp - 12u, d1);
    wr32(m, sp - 8u, a0);
    wr32(m, sp - 4u, a1);

    d1 = 0u;                                        /* 0x006C74 moveq #0,d1 */
    a0 = 0x00610000u;                               /* 0x006C6A lea $610000.l,a0 */
    for (i = 0; i < 0x800; i++) {                   /* 0x006C70/76/78 dbra d0 */
        wr32(m, a0, d1);
        a0 += 4u;
    }
    a0 = 0x0062A000u;                               /* 0x006C7C lea $62A000.l,a0 */
    for (i = 0; i < 0x100; i++) {                   /* 0x006C82/86/88 dbra d0 */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
    }

    wr16(m, a5 - 0x7F12u, (uint16_t)d1);            /* 0x006C8C */
    wr16(m, a5 - 0x7F0Eu, (uint16_t)d1);            /* 0x006C90 */
    wr16(m, a5 - 0x7EEAu, (uint16_t)d1);            /* 0x006C94 */
    wr16(m, a5 - 0x7EE6u, (uint16_t)d1);            /* 0x006C98 */

    /* 0x006C9C movem.l (a7)+: d0/d1/a0/a1 in ascending order */
    r->d[0] = rd32(m, sp - 16u);
    r->d[1] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                              /* the rts pops the caller PC */
    return 0;
}
