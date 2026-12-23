/* ROM 0x04EA4E: initialize walker object A2 from descriptor *(A2-8), pick initial X target via 0x04EC28, and tail-call Kk_04EAA2 or Kk_04EAE6. */
#include "kk_auto.h"

/* ROM 0x04EC28: advance walker X-target table pointer at A2+0x0C and compute A2+0x10. */
static void sKk_04EC28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = rd32(m, a2 + 0x0Cu);                              /* 0x04EC28 movea.l $c(a2),a0 */
    uint16_t d0w = rd16(m, a0);                                    /* 0x04EC2C move.w (a0)+,d0 */

    a0 += 2u;
    if (a0 >= 0x0004EA4Eu) {                                       /* 0x04EC2E..0x04EC34 cmpa.l #$4ea4e,a0 ; bcs.b $4ec3a */
        /* 0x04EC36 (not run in this copy, not counted here: validated in another file) */
        a0 = 0x0004EA3Eu;                                          /* 0x04EC36 lea.l $4ea3e(pc),a0 */
    }
    r->a[0] = a0;
    wr32(m, a2 + 0x0Cu, a0);                                       /* 0x04EC3A move.l a0,$c(a2) */
    if (rd16(m, rd32(m, a2 - 8u) + 4u) == 0x0DC4u) {               /* 0x04EC3E..0x04EC48 cmpi.w #$dc4,([$fff8,a2],$4) ; bne.b $4ec4c */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04EC4A neg.w d0 */
    }
    d0w = (uint16_t)(d0w + 0x0370u);                               /* 0x04EC4C addi.w #$370,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x10u, d0w);                                      /* 0x04EC50 move.w d0,$10(a2) */
    r->a[7] += 4u;                                                 /* 0x04EC54 rts */
}

int Kk_04EA4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3;

    wr16(m, a2 - 4u, 0x0012u);                                     /* 0x04EA4E move.w #$12,-$4(a2) */
    a3 = rd32(m, a2 - 8u);                                         /* 0x04EA54 movea.l -$8(a2),a3 */
    r->a[3] = a3;
    wr16(m, a2 + 4u, rd16(m, a3));                                 /* 0x04EA58 move.w (a3),$4(a2) */
    wr16(m, a2 + 6u, 0u);                                          /* 0x04EA5C clr.w $6(a2) */
    wr16(m, a2 + 8u, rd16(m, a3 + 2u));                            /* 0x04EA60 move.w $2(a3),$8(a2) */
    wr8(m, a2 + 0x0Au, rd8(m, a3 + 0x0Bu));                        /* 0x04EA66 move.b $b(a3),$a(a2) */
    wr16(m, a2, 0u);                                               /* 0x04EA6C clr.w (a2) */
    wr16(m, a2 + 2u, 0u);                                          /* 0x04EA6E clr.w $2(a2) */
    wr8(m, a2 + 0x0Bu, 0u);                                        /* 0x04EA72 sf.b $b(a2) */

    if (rd8(m, a2 + 0x0Au) != 0u) {                                /* 0x04EA76..0x04EA7A tst.b $a(a2) ; bne.w $4ea8a */
        wr32(m, a2 + 0x0Cu, 0x0004EA46u);                          /* 0x04EA8A move.l #$4ea46,$c(a2) */
        wr8(m, a2 + 0x0Au, 0xFFu);                                 /* 0x04EA92 st.b $a(a2) */
        push_long(m, r, 0x0004EA9Au);                              /* 0x04EA96 jsr $4ec28(pc) */
        sKk_04EC28(m, r);
        wr32(m, a2 - 0x0Cu, 0x0004EAA2u);                          /* 0x04EA9A move.l #$4eaa2,-$c(a2) */
        return Kk_04EAA2(m, r);
    }

    wr32(m, a2 + 0x0Cu, 0x0004EA3Eu);                              /* 0x04EA7E move.l #$4ea3e,$c(a2) ; 0x04EA86 bra.w $4ead6 */
    wr8(m, a2 + 0x0Au, 0u);                                        /* 0x04EAD6 sf.b $a(a2) */
    push_long(m, r, 0x0004EADEu);                                  /* 0x04EADA jsr $4ec28(pc) */
    sKk_04EC28(m, r);
    wr32(m, a2 - 0x0Cu, 0x0004EAE6u);                              /* 0x04EADE move.l #$4eae6,-$c(a2) */
    return Kk_04EAE6(m, r);
}
