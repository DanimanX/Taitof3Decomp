/* ROM 0x015FA4: branch to 0x015B12 if A2 bit 7 is clear (grounded), else play sounds 0xAE and 0x29 via 0x007C16, set anim 0x3B or 0x45 from A2+0x34, and tail-jump to 0x005CC0. */
#include "kk_auto.h"

int Kk_015FA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x015FA4..0x015FA6 tst.b (a2) ; bpl.w $15b12 */
        { r->pc = 0x015B12u; return 0; }                                                  /* 0x015FA6 -> 0x015B12 (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x015FAA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x015FAE move.w #$ae,d0 */
    push_long(m, r, 0x00015FB8u);                                  /* 0x015FB2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015FB8 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x015FBC movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0029u);                          /* 0x015FC0 move.w #$29,d0 */
    push_long(m, r, 0x00015FCAu);                                  /* 0x015FC4 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015FCA movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x015FCE..0x015FD2 tst.l $34(a2) ; bne.b $15fde */
        wr16(m, a2 + 0x5Au, 0x003Bu);                              /* 0x015FD4 move.w #$3b,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0045u);                              /* 0x015FDE move.w #$45,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x015FDA/0x015FE4 jmp $5cc0.w -> 0x005CC0 btst.b #$7,$0(a2) */
        /* 0x005CC6 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CCA bra.b $5cd6 */
}
