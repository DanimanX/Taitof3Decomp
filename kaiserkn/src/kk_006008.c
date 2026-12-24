/* ROM 0x006008: shared routine (was private in 9 files) */
#include "kk_auto.h"

/* ROM 0x006008: select anim 0x0C (bit 1 of A2+0x67 set) or 0x0E (clear), advance via Kk_0066D0/Kk_0066DE with counter A2+0x9E, and exit via jmp ($78(A2)). */
int Kk_006008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x000Cu);                                  /* 0x006008 move.w #$c, $5a(a2) */
    if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                      /* 0x00600E..0x006014 btst.b #$1, $67(a2) ; bne.b $601c */
        wr16(m, a2 + 0x5Au, 0x000Eu);                              /* 0x006016 move.w #$e, $5a(a2) */
    }

    push_long(m, r, 0x00006020u);                                  /* 0x00601C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x006020 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Eu));                      /* 0x006026 move.w $9e(a2), $62(a2) */

    push_long(m, r, 0x00006030u);                                  /* 0x00602C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x006030 */

    wr16(m, a2 + 0x9Eu, rd16(m, a2 + 0x62u));                      /* 0x006030 move.w $62(a2), $9e(a2) */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x006036..0x00603A tst.w $5e(a2) ; beq.b $6054 */
        wr8(m, a2 + 0u, (uint8_t)(rd8(m, a2 + 0u) & ~0x10u));      /* 0x00603C bclr.b #$4, $0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x006042 clr.w $5e(a2) */
        if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                  /* 0x006046..0x00604C btst.b #$1, $67(a2) ; bne.b $6054 */
            wr16(m, a2 + 0x9Au, 0x0032u);                          /* 0x00604E move.w #$32, $9a(a2) */
        }
    }

    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x006054 movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x006058 jmp (a0) (stack untouched) */
}
