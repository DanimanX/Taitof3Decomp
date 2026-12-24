/* ROM 0x016052: set bits 0x005A in D6.w and jump to fighter action handler 0x005CCC. */
#include "kk_auto.h"

int Kk_016052(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    if (r->pc == 0x005CCCu || r->pc == 0x016056u) goto L_005CCC;   /* 0x016056 jmp $5ccc.w */
    uint16_t d6w = (uint16_t)(r->d[6] | 0x005Au);                /* 0x016052 ori.w #$5a, d6 */
    r->d[6] = set_word(r->d[6], d6w);

L_005CCC:
    if ((rd8(m, a2) & 0x80u) == 0u) {                          /* 0x005CCC..0x005CD2 btst.b #$7, $0(a2) ; beq.w $5b7a */
        return Kk_005B7A(m, r);
    }

    push_long(m, r, 0x00005CDAu);                              /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));      /* 0x005CDA bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                   /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                              /* 0x005CE4 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                   /* 0x005CEA clr.w $54(a2) */

    for (;;) {                                                 /* 0x005CEE bra.b $5d06 */
        push_long(m, r, 0x00005D0Au);                          /* 0x005D06 jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0)
            return -1;
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005D0A */
        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                 /* 0x005CF0..0x005CF6 btst.b #$5, $1(a2) ; bne.b $5d0c */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u)); /* 0x005D0C bclr.b #$5, $1(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                           /* 0x005D12 clr.w $5e(a2) */
            r->a[0] = rd32(m, a2 + 0x78u);                     /* 0x005D16 movea.l $78(a2), a0 */
            r->pc = r->a[0];                                   /* 0x005D1A jmp (a0) */
            return 0;
        }
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                  /* 0x005CF8..0x005CFC tst.l $8(a2) ; bgt.b $5d06 */
            wr16(m, a2 + 0x5Cu, 0u);                           /* 0x005CFE clr.w $5c(a2) */
            r->pc = 0x00005A70u;                               /* 0x005D02 bra.w $5a70 */
            return 0;
        }
    }
}
