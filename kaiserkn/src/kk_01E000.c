/* ROM 0x01E000: fighter animation state: set state 0xB, play sounds 0xAE and 0x73 via Kk_007C16, flip X velocity when facing left, select animation frame/offset, run Kk_0066DE loop until A2+0x5E is non-zero, then clear A2+0x5E and branch to 0x01CC12. */
#include "kk_auto.h"

int Kk_01E000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];

    if (r->pc != 0x01E000u)
        return -1;

    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01E000 move.w #$b, $10(a2) */

    push_long(m, r, r->d[0]);                                      /* 0x01E006 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x01E00A move.w #$ae, d0 */
    push_long(m, r, 0x0001E014u);                                  /* 0x01E00E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01E014 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01E018 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0073u);                          /* 0x01E01C move.w #$73, d0 */
    push_long(m, r, 0x0001E026u);                                  /* 0x01E020 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01E026 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x01E02A..0x01E030 btst.b #$0, $c(a2) ; beq.b $1e036 */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x01E032 neg.l $34(a2) */
    }

    for (;;) {
        if (rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x01E036..0x01E03A tst.w $5e(a2) ; bne.b $1e082 */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x01E082 clr.w $5e(a2) */
            r->pc = 0x0001CC12u;                                   /* 0x01E086 bra.w $1cc12 */
            return 0;
        }
        {
            uint8_t flags = rd8(m, a2);
            if ((flags & 0x80u) != 0u) {                           /* 0x01E03C..0x01E042 btst.b #$7, $0(a2) */
                wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));          /* 0x01E044 move.w $22(a2), $1e(a2) */
                wr16(m, a2 + 0xA8u, 0x0020u);                      /* 0x01E04A move.w #$20, $a8(a2) */
            } else if ((flags & 0x40u) != 0u) {                    /* 0x01E052..0x01E058 btst.b #$6, $0(a2) */
                wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));          /* 0x01E05A move.w $22(a2), $1e(a2) */
                wr16(m, a2 + 0xA8u, 0u);                           /* 0x01E060 clr.w $a8(a2) */
            } else {
                wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));          /* 0x01E066 move.w $20(a2), $1e(a2) */
            }
        }
        a4 = r->a[4];
        if (rd32(m, a2 + 0x34u) != 0u && rd8(m, a4 + 6u) != 0u) {  /* 0x01E06C..0x01E076 */
            wr32(m, a2 + 0x34u, 0u);                               /* 0x01E078 clr.l $34(a2) */
        }
        push_long(m, r, 0x0001E080u);                              /* 0x01E07C jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            /* 0x006902 move.w #$1, -(a7) ; 0x006906 jsr $a86.w */
            push_word(m, r, 1u);
            push_long(m, r, 0x0000690Au);
            r->pc = 0x000A86u;
            return 0;
        }
    }
}
