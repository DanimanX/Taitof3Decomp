/* ROM 0x000D32: add 32-bit sleep arg (SP+4) low word to current task slot +0xA; if high word + carry is zero mark arg byte 0xFF and return, else yield via 0x000A90. */
#include "kk_auto.h"

int Kk_000D32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6, d0, sum;
    uint16_t hi;
    int i;

    r->a[7] = sp - 60u;                                            /* 0x000D32 movem.l d0-d7/a0-a6,-(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    }
    for (i = 0; i < 7; i++) {
        wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), r->a[i]);
    }

    a6 = rd32(m, 0x0040E162u);                                     /* 0x000D36 movea.l $40e162.l,a6 */
    d0 = rd32(m, sp + 4u);                                         /* 0x000D3C move.l $40(a7),d0 */
    sum = (uint32_t)rd16(m, a6 + 0x0Au) + (uint32_t)(uint16_t)d0;  /* 0x000D40 add.w d0,$a(a6) */
    wr16(m, a6 + 0x0Au, (uint16_t)sum);

    hi = (uint16_t)(d0 >> 16);                                     /* 0x000D44..0x000D4E bcc.b $d4c ; swap d0 ; addq.w #1,d0 */
    if (sum > 0xFFFFu) {
        hi = (uint16_t)(hi + 1u);
    }

    if (hi != 0u) {                                                /* 0x000D50 beq.b $d5a */
        wr16(m, sp + 4u, hi);                                      /* 0x000D52 move.w d0,$40(a7) */
        r->a[6] = a6;
        r->d[0] = (d0 << 16) | hi;                                 /* 0x000D46 / 0x000D4C swap d0 */
        r->pc = 0x000A90u;                                         /* 0x000D56 bra.w $a90 (scheduler, Kk_000A46) */
        return 0;
    }

    wr8(m, sp + 4u, 0xFFu);                                        /* 0x000D5A st.b $40(a7) */

    for (i = 0; i < 8; i++) {                                      /* 0x000D5E movem.l (a7)+,d0-d7/a0-a6 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    for (i = 0; i < 7; i++) {
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
    }
    r->a[7] = sp + 4u;                                             /* 0x000D62 rts */
    return 0;
}
