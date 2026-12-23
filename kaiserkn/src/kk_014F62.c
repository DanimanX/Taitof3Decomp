/* ROM 0x014F62: start fighter attack state (lookup script A4, SFX 0x14, set gravity -0x6000 and state 7, face opponent, negate X vel if facing right, advance 0x0066DE until yield at 0x000A86). */
#include "kk_auto.h"

int Kk_014F62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t sp;

    push_long(m, r, 0x00014F66u);                                  /* 0x014F62 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;

    push_long(m, r, r->d[0]);                                      /* 0x014F66 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0014u);                          /* 0x014F6A move.w #$14, d0 */
    push_long(m, r, 0x00014F74u);                                  /* 0x014F6E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014F74 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & ~0x04u));    /* 0x014F78 bclr.b #$2, $3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x014F7E clr.l $38(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                              /* 0x014F82 move.l #$ffffa000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0007u);                                  /* 0x014F8A move.w #$7, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x014F90 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x014F94 clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x014F98 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x014F9C move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x014FA2 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x014FA8 move.w #$30, $a8(a2) */

    push_long(m, r, 0x00014FB2u);                                  /* 0x014FAE jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x014FB2..0x014FB8 btst.b #$0, $c(a2) ; beq.b $14fea */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x014FBA..0x014FBE neg.l $34(a2) ; bra.b $14fea */
    }

    sp = r->a[7];
    push_long(m, r, 0x00014FEEu);                                  /* 0x014FEA jsr $66de.w */
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp - 4u) return -1;
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    r->pc = 0x014FEEu;                                             /* back from the frame wait */
    return Kk_014FEE(m, r);
}
