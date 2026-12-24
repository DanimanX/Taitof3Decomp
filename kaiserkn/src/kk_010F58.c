/* ROM 0x010F58: if Z is set and ~(A2+0x67) bit 1 is set exit to 0x011BF6; else play SFX 0xB2 via Kk_007C16, set move A2+0x5A to 0x3C (A2+0x34==0) or 0x46, and exit to 0x005CCC. */
#include "kk_auto.h"

int Kk_010F58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x010F6Cu) goto L_010F6C;
    if (r->pc == 0x010F5Au) goto L_010F5A;
    if ((r->sr & 0x0004u) != 0u) {                                 /* 0x010F58 bne.b $10f6c */
L_010F5A:;
        uint8_t d0b = rd8(m, a2 + 0x67u);                          /* 0x010F5A move.b $67(a2), d0 */
        d0b = (uint8_t)(~d0b);                                     /* 0x010F5E not.b d0 */
        d0b &= 0x0Fu;                                              /* 0x010F60 andi.b #$f, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if ((d0b & 0x02u) != 0u) {                                 /* 0x010F64..0x010F68 btst #$1, d0 ; bne.w $11bf6 */
            { r->pc = 0x011BF6u; return 0; }                        /* 0x011BF6 (no stack change) */
        }
    }

L_010F6C:
    push_long(m, r, r->d[0]);                                      /* 0x010F6C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x010F70 move.w #$b2, d0 */
    push_long(m, r, 0x00010F7Au);                                  /* 0x010F74 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x010F7A movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x010F7E..0x010F82 tst.l $34(a2) ; bne.b $10f8e */
        wr16(m, a2 + 0x5Au, 0x003Cu);                              /* 0x010F84 move.w #$3c, $5a(a2) */
        { r->pc = 0x005CCCu; return 0; }                                                  /* 0x010F8A jmp $5ccc.w */
    }

    wr16(m, a2 + 0x5Au, 0x0046u);                                  /* 0x010F8E move.w #$46, $5a(a2) */
    { r->pc = 0x005CCCu; return 0; }                                                      /* 0x010F94 jmp $5ccc.w */
}
