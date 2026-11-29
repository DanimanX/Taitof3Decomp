/* ROM 0x0035D6: queue one sound command keyed by a record index. The word
 * argument at SP+4 indexes the ROM pointer table reached through A5-0x7EB4
 * (0x40014C -> 0x7BBC); the record it points at, skipping its first byte, gives
 * a channel byte (masked to 7 bits) that is tested in the channel map at
 * A5-0x7EAC (0x400154). When that channel is active the 6-byte command
 * 0x068C,<rec+1>,(SP+7),0x01,(SP+9) is staged at A5-0x7E2C and appended to the
 * 0x400-byte sound ring at 0xC00000 by 0x002E8C, and the ring index doubled
 * (as 0x002E8C leaves it) goes back to the sound port A1+0x480.
 * 0x0034FE/0x00342E are the sibling queue writers of the same family. */
#include "ea_auto.h"

int Ea_0035D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, a0, a1, a2;

    /* 0x0035D6 movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    d0 = set_word(r->d[0], rd16(m, sp + 4u));      /* 0x0035DA move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                    /* 0x0035DE movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0035E2 */
    a0 += 1u;                                      /* 0x0035E6 adda.w #$1,a0 */

    d0 = 0u;                                       /* 0x0035EA moveq #$0,d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a0); /* 0x0035EC move.b (a0),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x0035EE andi.w #$7f */

    a1 = a5 - 0x7EACu;                             /* 0x0035F2 lea.l -$7eac(a5),a1 */
    if (rd8(m, a1 + d0) == 0u)                     /* 0x0035F6 tst.b (a1,d0.w) ; 0x0035FA beq */
        goto l_3628;

    a1 = 0x00C00000u;                              /* 0x0035FC lea.l $c00000.l,a1 */
    r->a[1] = a1;                                  /* 0x002E8C reads A1 as the ring base */
    d1 = set_word(r->d[1], rd16(m, 0x00C00480u)); /* 0x003602 move.w $480(a1),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 >> 1)); /* 0x003606 lsr.w #$1,d1 */
    r->d[1] = d1;

    a2 = a5 - 0x7E2Cu;                             /* 0x003608 lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x068Cu);                          /* 0x00360C move.w #$68c,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                        /* 0x003610 move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, sp + 7u));                   /* 0x003612 move.b $1b(a7),(a2)+ */
    a2 += 1u;
    wr8(m, a2, 0x01u);                             /* 0x003616 move.b #$1,(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, sp + 9u));                   /* 0x00361A move.b $1d(a7),(a2)+ */
    a2 += 1u;
    r->a[2] = a2;

    push_long(m, r, 0x003622u);                    /* 0x00361E bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    /* 0x003622 add.w d1,d1: D1 is what 0x002E8C left (the ring index advanced
     * past the block), not the pre-call value. */
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 1));
    r->d[1] = d1;
    wr16(m, 0x00C00480u, (uint16_t)d1);            /* 0x003624 move.w d1,$480(a1) */

l_3628:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x003628 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x00362C rts */
    return 0;
}
