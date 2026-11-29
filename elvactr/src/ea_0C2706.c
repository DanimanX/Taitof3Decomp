/* ROM 0x0C2706: fetch the script record pointer from (([$72,A4])) and, when
 * its +0xC long has the 0x1000 hook bit set, run 0x14FD52 with A4 as the
 * argument (saving D1-D3/A0/A1/A4 around the call):
 *
 *   0C2706  movea.l ([$72,a4]),a0      ; A0 = long at (long at A4+0x72)
 *   0C270C  D0 = A0+0xC  ;  0C2710 andi.l #$1000,D0  ;  0C2716 beq 0x0C272A
 *   0C2718  movem.l {D1-D3 A0 A1 A4},-(SP) ; move.l a4,-(SP) ; jsr $14fd52
 *   0C2724  addq.w #4,SP ; movem.l (SP)+,{...} ; rts */
#include "ea_auto.h"

int Ea_0C2706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0;

    /* 0x0C2706 movea.l ([$72,a4]),a0 : memory-indirect through A4+0x72 */
    a0 = rd32(m, rd32(m, a4 + 0x0072u));
    r->a[0] = a0;

    /* 0x0C270C move.l $c(a0),d0 ; 0x0C2710 andi.l #$1000,d0 ; 0x0C2716 beq */
    r->d[0] = rd32(m, a0 + 0x000Cu);                /* 0x0C270C */
    r->d[0] &= 0x1000u;                             /* 0x0C2710 */
    if (r->d[0] == 0u) {
        r->a[7] = sp + 4u;                          /* 0x0C272A rts */
        return 0;
    }

    /* 0x0C2718 movem.l d1-d3/a0-a1/a4,-(a7) : lowest address = D1 */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, a4);

    push_long(m, r, a4);                            /* 0x0C271C move.l a4,-(a7) */
    push_long(m, r, 0x000C2724u);                   /* 0x0C271E jsr $14fd52 */
    Ea_14FD52(m, r);
    r->a[7] += 4u;                                  /* 0x0C2724 addq.w #4,a7 */

    /* 0x0C2726 movem.l (a7)+,d1-d3/a0-a1/a4 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                              /* 0x0C272A rts */
    return 0;
}
