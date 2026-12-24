/* ROM 0x00F656: play sound 0xAB via Kk_007C16; if grounded (A2[0]>=0) select anim 0x1A and tail-jump to 0x005BF0, else select anim 0x38 (A2+0x34==0) or 0x42 and tail-jump to 0x005CD6. */
#include "kk_auto.h"

int Kk_00F656(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x00F656..0x00F658 tst.b (a2) ; bpl.w $f45a */
        push_long(m, r, r->d[0]);                                  /* 0x00F45A movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x00ABu);                      /* 0x00F45E move.w #$ab,d0 */
        push_long(m, r, 0x0000F468u);                              /* 0x00F462 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x00F468 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        wr16(m, a2 + 0x5Au, 0x001Au);                              /* 0x00F46C move.w #$1a,$5a(a2) */
        return (r->pc = 0x005BF0u, Kk_005BF0(m, r));                                   /* 0x00F472 jmp $5bf0.w */
    }

    push_long(m, r, r->d[0]);                                      /* 0x00F65C movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ABu);                          /* 0x00F660 move.w #$ab,d0 */
    push_long(m, r, 0x0000F66Au);                                  /* 0x00F664 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F66A movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x00F66E..0x00F672 tst.l $34(a2) ; bne.b $f67e */
        wr16(m, a2 + 0x5Au, 0x0038u);                              /* 0x00F674 move.w #$38,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0042u);                              /* 0x00F67E move.w #$42,$5a(a2) */
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x00F67A/0x00F684 jmp $5c9a.w -> 0x005CD6 */
}
