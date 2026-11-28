/* ROM 0x0A7F5A: reset the "shot fired" flags of the object (+0x5E bits 0/1/2/
 * 12 cleared, +0x8C/+0x90/+0x94 zeroed), then, unless the object is still in
 * its frozen state (bit 11 of +0x5E), roll the A5-0xAD2 counter and set the
 * +0x5E bit 14 marker. It re-arms the object on the constant timer +0x56 = -1,
 * applies the vertical offset -0x10 when not flipped and picks the follow-up
 * script (+0x1C) from the flags, then enters the common object tail 0x003F92
 * (slide the A5-0x60D6/A5-0x60D4 counters, install the 0x3FD8..0x3FEA slots,
 * arm +0x20 at +0x34 and the 0x3FBE script loop). */
#include "ea_auto.h"

/* 0x004D70: install the four handler slots 0x3FD8/0x3FDE/0x3FE4/0x3FEA and
 * clear the +0x70..+0x78 box. Called by jsr, pops its own return address. */
static void s_004d70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003FD8u);            /* 0x004D70 move.l #$3fd8,$c(a4) */
    wr32(m, a4 + 0x0010u, 0x00003FDEu);            /* 0x004D78 move.l #$3fde,$10(a4) */
    wr32(m, a4 + 0x0014u, 0x00003FE4u);            /* 0x004D80 move.l #$3fe4,$14(a4) */
    wr32(m, a4 + 0x0018u, 0x00003FEAu);            /* 0x004D88 move.l #$3fea,$18(a4) */
    wr16(m, a4 + 0x0070u, 0u);                     /* 0x004D90 clr.w $70(a4) */
    wr16(m, a4 + 0x0072u, 0u);                     /* 0x004D94 clr.w $72(a4) */
    wr16(m, a4 + 0x0074u, 0u);                     /* 0x004D98 clr.w $74(a4) */
    wr16(m, a4 + 0x0076u, 0u);                     /* 0x004D9C clr.w $76(a4) */
    wr16(m, a4 + 0x0078u, 0u);                     /* 0x004DA0 clr.w $78(a4) */
    r->a[7] += 4u;                                 /* 0x004DA4 rts */
}

int Ea_0A7F5A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t flags;
    uint32_t d0;

    /* 0x0A7F5A..0x0A7F6C bfclr $5e(a4){1:1}/{0:1}/{2:1}/{12:1} */
    flags = (uint16_t)(rd16(m, a4 + 0x005Eu) & ~(0x4000u | 0x8000u | 0x2000u | 0x0008u));
    wr16(m, a4 + 0x005Eu, flags);
    wr16(m, a4 + 0x008Cu, 0u);                     /* 0x0A7F72 clr.w $8c(a4) */
    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0A7F76 clr.w $90(a4) */
    wr16(m, a4 + 0x0094u, 0u);                     /* 0x0A7F7A clr.w $94(a4) */

    /* 0x0A7F7E bftst $5e(a4){11:1} ; 0x0A7F84 bne.b $a7fa4 */
    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) == 0u) {
        /* 0x0A7F86 jsr $1338.l */
        push_long(m, r, 0x0A7F8Cu);
        Ea_001338(m, r);
        d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 0x000Fu)); /* 0x0A7F8C andi.w #$f,d0 */
        r->d[0] = d0;
        /* 0x0A7F90 beq.b $a7f9e */
        if ((uint16_t)d0 != 0u) {
            uint16_t c = (uint16_t)(rd16(m, a5 - 0x0AD2u) + 1u); /* 0x0A7F92 */
            c = (uint16_t)(c & 0x000Fu);                          /* 0x0A7F96 andi.w #$f */
            wr16(m, a5 - 0x0AD2u, c);
            if (c == 0u) {                                        /* 0x0A7F9C bne.b $a7fa4 */
                wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x0002u)); /* 0x0A7F9E bfset{14:1} */
            }
        } else {
            wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x0002u));
        }
    }

    wr16(m, a4 + 0x0056u, 0xFFFFu);                /* 0x0A7FA4 move.w #$ffff,$56(a4) */

    /* 0x0A7FAA bftst $5e(a4){11:1} ; 0x0A7FB0 beq.b $a7fba */
    if ((rd16(m, a4 + 0x005Eu) & 0x0010u) != 0u) {
        d0 = 0x000A8D8Au;                          /* 0x0A7FB2 move.l #$a8d8a,d0 */
    } else {
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) - 0x10u)); /* 0x0A7FBA */
        d0 = 0x000A8D66u;                          /* 0x0A7FC0 move.l #$a8d66,d0 */
        /* 0x0A7FC6 bftst $5e(a4){14:1} ; 0x0A7FCC beq.b $a7fd4 */
        if ((rd16(m, a4 + 0x005Eu) & 0x0002u) != 0u)
            d0 = 0x000A8D78u;                      /* 0x0A7FCE move.l #$a8d78,d0 */
    }
    r->d[0] = d0;
    wr32(m, a4 + 0x001Cu, d0);                     /* 0x0A7FD4 move.l d0,$1c(a4) */

    /* 0x0A7FD8 jmp $3f92.l -- the object tail, which rts's to our caller:
     *   0x3F92 tst.w $5c(a4) ; 0x3F96 blt.b $3fa2 */
    if ((int16_t)rd16(m, a4 + 0x005Cu) < 0) {
        /* 0x3FA2 addq.w #$1,-$60d4(a5) */
        wr16(m, a5 - 0x60D4u, (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u));
    } else {
        /* 0x3F98 move.w -$60d6(a5),d2 ; 0x3F9C sub.w -$60d4(a5),d2 */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a5 - 0x60D6u) - rd16(m, a5 - 0x60D4u)));
    }
    wr16(m, a5 - 0x60D6u, (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u)); /* 0x3FA6 */
    push_long(m, r, 0x3FAEu);                      /* 0x3FAA jsr $4d70.w */
    s_004d70(m, r);
    r->a[0] = a4 + 0x0034u;                        /* 0x3FAE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x3FB2 move.l a0,$20(a4) */
    r->a[6] = 0x00003FBEu;                         /* 0x3FB6 lea.l $3fbe(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x3FBA move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x3FBC rts */
    return 0;
}
