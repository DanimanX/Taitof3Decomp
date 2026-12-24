/* ROM 0x015F72: branch to 0x015AAA if A2 bit 7 is clear (grounded), else play sound 0xAD via 0x007C16, set anim 0x3A or 0x44 from A2+0x34, and tail-jump to 0x005CB4. */
#include "kk_auto.h"

int Kk_015F72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x015F72..0x015F74 tst.b (a2) ; bpl.w $15aaa */
        { r->pc = 0x015AAAu; return 0; }                                                  /* 0x015F74 -> 0x015AAA (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x015F78 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x015F7C move.w #$ad,d0 */
    push_long(m, r, 0x00015F86u);                                  /* 0x015F80 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015F86 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x015F8A..0x015F8E tst.l $34(a2) ; bne.b $15f9a */
        wr16(m, a2 + 0x5Au, 0x003Au);                              /* 0x015F90 move.w #$3a,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0044u);                              /* 0x015F9A move.w #$44,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x015F96/0x015FA0 jmp $5cb4.w -> 0x005CB4 btst.b #$7,$0(a2) */
        /* 0x005CBA (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CBE bra.b $5cd6 */
}
