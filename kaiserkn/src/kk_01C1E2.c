/* ROM 0x01C1E2: branch to 0x01BF3A if A2 bit 7 is clear (grounded), else play sounds 0x6A and 0xAD via 0x007C16, set anim 0x3A or 0x44 from A2+0x34, and tail-jump to 0x005CB4. */
#include "kk_auto.h"

int Kk_01C1E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x01C1E2..0x01C1E4 tst.b (a2) ; bpl.w $1bf3a */
        { r->pc = 0x01BF3Au; return 0; }                                                  /* 0x01C1E4 -> 0x01BF3A (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x01C1E8 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x006Au);                          /* 0x01C1EC move.w #$6a,d0 */
    push_long(m, r, 0x0001C1F6u);                                  /* 0x01C1F0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C1F6 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01C1FA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x01C1FE move.w #$ad,d0 */
    push_long(m, r, 0x0001C208u);                                  /* 0x01C202 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C208 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x01C20C..0x01C210 tst.l $34(a2) ; bne.b $1c21c */
        wr16(m, a2 + 0x5Au, 0x003Au);                              /* 0x01C212 move.w #$3a,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0044u);                              /* 0x01C21C move.w #$44,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01C218/0x01C222 jmp $5cb4.w -> 0x005CB4 btst.b #$7,$0(a2) */
        /* 0x005CBA (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CBE bra.b $5cd6 */
}
