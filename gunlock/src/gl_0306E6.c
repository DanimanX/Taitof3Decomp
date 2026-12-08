/* ROM 0x0306E6: for each of 8 slots, if bit N of the mask byte at (A0) is set,
 * copy the spilled D0/D1 pair to +0x38 and D5-D7 to +0x3C of the slot block at
 * A5+0x4600+N*0x1C0; then repeat with the mask byte at (A0)+2 against
 * A5+0x5400+N*0x1C0.  D0/D1 are spilled to the stack and never restored, so
 * D1 ends up holding the last mask byte read and SP = entry SP + 4. */
#include "gl_auto.h"

int Gl_0306E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t esp = r->a[7];
    uint32_t sp;
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t base, blk, i;

    /* 0x0306E6  movem.w d0-d1,-(a7) : SP+0 = D0 low word, SP+2 = D1 low word */
    sp = esp - 4u;
    r->a[7] = sp;
    wr16(m, sp + 0u, (uint16_t)r->d[0]);
    wr16(m, sp + 2u, (uint16_t)r->d[1]);

    /* 0x0306EA  move.b (a0),d1  (zero-extended into the whole data register) */
    r->d[1] = rd8(m, a0);
    if (r->d[1] != 0u) {                            /* 0x0306EC beq.b $3070E not taken */
        base = a5 + 0x4600u;                        /* 0x0306EE lea.l $4600(a5),a1 */
        for (i = 0u; i < 8u; i++) {                 /* 0x0306F2/4 moveq #0,d4 ; moveq #8,d0 */
            blk = base + i * 0x1C0u;                /* 0x030704 lea.l $1c0(a1),a1 */
            if ((r->d[1] >> i) & 1u) {              /* 0x0306F6 btst.l d4,d1 */
                wr32(m, blk + 0x38u, rd32(m, sp));      /* 0x0306FA move.l (a7),$38(a1) */
                wr32(m, blk + 0x3Cu, d5);           /* 0x0306FE movem.l d5-d7,$3c(a1) */
                wr32(m, blk + 0x40u, d6);
                wr32(m, blk + 0x44u, d7);
            }
        }
    }

    /* 0x03070E  move.b $2(a0),d1 */
    r->d[1] = rd8(m, a0 + 2u);
    if (r->d[1] != 0u) {                            /* 0x030712 beq.b $30734 not taken */
        base = a5 + 0x5400u;                        /* 0x030714 lea.l $5400(a5),a1 */
        for (i = 0u; i < 8u; i++) {                 /* 0x030718/1A moveq #0,d4 ; moveq #8,d0 */
            blk = base + i * 0x1C0u;                /* 0x03072A lea.l $1c0(a1),a1 */
            if ((r->d[1] >> i) & 1u) {              /* 0x03071C btst.l d4,d1 */
                wr32(m, blk + 0x38u, rd32(m, sp));      /* 0x030720 move.l (a7),$38(a1) */
                wr32(m, blk + 0x3Cu, d5);           /* 0x030724 movem.l d5-d7,$3c(a1) */
                wr32(m, blk + 0x40u, d6);
                wr32(m, blk + 0x44u, d7);
            }
        }
    }

    /* 0x030734  addq.l #$4,a7  (undoes the movem spill) ; 0x030736 rts */
    r->a[7] = esp + 4u;
    return 0;
}
