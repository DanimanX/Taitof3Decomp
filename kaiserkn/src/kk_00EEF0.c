/* ROM 0x00EEF0: initialize victory/pose state 0x47 on fighter A2 and run animation loop via Kk_0066DE until A2+0x5E != 0. */
#include "kk_auto.h"

/* jsr $66de.w: 0 = the step is done, 1 = the task waits for the next frame inside it, -1 = failure below it */
static int step_0066DE(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t sp = r->a[7];

    push_long(m, r, ret);
    if (Kk_0066DE(m, r) >= 0) return 0;
    if (r->a[7] != sp - 4u) return -1;
    push_word(m, r, 1u);                                           /* 0x006902 move.w #$1, -(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 1;
}

int Kk_00EEF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));            /* 0x00EEF0 bset.b #$2, $3(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));          /* 0x00EEF6 bclr.b #$1, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00EEFC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00EF00 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00EF04 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00EF08 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x00EF0C clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x00EF10 clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x00EF14 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x00EF18 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x00EF1C clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x00EF20 clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                  /* 0x00EF24 move.w #$47, $5a(a2) */

    push_long(m, r, 0x0000EF2Eu);                                  /* 0x00EF2A jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00EF2E clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x00EF32 move.w #$a, $10(a2) */

    push_long(m, r, 0x0000EF3Cu);                                  /* 0x00EF38 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x00EF3C..0x00EF40 tst.w $5e(a2) ; beq.b $ef4e */
        wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu)); /* 0x00EF4E ori.b #$f, $67(a2) */
        { /* 0x00EF54 jsr $66de.w */
            int st = step_0066DE(m, r, 0x0000EF58u);
            if (st != 0) return st < 0 ? -1 : 0;
        }
    }

    wr8(m, a2 + 0u, (uint8_t)(rd8(m, a2 + 0u) & ~0x80u));          /* 0x00EF42 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x00EF48 clr.w $5e(a2) */
    r->a[7] += 4u;                                                 /* 0x00EF4C rts */
    return 0;
}
