/* ROM 0x005CB4: dispatch fighter A2 attack state: ground path (0x005B72 -> Kk_005B7A) if bit 7 of A2+0 is clear, else airborne loop (0x005CD6). */
#include "kk_auto.h"

int Kk_005CB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x005B72u) goto L_005B72;
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x005CB4..0x005CBA btst.b #$7,$0(a2) ; beq.w $5b72 */
L_005B72:
        return Kk_005B7A(m, r);                                    /* 0x005B72 moveq #$4,d7 ; bra.b $5b7c */
    }

    /* 0x005CBE bra.b $5cd6 */
    push_long(m, r, 0x00005CDAu);                                  /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005CDA bclr.b #$2,$3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005CE4 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005CEA clr.w $54(a2) */

    for (;;) {
        push_long(m, r, 0x00005D0Au);                              /* 0x005CEE bra.b $5d06 ; 0x005D06 jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005D0A */
        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                     /* 0x005CF0..0x005CF6 btst.b #$5,$1(a2) ; bne.b $5d0c */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x005D0C bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x005D12 clr.w $5e(a2) */
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x005D16 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                      /* 0x005D1A jmp (a0) */
        }
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x005CF8..0x005CFC tst.l $8(a2) ; bgt.b $5d06 */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005CFE clr.w $5c(a2) */
            { r->pc = 0x005A70u; return 0; }                                              /* 0x005D02 bra.w $5a70 */
        }
    }
}
