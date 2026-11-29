/* ROM 0x12D7DC: Ghidra labels this as a function but it is the tail of a
 * 32-bit constant table (0x10000000, 0x01000000, 0x00100000, ...); the CPU is
 * entered here so the words decode as no-ops plus `ori.b #imm,d0`, then fall
 * through into the real list-copy routine at 0x12D824.
 *
 *   12D7DC  move.b d0,d0 | ori.b #0/#$10/#$1 ... | move.l d0,d0 ...
 *           (net effect on D0: D0.b |= 0x33)
 *   12D824  link.w a6,#0 ; movem.l a0-a2,-(a7)
 *   12D82C  A0 = (8,A6) = caller arg ; while (A0) { a1=(a0)+ ; a2=(a0)+ ;
 *           8 longs (a1)+ -> (a2)+ } ; movem.l (a7)+ ; unlk a6 ; rts */
#include "ea_auto.h"

int Ea_12D7DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                 /* return address slot */
    uint32_t a6 = r->a[6];
    uint32_t a0, a1, a2;

    /* 0x12D7DC..0x12D822: table words executed as code. `move.b d0,d0` and
     * `move.l d0,d0` leave D0 alone; the ori.b immediates are
     * 0,0x10,1,0 / 0,0x10,1,0 / 0,0x20,2,0 / 0,0x20,1,0, so D0.b |= 0x33. */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((r->d[0] & 0xFFu) | 0x33u);

    /* 0x12D824 link.w a6,#0 */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], a6);
    a6 = r->a[7];
    /* 0x12D828 movem.l a0-a2,-(a7) */
    r->a[7] = a6 - 12u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    a0 = rd32(m, a6 + 8u);                 /* 0x12D82C movea.l $8(a6),a0 */
    while (rd32(m, a0) != 0u) {            /* 0x12D830 tst.l (a0) ; beq 0x12D84C */
        a1 = rd32(m, a0); a0 += 4u;        /* 0x12D836 movea.l (a0)+,a1 */
        a2 = rd32(m, a0); a0 += 4u;        /* 0x12D838 movea.l (a0)+,a2 */
        for (int i = 0; i < 7; ++i) {      /* 0x12D83A..0x12D846 move.l (a1)+,(a2)+ */
            wr32(m, a2, rd32(m, a1));
            a1 += 4u;
            a2 += 4u;
        }
        wr32(m, a2, rd32(m, a1));          /* 0x12D848 move.l (a1),(a2) */
    }

    /* 0x12D84C movem.l (a7)+,a0-a2 */
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = a6;                          /* 0x12D850 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;                     /* 0x12D852 rts */
    return 0;
}
