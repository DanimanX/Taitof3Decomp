/* ROM 0x00336E: queue a short 4-byte sound command (0x0486,id,volume) for the
 * record that the word argument at SP+4 selects from the pointer table whose
 * base is the long at A5-0x7EB4 (gameplay leaves it = 0x7BBC, the ROM table of
 * record pointers). The record is read at +1 (id, masked to 7 bits) and +2 (its
 * default volume): the id must have a non-zero byte in the 128-byte "loaded id"
 * table at A5-0x7EAC, otherwise the routine returns without doing anything. On
 * the live path it takes the ring write index from A1+0x480 (A1 = 0xC00000) and
 * halves it; a negative volume byte at SP+7 is replaced by the record's default
 * volume at record+2. It then arms the volume ramp (A5-0x7E1C = 0xFFFF, the
 * word A5-0x7E1A = 0x00VV from the requested volume), calls 0x3706 to compute
 * the 7-bit output volume into A5-0x7E18, stages 0x0486,<id>,<volume> at
 * A5-0x7E2C and lets 0x2E8C append it to the 0x400-byte sound ring at
 * 0xC00000. The doubled (advanced) ring index goes back to A1+0x480.
 *
 * Every register is saved and restored; only Work RAM and sound DPRAM change. */
#include "ea_auto.h"

int Ea_00336E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint32_t a0, a2;

    /* 0x00336E movem.l d0-d1/a0-a2,-(a7): D0,D1,A0,A1,A2 at sp-20..sp-4 */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    /* 0x3372 move.w $18(a7),d0 = the word argument at SP+4 */
    d0 = set_word(r->d[0], rd16(m, sp + 4u));
    /* 0x3376 movea.l -$7eb4(a5),a0 ; 0x337A movea.l (a0,d0.w*4),a0 */
    a0 = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    a0 += 1u;                                      /* 0x337E adda.w #$1,a0 */

    d0 = 0u;                                       /* 0x3382 moveq #$0,d0 */
    d0 = set_word(d0, (uint16_t)rd8(m, a0));       /* 0x3384 move.b (a0),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x3386 andi.w #$7f */
    /* 0x338A lea.l -$7eac(a5),a1 ; 0x338E tst.b (a1,d0.w) ; 0x3392 beq.b */
    if (rd8(m, a5 - 0x7EACu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) == 0u)
        goto l_d8;

    r->a[1] = 0x00C00000u;                         /* 0x3394 lea.l $c00000.l,a1 */
    d1 = set_word(r->d[1], rd16(m, 0x00C00480u));  /* 0x339A move.w $480(a1),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 >> 1)); /* 0x339E lsr.w #$1,d1 */
    r->d[1] = d1;
    if ((int8_t)rd8(m, sp + 7u) < 0) {             /* 0x33A0 tst.b $1b(a7) ; bpl.b */
        wr8(m, sp + 7u, rd8(m, a0 + 1u));          /* 0x33A6 move.b $1(a0),$1b(a7) */
    }
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                /* 0x33AC move.w #$ffff */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x33B2 clr.w */
    /* 0x33B6 move.b $1b(a7),-$7e19(a5): low byte of the 0x00VV ramp word */
    wr8(m, a5 - 0x7E19u, rd8(m, sp + 7u));
    push_long(m, r, 0x33C0u);                      /* 0x33BC bsr.w $3706 */
    (void)Ea_003706(m, r);

    a2 = a5 - 0x7E2Cu;                             /* 0x33C0 lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x0486u);                          /* 0x33C4 move.w #$486,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                        /* 0x33C8 move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a5 - 0x7E18u));              /* 0x33CA move.b -$7e18(a5),(a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x33D2u);                      /* 0x33CE bsr.w $2e8c */
    (void)Ea_002E8C(m, r);
    /* 0x33D2 add.w d1,d1 ; 0x33D4 move.w d1,$480(a1) */
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 1));
    r->d[1] = d1;
    wr16(m, 0x00C00480u, (uint16_t)d1);

l_d8:
    /* 0x33D8 movem.l (a7)+,d0-d1/a0-a2 ; 0x33DC rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;
    return 0;
}
