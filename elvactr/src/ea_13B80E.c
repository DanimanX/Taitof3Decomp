/* ROM 0x13B80E: post the four 0x18-byte sub-sprite slots of the display block
 * at A4 (origin words at A4+0x1E/+0x22, slots from A4+0x5E) into the sprite
 * queue A5+0x1D1C (free-slot count A5+0x1CFE), one 18-byte record per slot
 * whose index word at +4 selects the descriptor record in the ROM table
 * 0x13B904 and is skipped when above 0x13.  The whole body is guarded by the
 * sprite-queue lock A5+0x34FE: set means "return at once".
 *
 *   13B80E  tst.w $34fe(a5) ; beq $13B818 ; rts
 *   13B818  movem.l d0-d7/a0-a4,-(SP)
 *   13B81C  bsr $13B876            ; D0/D1 = origin - camera, A4 += 0x5E
 *   13B820  move.w #3,-(SP)        ; 4 slots, counter word lives on the stack
 *   13B824  cmpi.w #$13,$4(a4) ; bhi skip ; bsr $13B894
 *   13B832  lea $18(a4),a4 ; subq.w #1,(SP) ; bpl $13B824
 *   13B83A  addq.w #2,SP ; movem.l (SP)+,... ; rts
 *
 * The helper 0x13B894 (one slot) ends in bsr 0x13B876's residue on the stack,
 * so both the 0x13B820 and 0x13B832 return addresses stay in Work RAM. */
#include "ea_auto.h"

/* ROM 0x13B894: post one slot A4 (sub-index word +2, index word +4, offsets
 * +8/+0xC) placed at (D0,D1).  A negative index word bails out at 0x13B8FA. */
static void s_13B894(const f3mem_t *m, f3regs_t *r, uint16_t d0, uint16_t d1)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];
    uint16_t d2, d3, d4, d5, d6, d7, idx;
    uint32_t a0, a3;

    /* 0x13B894 tst.w $4(a4) ; 0x13B898 bmi.w $13b8fa */
    if ((int16_t)rd16(m, a4 + 4u) < 0) {
        r->a[7] += 4u;                                /* 0x13B8FA rts */
        return;
    }

    /* 0x13B89C..0x13B8A4: slot position = origin + slot offsets */
    d2 = (uint16_t)(d0 + rd16(m, a4 + 8u));
    d3 = (uint16_t)(d1 + rd16(m, a4 + 0xCu));

    /* 0x13B8A8..0x13B8B4: descriptor record [long ptr][word][word] at
     * 0x13B904 + index*8 */
    idx = rd16(m, a4 + 4u);
    a0 = 0x13B904u + (uint32_t)((int32_t)(int16_t)idx * 8);
    a3 = rd32(m, a0);
    d4 = rd16(m, a0 + 4u);
    d5 = rd16(m, a0 + 6u);

    /* 0x13B8B6..0x13B8C8: sub-index != 0 selects a frame inside the
     * descriptor, and the whole base offset becomes negative */
    d6 = rd16(m, a4 + 2u);
    if (d6 != 0u) {
        d7 = (uint16_t)(rd16(m, a3 + 2u) + 1u);
        d7 = (uint16_t)(d7 << 4);
        d4 = (uint16_t)(d4 + d7);
        d4 = (uint16_t)(0u - d4);                     /* 13B8C8 neg.w */
    }

    /* 0x13B8CA/0x13B8CE: per-sub-index offset pair from the word table
     * 0x13B8FC (brief extension word 0x6400/0x6402: scale 4) */
    d4 = (uint16_t)(d4 + rd16(m, 0x13B8FCu + (uint32_t)((int32_t)(int16_t)d6 * 4)));
    d5 = (uint16_t)(d5 + rd16(m, 0x13B8FCu + (uint32_t)((int32_t)(int16_t)d6 * 4) + 2u));
    d2 = (uint16_t)(d2 + d4);                         /* 13B8D2 */
    d3 = (uint16_t)(d3 + d5);                         /* 13B8D4 */

    /* 0x13B8D6 tst.w $1cfe(a5) ; beq.b $13b8fa */
    if (rd16(m, a5 + 0x1CFEu) != 0u) {
        /* 0x13B8DC..0x13B8F6: 18-byte record, pushed downwards */
        a0 = rd32(m, a5 + 0x1D1Cu);
        a0 -= 2u; wr16(m, a0, 0u);                    /* 13B8E0 */
        a0 -= 2u; wr16(m, a0, d6);                    /* 13B8E2 */
        a0 -= 2u; wr16(m, a0, 0x008Cu);               /* 13B8E4 */
        a0 -= 2u; wr16(m, a0, d3);                    /* 13B8E8 */
        a0 -= 2u; wr16(m, a0, d2);                    /* 13B8EA */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 13B8EC */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 13B8EE */
        a0 -= 4u; wr32(m, a0, a3);                    /* 13B8F0 */
        wr16(m, a5 + 0x1CFEu,
             (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 13B8F2 */
        wr32(m, a5 + 0x1D1Cu, a0);                    /* 13B8F6 */
    }
    r->a[7] += 4u;                                    /* 0x13B8FA rts */
}

int Ea_13B80E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a5 = r->a[5];
    uint32_t a4;
    uint16_t d0, d1;

    /* 0x13B80E tst.w $34fe(a5) ; 0x13B812 beq.w $13b818 ; 0x13B816 rts */
    if (rd16(m, a5 + 0x34FEu) != 0u) {
        r->a[7] = sp0 + 4u;
        return 0;
    }

    /* 0x13B818 movem.l d0-d7/a0-a4,-(a7) (13 longs, D0 lowest) */
    r->a[7] = sp0 - 52u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);
    wr32(m, r->a[7] + 48u, r->a[4]);

    /* 0x13B81C bsr $13b876: D0/D1 = origin - camera, A4 -> slot array */
    a4 = r->a[4];
    d0 = (uint16_t)(rd16(m, a4 + 0x1Eu) - rd16(m, a5 + 0x1BC4u));
    d1 = (uint16_t)(rd16(m, a4 + 0x22u) - rd16(m, a5 + 0x1BC6u));
    push_long(m, r, 0x0013B820u);                     /* the callee's return */
    a4 += 0x5Eu;                                      /* 0x13B88E lea */
    r->a[7] += 4u;                                    /* 0x13B892 rts */

    /* 0x13B820 move.w #$3,-(a7): the loop counter sits on the stack */
    push_word(m, r, 3u);
    for (;;) {
        /* 0x13B824 cmpi.w #$13,$4(a4) ; 0x13B82A bhi.w $13b832 */
        if ((uint16_t)rd16(m, a4 + 4u) <= 0x13u) {
            push_long(m, r, 0x0013B832u);             /* 0x13B82E bsr */
            r->a[4] = a4;
            s_13B894(m, r, d0, d1);
        }
        /* 0x13B832 lea.l $18(a4),a4 ; 0x13B836 subq.w #1,(a7) ;
         * 0x13B838 bpl.b $13b824 */
        a4 += 0x18u;
        wr16(m, r->a[7], (uint16_t)(rd16(m, r->a[7]) - 1u));
        if ((int16_t)rd16(m, r->a[7]) < 0) {
            break;
        }
    }
    r->a[7] += 2u;                                    /* 0x13B83A addq.w #2,a7 */

    /* 0x13B83C movem.l (a7)+,d0-d7/a0-a4 */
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
    r->a[7] = sp0 + 4u;                               /* 0x13B840 rts */
    return 0;
}
