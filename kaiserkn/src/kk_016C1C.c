/* ROM 0x016C1C: Ghidra's entry in the middle of the clr.w $a4(a2) at 0x016C1A of 0x016BEA. Entered here the CPU reads other
 * instructions up to 0x016C28 (and, through the bne.b, from 0x016BF8 to 0x016BFE); from there on it is the code of 0x016BEA. */
#include "kk_auto.h"

int Kk_016C1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a;
    uint32_t a2 = r->a[2];

    if (r->pc == 0x016C54u) goto L_016C54;                           /* back from the call, which yielded */
    r->a[4] -= 4u;                                                 /* 0x016C1C ori.l #$357c0047, -(a4) */
    wr32(m, r->a[4], rd32(m, r->a[4]) | 0x357C0047u);
    wr16(m, r->a[2], rd16(m, r->a[2]) | 0x4EB8u);                  /* 0x016C22 ori.w #$4eb8, (a2)+ */
    r->a[2] += 2u;
    /* 0x016C26 bne.b $16bf8: always taken, the ori result is never 0 */
    a = r->a[4] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] + 0x38u;
    wr8(m, a, rd8(m, a) | 0xAAu);                                  /* 0x016BF8 ori.b #$aa, $38(a4, d0.w) */
    a2 = r->a[2];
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
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x016C28 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x016C2C move.w #$a, $10(a2) */
    push_long(m, r, 0x00016C36u);                                  /* 0x016C32 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x016C36..0x016C3A tst.w $5e(a2) ; beq.b $16c4a */
        wr8(m, a2 + 0x67u, rd8(m, a2 + 0x67u) | 0x0Fu);            /* 0x016C4A ori.b #$f, $67(a2) */
        push_long(m, r, 0x00016C54u);                              /* 0x016C50 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;                        /* 0x016C54 bra.b $16c36 */
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x016C54 */
L_016C54: ;
    }
    wr8(m, a2, rd8(m, a2) & 0x7Fu);                                /* 0x016C3C bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x016C42 clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x016C46 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                      /* 0x016C48 rts */
    r->a[7] += 4u;
    return 0;
}
