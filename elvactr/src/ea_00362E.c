/* ROM 0x00362E: append the 6-byte display record 0x068C for object index
 * (SP+4).w to the A5-0x7E2C staging block and emit it through 0x002E8C to the
 * 0xC00000 ring, but only when the block's frame byte (block+1, & 0x7F) is
 * enabled in the A5-0x7EAC table.  Record bytes:
 *   068C | block[1] | (SP+7).b | 04 | angle (A5-0x7E18, set by 0x003706)
 * 0x003706 is called with A5-0x7E1C = -1 and A5-0x7E1A = 0 just before, so the
 * angle byte is folded from A5-0x7F2A.  Every register it uses is saved by
 * the entry movem and restored before the rts. */
#include "ea_auto.h"

int Ea_00362E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t e_d0 = r->d[0], e_d1 = r->d[1];      /* 0x00362E movem.l */
    uint32_t e_a0 = r->a[0], e_a1 = r->a[1], e_a2 = r->a[2];
    uint32_t a0, a2;
    uint8_t frame, idx, b1b;

    /* 0x003632 move.w $18(a7),d0 ; 0x003636 movea.l -$7eb4(a5),a0
     * 0x00363A movea.l (a0,d0.w*4),a0 ; 0x00363E adda.w #$1,a0 */
    a0 = rd32(m, a5 - 0x7EB4u);
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)rd16(m, sp + 4u) * 4u);
    a0 += 1u;

    /* 0x003642 moveq #$0,d0 ; 0x003644 move.b (a0),d0 ; 0x003646 andi.w #$7f,d0 */
    frame = rd8(m, a0);
    idx = (uint8_t)(frame & 0x7Fu);
    r->d[0] = set_word(0u, idx);

    /* 0x00364A lea.l -$7eac(a5),a1 ; 0x00364E tst.b (a1,d0.w) ; beq.b $3694 */
    r->a[1] = a5 - 0x7EACu;
    if (rd8(m, r->a[1] + idx) != 0u) {
        /* 0x003654 lea.l $c00000.l,a1 ; 0x00365A move.w $480(a1),d1 ; lsr.w #1 */
        r->a[1] = 0x00C00000u;
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, 0x00C00480u) >> 1));

        /* 0x003660 move.w #$ffff,-$7e1c(a5) ; 0x003666 clr.w -$7e1a(a5)
         * 0x00366A move.b $1d(a7),-$7e19(a5) */
        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);
        wr16(m, a5 - 0x7E1Au, 0u);
        wr8(m, a5 - 0x7E19u, rd8(m, sp + 9u));

        /* 0x003670 bsr.w $3706 */
        push_long(m, r, 0x003674u);
        (void)Ea_003706(m, r);

        /* 0x003674 lea.l -$7e2c(a5),a2
         * 0x003678 move.w #$68c,(a2)+ ; 0x00367C move.b (a0),(a2)+
         * 0x00367E move.b $1b(a7),(a2)+ ; 0x003682 move.b #$4,(a2)+
         * 0x003686 move.b -$7e18(a5),(a2)+ */
        a2 = a5 - 0x7E2Cu;
        b1b = rd8(m, sp + 7u);
        wr16(m, a2, 0x068Cu);
        wr8(m, a2 + 2u, frame);
        wr8(m, a2 + 3u, b1b);
        wr8(m, a2 + 4u, 0x04u);
        wr8(m, a2 + 5u, rd8(m, a5 - 0x7E18u));
        r->a[2] = a2 + 6u;

        /* 0x00368A bsr.w $2e8c */
        push_long(m, r, 0x00368Au);
        (void)Ea_002E8C(m, r);

        /* 0x00368E add.w d1,d1 ; 0x003690 move.w d1,$480(a1) */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] * 2u));
        wr16(m, 0x00C00480u, (uint16_t)r->d[1]);
    }

    /* 0x003694 movem.l (a7)+,d0-d1/a0-a2 ; 0x003698 rts */
    r->d[0] = e_d0; r->d[1] = e_d1;
    r->a[0] = e_a0; r->a[1] = e_a1; r->a[2] = e_a2;
    r->a[7] = sp + 4u;
    return 0;
}
