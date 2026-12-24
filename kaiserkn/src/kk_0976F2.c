/* ROM 0x0976F2: dequeue one byte from A5+0x302E ring buffer (index A5+0x30B2..A5+0x30B0), clock 10-bit serial word out via 0x097418, and advance A5+0x30B2 mod 0x80. */
#include "kk_auto.h"

int Kk_0976F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx = rd16(m, a5 + 0x30B2u);                          /* 0x0976F2 move.w $30b2(a5),d0 */
    uint32_t a0;
    uint16_t d0w;

    if (idx == rd16(m, a5 + 0x30B0u)) {                            /* 0x0976F6..0x0976FA cmp.w $30b0(a5),d0 ; beq.b $97728 */
        /* 0x097728 */
        r->d[0] = 0u;                                              /* 0x097728 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x09772A rts */
        return 0;
    }

    push_word(m, r, idx);                                          /* 0x0976FC move.w d0,-(a7) */
    a0 = a5 + 0x302Eu;                                             /* 0x0976FE lea.l $302e(a5),a0 */
    d0w = (uint16_t)(((uint16_t)((idx & 0xFF00u) | rd8(m, a0 + (int16_t)idx)) << 1) | 0x0200u); /* 0x097702..0x097708 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                                          /* 0x09770C move.w d0,-(a7) */
    push_long(m, r, 0x00097712u);                                  /* 0x09770E bsr.w $97418 */
    Kk_097418(m, r);
    r->a[7] += 2u;                                                 /* 0x097712 addq.l #$2,a7 */

    idx = rd16(m, r->a[7]);                                        /* 0x097714 move.w (a7)+,d0 */
    r->a[7] += 2u;
    idx = (uint16_t)(idx + 1u);                                    /* 0x097716 addq.w #$1,d0 */
    if (idx == 0x0080u) {                                          /* 0x097718..0x09771C cmpi.w #$80,d0 ; bne.b $97720 */
        idx = 0u;                                                  /* 0x09771E moveq #$0,d0 */
    }
    wr16(m, a5 + 0x30B2u, idx);                                    /* 0x097720 move.w d0,$30b2(a5) */
    r->d[0] = 1u;                                                  /* 0x097724 moveq #$1,d0 ; 0x097726 bra.b $9772a */
    r->a[7] += 4u;                                                 /* 0x09772A rts */
    return 0;
}
