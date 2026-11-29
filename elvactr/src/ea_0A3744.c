/* ROM 0x0A3744: copy 32 longs from (A1)+ into the palette, skipping the first
 * slot of every 0x40-byte page. A2 walks up from 0x440F40 in steps of 4 and a
 * copy only happens at addresses whose low 6 bits are non-zero, so 0x440F80 and
 * 0x440FC0 are skipped (writes land at 0x440F44..0x440F7C, 0x440F84..0x440FBC,
 * 0x440FC4, 0x440FC8). D0 = 0x1F counts down with dbra. D0-D1/A1-A2 are saved
 * and restored, so only palette RAM changes.
 *
 *   0A3744  movem.l d0-d1/a1-a2,-(a7)
 *   0A3748  lea.l $440f40.l,a2 ; move.w #$1f,d0
 *   0A3752  addq.l #$4,a2 ; move.l a2,d1 ; andi.w #$3f,d1 ; beq.b $a3752
 *   0A375C  move.l (a1)+,(a2) ; dbra d0,$a3752
 *   0A3762  movem.l (a7)+,d0-d1/a1-a2 ; rts */
#include "ea_auto.h"

int Ea_0A3744(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a1 = r->a[1];
    uint32_t a2 = 0x440F40u;
    uint16_t d0 = 0x001Fu;

    r->a[7] = sp - 16u;                             /* 0x0A3744 movem.l (predec) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    for (;;) {
        a2 += 4u;                                   /* 0x0A3752 addq.l #$4,a2 */
        if ((a2 & 0x003Fu) == 0u)                   /* 0x0A3754..0x0A375A beq.b */
            continue;
        wr32(m, a2, rd32(m, a1));                   /* 0x0A375C move.l (a1)+,(a2) */
        a1 += 4u;
        if (d0 == 0u)                               /* 0x0A375E dbra d0,$a3752 */
            break;
        d0--;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0A3762 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                              /* 0x0A3766 rts */
    return 0;
}
