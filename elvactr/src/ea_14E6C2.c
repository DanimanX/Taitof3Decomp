/* ROM 0x14E6C2: stage-init "clear one line-scroll control word" hook, called
 * from the stage setup at 0x14D8A4. When the init flag A5+0x3732 is set it
 * writes 0xFF77 to 0x626230 (sprite-bank flag A5-0x7EC2 == 0) or to 0x6263CE
 * (flag != 0, predecrement), zeroes the three 9-word scroll counters at
 * A5+0x3752/0x3758/0x375E and then yields through TRAP #5; the capture stops
 * at the trap, so the routine's own exit state is the restored register set
 * with SP unchanged. */
#include "ea_auto.h"

int Ea_14E6C2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0, d0, d1;

    if (rd16(m, a5 + 0x3732u) == 0u) {             /* 0x14E6C2 tst.w ; beq.w $14e71a */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x14E6CA movem.l d0-d1/a0,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    d0 = 0u;                                       /* 0x14E6DC/0x14E6F4 move.w #$0,d0 */
    d1 = 0xFF77u;                                  /* 0x14E6E0/0x14E6F8 move.w #$ff77,d1 */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {             /* 0x14E6CE tst.w -$7ec2(a5) */
        a0 = 0x626230u;                            /* 0x14E6D6 lea.l $626230.l,a0 */
        wr16(m, a0, (uint16_t)d1);                 /* 0x14E6E4 move.w d1,(a0)+ */
        a0 += 2u;
    } else {
        a0 = 0x6263D0u;                            /* 0x14E6EE lea.l $6263d0.l,a0 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d1);                 /* 0x14E6FC move.w d1,-(a0) */
    }
    /* 0x14E6E6/0x14E6FE dbra d0: the count starts at 0, so it runs once and
     * leaves 0xFFFF in the low word of d0. */

    wr16(m, a5 + 0x3752u, 9u);                     /* 0x14E702 move.w #$9,$3752(a5) */
    wr16(m, a5 + 0x3758u, 9u);                     /* 0x14E708 */
    wr16(m, a5 + 0x375Eu, 9u);                     /* 0x14E70E */

    /* 0x14E714 movem.l (a7)+,d0-d1/a0 */
    d0 = rd32(m, sp - 12u);
    d1 = rd32(m, sp - 8u);
    a0 = rd32(m, sp - 4u);
    r->a[7] = sp;
    (void)d0; (void)d1; (void)a0;
    /* 0x14E718 trap #5 ends the captured call. */
    return 0;
}
