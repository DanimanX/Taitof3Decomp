/* ROM 0x005D4A: run fighter state 7 (jump-forward) via Kk_0066D0 and Kk_0066DE, exiting via jmp ($78(A2)) or landing 0x005A70. */
#include "kk_auto.h"

int Kk_005D4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;

    wr16(m, a2 + 0x5Au, 0x0007u);                                   /* 0x005D4A move.w #$7,$5a(a2) */
    wr16(m, a2 + 8u, (uint16_t)(rd16(m, a2 + 8u) + 1u));            /* 0x005D50 addq.w #$1,$8(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                       /* 0x005D54 move.l $4c(a2),$3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                       /* 0x005D5A move.l $50(a2),$40(a2) */
    d0 = rd32(m, a2 + 0x48u);                                       /* 0x005D60 move.l $48(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                          /* 0x005D64..0x005D6A btst.b #$0,$c(a2) ; bne.b $5d6e */
        d0 = (uint32_t)(-(int32_t)d0);                              /* 0x005D6C neg.l d0 */
    }
    r->d[0] = d0;
    wr32(m, a2 + 0x34u, d0);                                        /* 0x005D6E move.l d0,$34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                        /* 0x005D72 clr.l $38(a2) */

    push_long(m, r, 0x00005CDAu);                                   /* 0x005D76 bra.w $5cd6 ; 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));           /* 0x005CDA bclr.b #$2,$3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                        /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                   /* 0x005CE4 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                        /* 0x005CEA clr.w $54(a2) */

    for (;;) {
        push_long(m, r, 0x00005D0Au);                               /* 0x005CEE..0x005D06 bra.b $5d06 ; jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005D0A */
        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                      /* 0x005CF0..0x005CF6 btst.b #$5,$1(a2) ; bne.b $5d0c */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));   /* 0x005D0C bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                                /* 0x005D12 clr.w $5e(a2) */
            r->a[0] = rd32(m, a2 + 0x78u);                          /* 0x005D16 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                       /* 0x005D1A jmp (a0) (stack untouched) */
        }
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                       /* 0x005CF8..0x005CFC tst.l $8(a2) ; bgt.b $5d06 */
            wr16(m, a2 + 0x5Cu, 0u);                                /* 0x005CFE clr.w $5c(a2) */
            return (r->pc = 0x005A70u, Kk_005A74(m, r));                                /* 0x005D02 bra.w $5a70 */
        }
    }
}
