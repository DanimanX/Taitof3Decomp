/* ROM 0x015F40: branch to 0x015A42 if A2 bit 7 is clear (grounded), else play sound 0xAC via 0x007C16, set anim 0x39 or 0x43 from A2+0x34, and tail-jump to 0x005CA8. */
#include "kk_auto.h"

int Kk_015F40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x015F40..0x015F42 tst.b (a2) ; bpl.w $15a42 */
        { r->pc = 0x015A42u; return 0; }                           /* 0x015F42 -> 0x015A42 (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x015F46 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ACu);                          /* 0x015F4A move.w #$ac,d0 */
    push_long(m, r, 0x00015F54u);                                  /* 0x015F4E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015F54 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x015F58..0x015F5C tst.l $34(a2) ; bne.b $15f68 */
        wr16(m, a2 + 0x5Au, 0x0039u);                              /* 0x015F5E move.w #$39,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0043u);                              /* 0x015F68 move.w #$43,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x015F64/0x015F6E jmp $5ca8.w -> 0x005CA8 btst.b #$7,$0(a2) */
        /* 0x005CAE (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CB2 bra.b $5cd6 */
}
