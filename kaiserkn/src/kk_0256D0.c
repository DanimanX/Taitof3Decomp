/* ROM 0x0256D0: draw the names of both fighters (A3, A4) and, in versus mode, their win counts through 0x02573A. */
#include "kk_auto.h"

int Kk_0256D0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                                      /* 0x0256D0 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0xE8u);       /* 0x0256D2 move.b $e8(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0256D6 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0256D8 add.w d0, d0 */
    r->a[1] = rd32(m, 0x000255AEu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0256DA movea.l $fed2(a16, d0.w), a1 */
    r->a[0] = 0x0061CCBEu;                                             /* 0x0256E0 lea.l $61ccbe.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8500u);                              /* 0x0256E6 move.w #$8500, d6 */
    push_long(m, r, 0x000256EEu);                                      /* 0x0256EA jsr $22ca.w */
    if (Kk_0022CA(m, r) < 0) return -1;
    r->d[0] = 0u;                                                      /* 0x0256EE moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0xE8u);       /* 0x0256F0 move.b $e8(a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0256F4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0256F6 add.w d0, d0 */
    r->a[1] = rd32(m, 0x000255DEu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0256F8 movea.l $fee4(a16, d0.w), a1 */
    r->a[0] = 0x0061CCA2u;                                             /* 0x0256FE lea.l $61cca2.l, a0 */
    r->d[6] = set_word(r->d[6], 0x8500u);                              /* 0x025704 move.w #$8500, d6 */
    push_long(m, r, 0x0002570Cu);                                      /* 0x025708 jsr $22ca.w */
    if (Kk_0022CA(m, r) < 0) return -1;
    if (rd8(m, a5 + 0x139Bu) == 0u) goto early_return; /* 0x02570C..0x025710 tst.b $139b(a5) ; beq.b $256ce */
    if (rd8(m, a5 + 0x139Cu) == 0u) goto early_return; /* 0x025712..0x025716 tst.b $139c(a5) ; beq.b $256ce */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0xE6u));             /* 0x025718 move.w $e6(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[4] + 0xE6u))); /* 0x02571C..0x025720 add.w $e6(a4), d0 ; beq.b $256ce */
    if ((uint16_t)r->d[0] == 0u) goto early_return;
    r->a[0] = 0x0061CC3Eu;                                             /* 0x025722 lea.l $61cc3e.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0xE6u));             /* 0x025728 move.w $e6(a3), d0 */
    r->sr = (uint16_t)((uint16_t)r->d[0] == 0u ? r->sr | 0x04u : r->sr & ~0x04u); /* Z of that move, tested at 0x02573A */
    push_long(m, r, 0x00025730u);                                      /* 0x02572C jsr $2573a(pc) */
    if (Kk_02573A(m, r) < 0) return -1;
    r->a[0] = 0x0061CC20u;                                             /* 0x025730 lea.l $61cc20.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xE6u));             /* 0x025736 move.w $e6(a4), d0 */
    r->sr = (uint16_t)((uint16_t)r->d[0] == 0u ? r->sr | 0x04u : r->sr & ~0x04u); /* Z of that move, tested at 0x02573A */
    return Kk_02573A(m, r);                                            /* falls into 0x02573A */
early_return:
    r->a[7] += 4u;  /* 0x0256CE rts */
    return 0;
}
