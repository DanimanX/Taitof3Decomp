/* ROM 0x0B0908: hit/edge probe for one actor slot: ask the map box probe how
 * wide the cell under the actor is (Ea_004512 or Ea_004540 depending on the
 * actor mode word A4+0xAC), run the box collision helper 0x004466 when the
 * answer is wide enough, then push the actor back out of the solid edge and
 * chain into the next state handler, i.e. `jmp $3fde.w`, which is
 *
 *   003FDE  jmp   ($14,A4)      ; slot A4+0x14 holds the stub 0x003FE4
 *   003FE4  jmp   ($18,A4)      ; slot A4+0x18 holds the live handler
 *
 * and that handler is 0x0B0BE0 (Ea_0B0BE0, already translated). A tail jump
 * keeps the caller's return address on the stack, so this is a plain call.
 *
 * The 0x0B0908 entry is one of four small entries (0x0B0908, 0x0B090E,
 * 0x0B0914, 0x0B091A); the first three only load D7.w = 0x18 and branch to
 * 0x0B0920, the fourth to the mirrored copy at 0x0B0976. */
#include "ea_auto.h"

/* ROM 0x004466: read the box at (A4+0x46, A4+0x4A-8) through Ea_0BD9F2, keep
 * the hit box words from A0 in A4+0xC0..0xC6, nudge A4+0x4A toward it, then
 * widen A4+0xC0 / shrink A4+0xC2 with Ea_00456E / Ea_004590. D0 is saved
 * across the two probes; every other register keeps whatever they leave. */
static int ea_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int16_t edge;

    d0 = set_word(d0, rd16(m, a4 + 0x0046u));      /* 0x004466 move.w $46(a4),d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));      /* 0x00446A move.w $4a(a4),d1 */
    /* 0x00446E addi.w #$0,d0  -- flags only */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 8u)); /* 0x004472 addi.w #$fff8,d1 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00447Cu);                    /* 0x004476 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    d0 = r->d[0];
    wr16(m, a4 + 0x00BEu, (uint16_t)d0);           /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0u));  /* 0x004480 move.w (a0),$c0(a4) */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 2u));  /* 0x004484 move.w $2(a0),$c2(a4) */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 4u));  /* 0x00448A move.w $4(a0),$c4(a4) */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 6u));  /* 0x004490 move.w $6(a0),$c6(a4) */

    edge = (int16_t)rd16(m, a4 + 0x004Au);
    if ((int16_t)d0 != edge) {                     /* 0x004496 cmp.w $4a(a4),d0 */
        if ((int16_t)d0 < edge)                    /* 0x00449C blt.b 0x0044A8 */
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0044A8 subi.l */
        else
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x00449E addi.l */
    }
    /* 0x0044A6 bra.b 0x0044B0 */

    push_long(m, r, d0);                           /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                    /* 0x0044B4 bsr.w $456e */
    (void)Ea_00456E(m, r);

    d0 = r->d[0];
    if ((int16_t)d0 > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 cmp.w $c0(a4),d0 ; ble */
        wr16(m, a4 + 0x00C0u, (uint16_t)d0);       /* 0x0044BE move.w d0,$c0(a4) */

    push_long(m, r, 0x0044C6u);                    /* 0x0044C2 bsr.w $4590 */
    (void)Ea_004590(m, r);

    d0 = r->d[0];
    if ((int16_t)d0 < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 cmp.w $c2(a4),d0 ; bge */
        wr16(m, a4 + 0x00C2u, (uint16_t)d0);       /* 0x0044CC move.w d0,$c2(a4) */

    d0 = rd32(m, r->a[7] + 0u);                    /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->d[0] = d0;
    /* 0x0044D4 rts -- the rts pops its return address */
    return 0;
}

int Ea_0B0908(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d7, d0 = 0u;
    int16_t w;

    d7 = set_word(r->d[7], 0x0018u);               /* 0x0B0908 move.w #$18,d7 */
    r->d[7] = d7;
    /* 0x0B090C bra.b 0x0B0920 */

    r->d[0] = 0u;                                  /* 0x0B0920 moveq #$0,d0 */
    r->d[1] = 0u;                                  /* 0x0B0922 moveq #$0,d1 */

    if (rd16(m, a4 + 0x00ACu) != 0) {              /* 0x0B0924 tst.w $ac(a4) ; beq 0x0B0930 */
        push_long(m, r, 0x0B092Eu);                /* 0x0B092A jsr $4512.w */
        (void)Ea_004512(m, r);
    } else {
        push_long(m, r, 0x0B0934u);                /* 0x0B0930 jsr $4540.w */
        (void)Ea_004540(m, r);
    }
    /* 0x0B092E/0x0B0932 bra.b 0x0B0934 */

    d0 = r->d[0];
    if ((int16_t)(uint16_t)d0 < 8)                 /* 0x0B0934 cmpi.w #$8,d0 ; blt 0x0B0972 */
        goto dispatch;

    (void)ea_4466(m, r);                           /* 0x0B093A jsr $4466.w */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x0B093E move.w $46(a4),d0 */

    if (rd16(m, a4 + 0x00ACu) == 0) {              /* 0x0B0942 tst.w $ac(a4) ; beq 0x0B0960 */
        /* 0x0B0960 tst.w $c6(a4) ; 0x0B0964 bge 0x0B0972 */
        w = (int16_t)rd16(m, a4 + 0x00C6u);
        if (w < 0) {
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d7)); /* 0x0B0966 add.w d7,d0 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C2u))); /* 0x0B0968 sub.w $c2(a4),d0 */
            if ((int16_t)(uint16_t)d0 > 0)         /* 0x0B096C ble 0x0B0972 */
                wr16(m, a4 + 0x0046u,             /* 0x0B096E sub.w d0,$46(a4) */
                     (uint16_t)(rd16(m, a4 + 0x0046u) - (uint16_t)d0));
        }
    } else {
        /* 0x0B0948 tst.w $c4(a4) ; 0x0B094C bge 0x0B0972 */
        w = (int16_t)rd16(m, a4 + 0x00C4u);
        if (w < 0) {
            d7 = set_word(d7, (uint16_t)(0u - (uint16_t)d7)); /* 0x0B094E neg.w d7 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d7)); /* 0x0B0950 add.w d7,d0 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C0u))); /* 0x0B0952 sub.w $c0(a4),d0 */
            if ((int16_t)(uint16_t)d0 < 0) {       /* 0x0B0956 bge 0x0B0972 */
                d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0B0958 neg.w d0 */
                wr16(m, a4 + 0x0046u,             /* 0x0B095A add.w d0,$46(a4) */
                     (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)d0));
            }
        }
    }
    /* 0x0B095E bra.b 0x0B0972 */

dispatch:
    /* 0x0B0972 jmp $3fde.w -> jmp ($14,A4) -> jmp ($18,A4) = 0x0B0BE0 */
    r->d[0] = d0;
    r->d[7] = d7;
    return Ea_0B0BE0(m, r);
}
