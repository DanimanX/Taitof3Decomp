/* ROM 0x010E92: run fighter state 0x22 (table 0x0103E2): handle grounded attack at 0x010BB8 or airborne special/attack via 0x0074EE, 0x007C16(0xB1), and 0x005CB4. */
#include "kk_auto.h"

int Kk_010E92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x010E92..0x010E94 tst.b (a2) ; bpl.w $10bb8 */
        return (r->pc = 0x010BB8u, Kk_010BB8(m, r));
    }

    push_long(m, r, 0x00010E9Cu);                                  /* 0x010E98 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x010E9C..0x010EA2 btst.b #$5,$1(a2) ; beq.b $10eae */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x010EA4 bclr.b #$5,$1(a2) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x010EAA bra.w $103d4 (dispatcher, stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x010EAE movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B1u);                          /* 0x010EB2 move.w #$b1,d0 */
    push_long(m, r, 0x00010EBCu);                                  /* 0x010EB6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010EBC movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x010EC0..0x010EC4 tst.l $34(a2) ; bne.b $10ed0 */
        wr16(m, a2 + 0x5Au, 0x003Au);                              /* 0x010EC6 move.w #$3a,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0044u);                              /* 0x010ED0 move.w #$44,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x010ECC / 0x010ED6 jmp $5cb4.w -> 0x005CB4 btst.b #$7,$0(a2) */
        /* 0x005CBA (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CBE bra.b $5cd6 */
}
