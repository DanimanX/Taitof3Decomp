/* ROM 0x016BF8: OR 0xAA into byte (a4 + d0.w + 0x38), then continue into Kk_016BEA body (reset motion fields, start anim 0x47, wait for finish). Note: 0x016BF8 is mid-instruction of 0x016BF6 (clr.l $34(a2)) with no real ROM callers. */
#include "kk_auto.h"

int Kk_016BF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t ea = (uint32_t)((int32_t)r->a[4] + (int32_t)(int16_t)r->d[0] + 0x38);

    wr8(m, ea, (uint8_t)(rd8(m, ea) | 0xAAu));                     /* 0x016BF8 ori.b #$aa, $38(a4, d0.w) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x016BFE clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x016C02 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                       /* 0x016C06 clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x016C0A clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x016C0E clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x016C12 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x016C16 clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                       /* 0x016C1A clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                  /* 0x016C1E move.w #$47, $5a(a2) */

    push_long(m, r, 0x00016C28u);                                  /* 0x016C24 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016C28 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x016C2C move.w #$a, $10(a2) */

    push_long(m, r, 0x00016C36u);                                  /* 0x016C32 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x016C36..0x016C3A tst.w $5e(a2) ; beq.b $16c4a */
            wr8(m, a2 + 0x00u, (uint8_t)(rd8(m, a2 + 0x00u) & ~0x80u)); /* 0x016C3C bclr.b #$7, $0(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x016C42 clr.w $5e(a2) */
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x016C46 moveq #$ff, d0 */
            r->a[7] += 4u;                                         /* 0x016C48 rts */
            return 0;
        }
        /* 0x016C4A (no capture reaches it yet, not counted) */
        wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));
        push_long(m, r, 0x00016C54u);
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x016C54 */
    }
}
