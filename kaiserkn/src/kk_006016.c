/* ROM 0x006016: set anim 0x0E on fighter A2, advance anim script via 0x0066D0/0x0066DE with frame counter A2+0x9E, clear bit 4 of (A2) and set A2+0x9A=0x32 when finished, then tail-jump to (A2+0x78). */
#include "kk_auto.h"

int Kk_006016(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x006030u) goto L_006030;                           /* back from the call, which yielded */
    wr16(m, a2 + 0x5Au, 0x000Eu);                                  /* 0x006016 move.w #$e,$5a(a2) */
    push_long(m, r, 0x00006020u);                                  /* 0x00601C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x006020 move.w #$a,$10(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Eu));                      /* 0x006026 move.w $9e(a2),$62(a2) */
    push_long(m, r, 0x00006030u);                                  /* 0x00602C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x006030 */

L_006030:
    wr16(m, a2 + 0x9Eu, rd16(m, a2 + 0x62u));                      /* 0x006030 move.w $62(a2),$9e(a2) */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x006036..0x00603A tst.w $5e(a2) ; beq.b $6054 */
        wr8(m, a2 + 0u, (uint8_t)(rd8(m, a2 + 0u) & ~0x10u));      /* 0x00603C bclr.b #$4,$0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x006042 clr.w $5e(a2) */
        if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                  /* 0x006046..0x00604C btst.b #$1,$67(a2) ; bne.b $6054 */
            wr16(m, a2 + 0x9Au, 0x0032u);                          /* 0x00604E move.w #$32,$9a(a2) */
        }
    }

    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x006054 movea.l $78(a2),a0 */
    { r->pc = r->a[0]; return 0; }                              /* 0x006058 jmp (a0) (stack untouched) */
}
