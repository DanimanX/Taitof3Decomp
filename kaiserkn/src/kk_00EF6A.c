/* ROM 0x00EF6A: if fighter A2 is grounded (bit 7 of A2+0 clear) run Kk_00EEF0, then jump to 0x0058B8 (forward jump state 6). */
#include "kk_auto.h"

int Kk_00EF6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;

    if (r->pc == 0x0058B8u) goto L_0058B8;
    if (r->pc == 0x00EF76u) goto L_00EF76;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x00EF6A..0x00EF70 btst.b #$7,$0(a2) ; bne.b $ef76 */
        push_long(m, r, 0x0000EF76u);                              /* 0x00EF72 jsr $eef0(pc) */
        if (Kk_00EEF0(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
    }

L_00EF76:
    /* 0x00EF76 jmp $58b8.w */
L_0058B8:
    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x0058B8..0x0058BE btst.b #$7,$0(a2) ; bne.w $5922 */
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x005922..0x005926 tst.l $8(a2) ; bgt.b $5930 */
            wr32(m, a2 + 8u, 0u);                                  /* 0x005928 clr.l $8(a2) */
            { r->pc = 0x005A70u; return 0; }                                              /* 0x00592C bra.w $5a70 */
        }
    } else {
        wr16(m, a2 + 0x5Au, 0x0006u);                              /* 0x0058C0 move.w #$6,$5a(a2) */
        d0 = rd32(m, a2 + 0x48u);                                  /* 0x0058C6 move.l $48(a2),d0 */
                                                                   /* 0x0058CA bra.b $58e0 */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x0058E0..0x0058E6 btst.b #$0,$c(a2) ; beq.b $58ea */
            d0 = (uint32_t)(-(int32_t)d0);                         /* 0x0058E8 neg.l d0 */
        }
        r->d[0] = d0;
        wr32(m, a2 + 0x34u, d0);                                   /* 0x0058EA move.l d0,$34(a2) */

        push_long(m, r, 0x000058F2u);                              /* 0x0058EE jsr $66d0(pc) */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));      /* 0x0058F2 bclr.b #$1,$3(a2) */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x04u));       /* 0x0058F8 bset.b #$2,$3(a2) */
        wr32(m, a2 + 0x38u, 0u);                                   /* 0x0058FE clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                  /* 0x005902 move.l $4c(a2),$3c(a2) */
        wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                  /* 0x005908 move.l $50(a2),$40(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x00590E move.w #$a,$10(a2) */
        wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                  /* 0x005914 move.w $20(a2),$1e(a2) */
        wr16(m, a2 + 0xA8u, 0x0030u);                              /* 0x00591A move.w #$30,$a8(a2) */
                                                                   /* 0x005920 bra.b $5930 */
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x005930 move.w $a2(a2),$62(a2) */
    push_long(m, r, 0x0000593Au);                                  /* 0x005936 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x00593A */
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x00593A move.w $62(a2),$a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005940 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x005944 jmp (a0) */
}
