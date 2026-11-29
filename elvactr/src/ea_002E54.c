/* ROM 0x002E54: sound driver reset — clears the 0xC80100 control word, wipes
 * the 0x800-byte DPRAM block at 0xC00000 with zero longs, then seeds the
 * pending-record pointer (A5-0x7EB4 = 0x40014C) with 0x7BBC and clears the
 * byte that follows it (0x400150). Every register is saved and restored. */
#include "ea_auto.h"

int Ea_002E54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];
    uint32_t a4 = r->a[4], a6 = r->a[6];
    uint32_t a0v;
    int i;

    /* 0x002E54 movem.l d0-d7/a0-a6,-(a7) : 15 longs */
    r->a[7] = sp - 60u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d4);
    wr32(m, r->a[7] + 20u, d5);
    wr32(m, r->a[7] + 24u, d6);
    wr32(m, r->a[7] + 28u, d7);
    wr32(m, r->a[7] + 32u, a0);
    wr32(m, r->a[7] + 36u, a1);
    wr32(m, r->a[7] + 40u, a2);
    wr32(m, r->a[7] + 44u, a3);
    wr32(m, r->a[7] + 48u, a4);
    wr32(m, r->a[7] + 52u, a5);
    wr32(m, r->a[7] + 56u, a6);

    wr16(m, 0xC80100u, 0u);                        /* 0x002E58 sound ctrl word := 0 */

    /* 0x002E60 lea.l $c00000.l,a0 ; 0x002E66 move.w #$1ff,d0 ;
     * 0x002E6A moveq #0,d1 ; 0x002E6C move.l d1,(a0)+ ; 0x002E6E dbra d0,$2e6c
     * 0x1FF..0 then the 0xFFFF exit: 0x200 long clears (0x800 bytes). */
    a0v = 0xC00000u;
    for (i = 0; i < 0x200; i++)
        wr32(m, a0v + (uint32_t)i * 4u, 0u);

    wr32(m, a5 - 0x7EB4u, 0x00007BBCu);            /* 0x002E72 -> 0x40014C */
    wr8(m, a5 - 0x7EB0u, 0u);                      /* 0x002E7A -> 0x400150 */

    wr16(m, 0xC80000u, 0u);                        /* 0x002E7E sound master := 0 */

    /* 0x002E86 movem.l (a7)+,d0-d7/a0-a6 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[5] = rd32(m, r->a[7] + 52u);
    r->a[6] = rd32(m, r->a[7] + 56u);
    r->a[7] = sp + 4u;                             /* 0x002E8A rts pops the PC */
    return 0;
}
