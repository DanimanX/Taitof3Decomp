/* ROM 0x0A3C22: rotate the 0x624000 playfield band block from the OLD row
 * word offset (A5-0x7EC0 = 0x400140) to the offset the CURRENT field-parity
 * word A5-0x7EC2 = 0x40013E selects (0x30 when it is zero, 0 otherwise), then
 * publish that offset to A5-0x7EC0, write the 0x0800 terminator / 0x0000 blank
 * word pair of the visible sprite page and call 0x004E38 (sprite list init)
 * and 0x0011D2 (0x4000D8 descriptor seed):
 *
 *   0A3C22  movem.l d0-d5/a0-a1,-(a7)
 *   0A3C26  D0.w = w[A5-0x7EC0]                     (previous row offset)
 *   0A3C2A  D1.w = (w[A5-0x7EC2] == 0) ? 0x30 : 0x00 ; w[A5-0x7EC0] = D1.w
 *   0A3C3A  A0 = 0x624000
 *   0A3C40  8 bands (D2 = 7), 0x800 added between bands:
 *   0A3C44    4 rows (D3 = 3, re-armed in every band), 0x200 per row:
 *   0A3C48      copy 0x100 words A0+D5.w -> 0x624000 (D5.w += 2, mod 0x200)
 *   0A3C62      copy 0x100 words 0x624000 -> A0+D5.w (D5.w += 2, mod 0x200)
 *   0A3C8C  if w[A5-0x7EC2] == 0: 0x800 @0x626000, 0x0000 @0x62602E
 *           else:                   0x800 @0x6261FE, 0x0000 @0x6261D0
 *   0A3CB8  jsr 0x004E38 ; 0A3CBE jsr 0x0011D2
 *   0A3CC4  movem.l (a7)+,d0-d5/a0-a1 ; 0A3CC8 rts
 *
 * Neither callee yields (0x004E38 -> 0x004F82/0x00508A and 0x0011D2 are plain
 * leaves), so the routine has a single segment running entry -> rts; its only
 * exit PC is the return address the final rts pops. Each copy is read-then-
 * write per word, exactly like the 68k, so the in-place overlap on the first
 * band (A0 == 0x624000, the staging row itself) resolves as in the ROM. The
 * .w ops only touch the low words of D0/D1/D2/D3/D4/D5, the dbcc loops leave
 * 0xFFFF in D2/D3/D4, and the 0..0x1FE index wrap brings D5 back to its start
 * value. Every register comes back from the movem block and A7 ends at entry
 * SP + 4 (the rts pops the return address, which goes to r->pc). */
#include "ea_auto.h"

int Ea_0A3C22(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];               /* entry A7: return address */
    const uint32_t a5 = r->a[5];               /* 0x408000 */
    const uint32_t ret_pc = rd32(m, sp);       /* 0x0A3CC8 rts pops this */
    uint32_t d0, d1, a0, a1;
    uint16_t d2, d3, d4, d5, w;

    /* 0x0A3C22 movem.l d0-d5/a0-a1,-(a7): 8 longs, D0..D5 then A0,A1 at
     * increasing addresses (mask 0xFCC0 is 0x033F bit-reversed). */
    r->a[7] = sp - 32u;
    wr32(m, sp - 32u, r->d[0]);
    wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]);
    wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]);
    wr32(m, sp - 12u, r->d[5]);
    wr32(m, sp - 8u, r->a[0]);
    wr32(m, sp - 4u, r->a[1]);

    /* 0x0A3C26 move.w -$7ec0(a5),d0 : previous row offset (0x400140), low
     * word only, high word of D0 kept. */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x7EC0u));
    r->d[0] = d0;

    /* 0x0A3C2A tst.w -$7ec2(a5) ; 0x0A3C2E seq.b d1 (low byte 0xFF when
     * zero) ; 0x0A3C30 ext.w d1 (sign-extend that byte) ; 0x0A3C32
     * andi.w #$30,d1 -> D1.w = 0x30 or 0x00, high word untouched. */
    d1 = set_word(r->d[1], (rd16(m, a5 - 0x7EC2u) == 0u) ? 0x0030u : 0x0000u);
    r->d[1] = d1;

    /* 0x0A3C36 move.w d1,-$7ec0(a5) : publish the new row offset. */
    wr16(m, a5 - 0x7EC0u, (uint16_t)d1);

    a0 = 0x624000u;                            /* 0x0A3C3A lea $624000.l,a0 */
    d2 = 7u;                                   /* 0x0A3C40 move.w #$7,d2 */

    for (;;) {                                 /* 0x0A3C44 move.w #$3,d3 (per band) */
        d3 = 3u;
        for (;;) {
            /* 0x0A3C48 lea $624000.l,a1 ; 0x0A3C4E move.w d0,d5 ;
             * 0x0A3C50 move.w #$ff,d4 (0x100 passes).
             * 0x0A3C54 move.w (a0,d5.w),(a1)+ : brief extension word 0x5000 =
             * D5.W, scale 1, disp 0 (index sign-extended; the addq/andi wrap
             * keeps it in 0..0x1FE). */
            a1 = 0x624000u;
            d5 = (uint16_t)d0;
            for (d4 = 0xFFu;;) {
                w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d5);
                wr16(m, a1, w);
                a1 += 2u;
                /* 0x0A3C58 addq.w #$2,d5 ; 0x0A3C5A andi.w #$1fe,d5 */
                d5 = (uint16_t)((uint16_t)(d5 + 2u) & 0x01FEu);
                d4 = (uint16_t)(d4 - 1u);              /* 0x0A3C5E dbra d4 */
                if (d4 == 0xFFFFu) break;
            }

            /* 0x0A3C62 lea $624000.l,a1 ; 0x0A3C68 move.w d1,d5 ;
             * 0x0A3C6A move.w #$ff,d4.
             * 0x0A3C6E move.w (a1)+,(a0,d5.w) : staging word out at the NEW
             * offset, again read-then-write per iteration. */
            a1 = 0x624000u;
            d5 = (uint16_t)d1;
            for (d4 = 0xFFu;;) {
                w = rd16(m, a1);
                a1 += 2u;
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d5, w);
                /* 0x0A3C72 addq.w #$2,d5 ; 0x0A3C74 andi.w #$1fe,d5 */
                d5 = (uint16_t)((uint16_t)(d5 + 2u) & 0x01FEu);
                d4 = (uint16_t)(d4 - 1u);              /* 0x0A3C78 dbra d4 */
                if (d4 == 0xFFFFu) break;
            }

            a0 += 0x200u;                              /* 0x0A3C7C lea $200(a0),a0 */
            d3 = (uint16_t)(d3 - 1u);                  /* 0x0A3C80 dbra d3 */
            if (d3 == 0xFFFFu) break;
        }
        a0 += 0x800u;                                  /* 0x0A3C84 lea $800(a0),a0 */
        d2 = (uint16_t)(d2 - 1u);                      /* 0x0A3C88 dbra d2 */
        if (d2 == 0xFFFFu) break;
    }

    /* 0x0A3C8C tst.w -$7ec2(a5) ; 0x0A3C90 bne.w 0x0A3CA8 */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        wr16(m, 0x626000u, 0x0800u);                   /* 0x0A3C94 */
        wr16(m, 0x62602Eu, 0x0000u);                   /* 0x0A3C9C */
    } else {
        wr16(m, 0x6261FEu, 0x0800u);                   /* 0x0A3CA8 */
        wr16(m, 0x6261D0u, 0x0000u);                   /* 0x0A3CB0 */
    }

    /* Registers as the ROM leaves them at the two jsr's: D2/D3/D4 end the dbcc
     * loops at 0xFFFF in their low word, D5 ends at its start value (0x100 *
     * 2 == 0x200 wraps), A0 is the 0x62C000 end of the band block and A1 the
     * 0x624200 end of the staging row. */
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], 0xFFFFu);
    r->d[5] = set_word(r->d[5], d5);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x0A3CBEu);                    /* 0x0A3CB8 jsr $4e38.l */
    Ea_004E38(m, r);
    push_long(m, r, 0x0A3CC4u);                    /* 0x0A3CBE jsr $11d2.l */
    Ea_0011D2(m, r);

    /* 0x0A3CC4 movem.l (a7)+,d0-d5/a0-a1 */
    r->d[0] = rd32(m, sp - 32u);
    r->d[1] = rd32(m, sp - 28u);
    r->d[2] = rd32(m, sp - 24u);
    r->d[3] = rd32(m, sp - 20u);
    r->d[4] = rd32(m, sp - 16u);
    r->d[5] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                             /* 0x0A3CC8 rts pops the return address */
    r->pc = ret_pc;                                /* segment exit PC: the return address */
    return 0;
}
