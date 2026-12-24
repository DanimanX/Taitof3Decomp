/* ROM 0x0144F8: branch to 0x0141EA if A2 bit 7 is clear (grounded), else play sounds 0xAE and 0x18 via 0x007C16, set anim 0x3B or 0x45 from A2+0x34, and tail-jump to 0x005CC0. */
#include "kk_auto.h"

int Kk_0144F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x0144F8..0x0144FA tst.b (a2) ; bpl.w $141ea */
        r->pc = 0x000141EAu;
        return 0;                                                  /* 0x0144FA -> 0x0141EA (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x0144FE movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x014502 move.w #$ae,d0 */
    push_long(m, r, 0x0001450Cu);                                  /* 0x014506 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01450C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x014510 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0018u);                          /* 0x014514 move.w #$18,d0 */
    push_long(m, r, 0x0001451Eu);                                  /* 0x014518 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01451E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x014522..0x014526 tst.l $34(a2) ; bne.b $14532 */
        wr16(m, a2 + 0x5Au, 0x003Bu);                              /* 0x014528 move.w #$3b,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0045u);                              /* 0x014532 move.w #$45,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01452E/0x014538 jmp $5cc0.w -> 0x005CC0 btst.b #$7,$0(a2) */
        /* 0x005CC6 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CCA bra.b $5cd6 */
}
