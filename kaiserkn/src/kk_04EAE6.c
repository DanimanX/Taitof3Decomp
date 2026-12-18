/* ROM 0x04EAE6: walk walker A2 right until X >= target A2+0x10 (then transition to turn-around 0x04EB26 or 0x04EB98) and draw via 0x04EC56. */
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
        wr8(m, a2 + 0x0Bu, 0xFFu);                                 /* 0x04EC62 st.b $b(a2) */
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

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04EC7E..0x04EC82 move.w $8(a2),d3 ; sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 6u);                          /* 0x04EC86..0x04EC88 moveq #0,d4 ; move.w $6(a3),d4 */
    d5w = rd16(m, a3 + 8u);                                        /* 0x04EC8C move.w $8(a3),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if (rd8(m, a2 + 0x0Au) != 0u) {                                /* 0x04EC90..0x04EC94 tst.b $a(a2) ; beq */
        r->d[5] ^= 0x0100u;                                        /* 0x04EC96 bchg.b #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04EC9A..0x04ECA0 */
    d0w = (uint16_t)(frame_tbl[d0w] + rd16(m, a3 + 4u));           /* 0x04ECA4..0x04ECAA */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04ECAE jmp $3e3c.l */
}

int Kk_04EAE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EAE6..0x04EAEC btst.b #0,$13a9(a5) ; bne.w $4ec56 */
        return helper_04EC56(m, r);
    }

    d0w = rd16(m, a2 + 2u) & 0x01E0u;                              /* 0x04EAF0..0x04EAF4 move.w $2(a2),d0 ; andi.w #$1e0,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x04EAF8 bne.b $4eb0c */
        if (rd8(m, a2 + 0x0Bu) != 0u) {                            /* 0x04EAFA..0x04EAFE tst.b $b(a2) ; bne.w $4eb8a */
            wr8(m, a2 + 0x0Au, (uint8_t)~rd8(m, a2 + 0x0Au));      /* 0x04EB8A not.b $a(a2) */
            wr16(m, a2, 0u);                                       /* 0x04EB8E clr.w (a2) */
            wr32(m, a2 - 0x0Cu, 0x0004EB98u);                      /* 0x04EB90 move.l #$4eb98,-$c(a2) */
            return Kk_04EB98(m, r);
        }
        d0w = rd16(m, a2 + 4u);                                    /* 0x04EB02 move.w $4(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= (int16_t)rd16(m, a2 + 0x10u)) {        /* 0x04EB06..0x04EB0A cmp.w $10(a2),d0 ; bge.b $4eb1a */
            wr16(m, a2, 0x0013u);                                  /* 0x04EB1A move.w #$13,(a2) */
            wr32(m, a2 - 0x0Cu, 0x0004EB26u);                      /* 0x04EB1E move.l #$4eb26,-$c(a2) */
            return Kk_04EB26(m, r);
        }
    }

    push_long(m, r, 0x0004EB10u);                                  /* 0x04EB0C jsr $4ec00(pc) */
    Kk_04EC00(m, r);
    wr16(m, a2 + 2u, (uint16_t)(rd16(m, a2 + 2u) + 0x0020u));      /* 0x04EB10 addi.w #$20,$2(a2) */
    return helper_04EC56(m, r);                                    /* 0x04EB16 bra.w $4ec56 */
}
