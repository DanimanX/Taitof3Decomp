/* ROM 0x017A66: initialize attack state 0x4B (D6=0), load animation (0x0066D0), play sounds 0x63 and 0xA7 (0x007C16), clear velocities/timers, face opponent (0x0076F0), set A3=0x017A58, and clear state/exit to 0x016B3E when A2+0x5E is non-zero. */
#include "kk_auto.h"

int Kk_017A66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[6] = 0u;                                                  /* 0x017A66 moveq #$0, d6 */
    wr16(m, a2 + 0x5Au, 0x004Bu);                                  /* 0x017A68 move.w #$4b, $5a(a2) */

    push_long(m, r, 0x00017A9Au);                                  /* 0x017A6E bra.b $17a96 ; 0x017A96 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x017A9A movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0063u);                          /* 0x017A9E move.w #$63, d0 */
    push_long(m, r, 0x00017AA8u);                                  /* 0x017AA2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017AA8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x017AAC movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00A7u);                          /* 0x017AB0 move.w #$a7, d0 */
    push_long(m, r, 0x00017ABAu);                                  /* 0x017AB4 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017ABA movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x017ABE clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x017AC2 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x017AC6 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x017ACA clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 1u);                                       /* 0x017ACE move.w #$1, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x017AD4 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x017AD8 clr.w $9a(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x017ADC move.w #$b, $10(a2) */

    push_long(m, r, 0x00017AE6u);                                  /* 0x017AE2 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    r->a[3] = 0x00017A58u;                                         /* 0x017AE6 lea.l $17a58(pc), a3 */

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x017AEA..0x017AEE tst.w $5e(a2) ; bne.w $17bb6 */
        wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) & ~0x08u));      /* 0x017BB6 bclr.b #$3, $2(a2) */
        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x017BBC clr.w $5c(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x017BC0 clr.w $5e(a2) */
        return 0;                                                  /* 0x017BC4 bra.w $16b3e (tail jump, stack untouched) */
    }

    /* 0x017AF2..0x017BB2 (no capture reaches it yet, not counted) -> projectile spawn + Kk_0066DE loop */
    return -1;
}
