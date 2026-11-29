/* ROM 0x00369A: emit sound-command record 0x68C (queue id 7) for object index
 * (SP+4).w, but only when the object's frame byte block[1]&0x7F has a live
 * gate in the A5-0x7EAC table:
 *
 *   00369A  movem.l {D0 D1 A0 A1 A2},-(SP)
 *   00369E  D0.w = word arg at SP+4 (object index)
 *   0036A2  A0 = long[A5-0x7EB4][index] ; A0++ ; D0 = zero-extended byte (A0)
 *   0036B2  D0 &= 0x7F ; A1 = A5-0x7EAC
 *   0036BA  tst.b (A1,D0.w) ; beq to the epilogue (gate off: nothing happens)
 *   0036C0  A1 = 0xC00000 (sound DPRAM) ; D1.w = word[0xC00480] >> 1
 *   0036CC  word[A5-0x7E1C] = 0xFFFF ; word[A5-0x7E1A] = 0
 *   0036D6  byte[A5-0x7E19] = byte arg at SP+9 (0x3706's scale)
 *   0036DC  bsr 0x3706  -> folds byte[A5-0x7E18] (the record's angle)
 *   0036E0  A2 = A5-0x7E2C ; (A2)+ = 0x068C, (A0), $1b(A7), 0x07, A5-0x7E18
 *   0036F6  bsr 0x2E8C  -> copies 7 bytes of the record into DPRAM at D1
 *   0036FA  D1 += D1 ; word[0xC00480] = D1 (ring pointer, advanced by 6)
 *   003700  movem.l (SP)+,{D0 D1 A0 A1 A2} ; rts
 *
 * Everything else is restored by the movem, so only Work RAM bytes
 * 0x4001D4..0x4001D9 / 0x4001E4..0x4001E8 and the sound DPRAM change. The
 * byte copied into the record is the RAW block byte, not the masked one. */
#include "ea_auto.h"

int Ea_00369A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t e_d0 = r->d[0], e_d1 = r->d[1];
    uint32_t e_a0 = r->a[0], e_a1 = r->a[1], e_a2 = r->a[2];
    uint32_t a0, a2;
    uint16_t idx;
    uint8_t frame, arg1;

    r->a[7] = sp - 20u;                            /* 0x00369A movem.l */
    wr32(m, r->a[7] + 0u, e_d0);
    wr32(m, r->a[7] + 4u, e_d1);
    wr32(m, r->a[7] + 8u, e_a0);
    wr32(m, r->a[7] + 12u, e_a1);
    wr32(m, r->a[7] + 16u, e_a2);

    /* 0x00369E..0x0036B2: object block -> frame byte, index masked to 7 bits */
    a0 = rd32(m, a5 - 0x7EB4u);                    /* 0x0036A2 block pointer table */
    a0 += (uint32_t)((int32_t)(int16_t)rd16(m, sp + 4u) * 4); /* 0x00369E/0036A6 */
    a0 = rd32(m, a0);                              /* 0x0036A6 movea.l (A0,D0.w*4),A0 */
    a0 += 1u;                                      /* 0x0036AA adda.w #1 */
    frame = rd8(m, a0);                            /* 0x0036B0 move.b (A0),D0 */
    idx = (uint16_t)((uint16_t)frame & 0x007Fu);   /* 0x0036B2 andi.w #$7f */

    if (rd8(m, a5 - 0x7EACu + (uint32_t)idx) == 0u) /* 0x0036B6..0x0036BE */
        goto out;                                  /* gate off: nothing emitted */

    /* 0x0036C0..0x0036CA: A1 = sound DPRAM, D1.w = ring write index */
    r->a[1] = 0x00C00000u;                         /* 0x0036C0 lea.l $c00000.l,A1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, 0x00C00480u) >> 1));

    /* 0x0036CC..0x0036D6: arm 0x3706 and store its scale (byte arg at SP+9) */
    wr16(m, a5 - 0x7E1Cu, 0xFFFFu);                /* 0x0036CC move.w #$ffff */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x0036D2 clr.w */
    wr8(m, a5 - 0x7E19u, rd8(m, sp + 9u));         /* 0x0036D6 move.b $1d(A7) */

    push_long(m, r, 0x0036E0u);                    /* 0x0036DC bsr.w $3706 */
    (void)Ea_003706(m, r);
    r->a[1] = 0x00C00000u;                         /* A1 unchanged by 0x3706 */

    /* 0x0036E0..0x0036F2: 6-byte record at A5-0x7E2C */
    arg1 = rd8(m, sp + 7u);                        /* 0x0036EA $1b(A7) */
    a2 = a5 - 0x7E2Cu;
    wr16(m, a2, 0x068Cu); a2 += 2u;                /* 0x0036E4 move.w #$68c,(A2)+ */
    wr8(m, a2, frame); a2 += 1u;                   /* 0x0036E8 move.b (A0),(A2)+ */
    wr8(m, a2, arg1); a2 += 1u;                    /* 0x0036EA move.b $1b(A7),(A2)+ */
    wr8(m, a2, 0x07u); a2 += 1u;                   /* 0x0036EE move.b #$7,(A2)+ */
    wr8(m, a2, rd8(m, a5 - 0x7E18u)); a2 += 1u;    /* 0x0036F2 A5-0x7E18,(A2)+ */
    r->a[2] = a2;

    push_long(m, r, 0x0036FAu);                    /* 0x0036F6 bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    /* 0x0036FA/0x0036FC: ring pointer = 2 * (index advanced by the copy) */
    {
        uint16_t d1 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
        wr16(m, 0x00C00480u, d1);
    }

out:
    /* 0x003700 movem.l (A7)+,{D0 D1 A0 A1 A2} ; 0x003704 rts */
    r->d[0] = e_d0; r->d[1] = e_d1;
    r->a[0] = e_a0; r->a[1] = e_a1; r->a[2] = e_a2;
    r->a[7] = sp + 4u;
    return 0;
}
