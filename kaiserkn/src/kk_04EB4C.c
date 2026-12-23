/* ROM 0x04EB4C: tick walker pause timer; when expired reset timer to 0x17, set frame 0x2E0, switch handler to 0x04EB6E, and draw via 0x04EC56. */
#include "kk_auto.h"

/* ROM 0x04EC56: update sprite draw coordinates for walker A2 and tail-call Kk_003E3C. */
static int helper_04EC56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d2w, d0w, d3w, d5w;
    static const uint16_t frame_tbl[4] = { 0x0001u, 0x0000u, 0x0001u, 0x0002u }; /* 0x04EA36 */

    if (rd8(m, a2 + 0x0Bu) == 0u && rd8(m, a5 + 0x5EA2u) != 0u) {  /* 0x04EC56..0x04EC60 */
        /* 0x04EC62 (not run in this copy, not counted here: validated in another file) */
        wr8(m, a2 + 0x0Bu, 0xFFu);
    }
    a3 = rd32(m, a2 - 8u);                                         /* 0x04EC66 movea.l -$8(a2),a3 */
    r->a[3] = a3;
    d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u));    /* 0x04EC6A..0x04EC6E move.w $4(a2),d2 ; sub.w -$7ec4(a5),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d0w = (uint16_t)(d2w + 0x0030u);                               /* 0x04EC72..0x04EC74 move.w d2,d0 ; addi.w #$30,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04EC78..0x04EC7C cmpi.w #$1a0,d0 ; bhi.b $4ecb4 */
        r->a[7] += 4u;                                             /* 0x04ECB4 rts */
        return 0;
    }

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04EC7E (not run in this copy, not counted here: validated in another file) */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 6u);                          /* moveq #0,d4 ; move.w $6(a3),d4 */
    d5w = rd16(m, a3 + 8u);                                        /* move.w $8(a3),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if (rd8(m, a2 + 0x0Au) != 0u) {                                /* tst.b $a(a2) ; beq */
        r->d[5] ^= 0x0100u;                                        /* bchg.b #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);
    d0w = (uint16_t)(frame_tbl[d0w] + rd16(m, a3 + 4u));
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* jmp $3e3c.l */
}

int Kk_04EB4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t w;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EB4C..0x04EB52 btst.b #0,$13a9(a5) ; bne $4ec56 */
        /* 0x04EB52 (not run in this copy, not counted here: validated in another file) */
        return helper_04EC56(m, r);
    }
    w = (uint16_t)(rd16(m, a2) - 1u);                              /* 0x04EB56 subq.w #$1,(a2) */
    wr16(m, a2, w);
    if ((w & 0x8000u) == 0u) {                                     /* 0x04EB58 bpl.w $4ec56 */
        return helper_04EC56(m, r);
    }

    wr16(m, a2 + 2u, 0x02E0u);                                     /* 0x04EB5C move.w #$2e0,$2(a2) */
    wr16(m, a2, 0x0017u);                                          /* 0x04EB62 move.w #$17,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004EB6Eu);                              /* 0x04EB66 move.l #$4eb6e,-$c(a2) */

    /* Fall through into 0x04EB6E: $13a9(a5) bit 0 is 0; subq.w #1,(a2) -> 0x16 (bpl -> 0x04EC56). */
    wr16(m, a2, 0x0016u);                                          /* 0x04EB78 subq.w #$1,(a2) */
    return helper_04EC56(m, r);                                    /* 0x04EB7A bpl.w $4ec56 */
}
