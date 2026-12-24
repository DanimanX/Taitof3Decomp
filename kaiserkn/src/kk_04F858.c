/* ROM 0x04F858: map D0.w through 0x050B02 scale, (A5+0x5EA8) table and ROM table 0x04F842 into D0.w. */
#include "kk_auto.h"

int Kk_04F858(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t idx;
    uint16_t val;

    if (rd8(m, a5 + 0x5F08u) == 0u) {                              /* 0x04F858..0x04F85C tst.b $5f08(a5) ; beq.b $4f878 */
        /* 0x04F878 */
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x0004F862u);                                  /* 0x04F85E jsr $50b02(pc) */
    Kk_050B02(m, r);

    idx = (int16_t)(r->d[0] & 0xFFFFu) >> 5;                       /* 0x04F862 asr.w #$5,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)idx);
    if (idx < 0 || (uint16_t)idx >= rd16(m, a5 + 0x4644u)) {       /* 0x04F864..0x04F86A bmi/cmp.w $4644(a5),d0/bcc */
        /* 0x04F878 */
        r->d[0] = 0u;                                              /* 0x04F878 moveq #0,d0 */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
        r->a[7] += 4u;                                             /* 0x04F87A rts */
        return 0;
    }

    idx = (int16_t)rd16(m, a5 + 0x5EA8u + (int32_t)idx * 2);       /* 0x04F86C move.w $5ea8(a5,d0.w*2),d0 */
    val = rd16(m, 0x0004F842u + (int32_t)idx * 2);                 /* 0x04F872 move.w $4f842(pc,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], val);
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | ((r->d[0] & 0x8000u) != 0u ? 8u : (uint16_t)r->d[0] == 0u ? 4u : 0u)); /* its flags: a beq / bmi after the rts reads them */
    r->a[7] += 4u;                                                 /* 0x04F876 rts */
    return 0;
}
