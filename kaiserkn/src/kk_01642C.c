/* ROM 0x01642C: throw 0x0162BC, script event 2 on the ground: spark, screen shake, hit effect, knock-down timer */
#include "kk_auto.h"

/* 0x04D7D6: spark effect of kind D0 at x = D1: sound 0x1ED (0x096D0A plays it only when 0x1398 or
 * 0x3156 of A5 allow it), then falls into 0x04D7E2 */
static int spark(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x01EDu);                                          /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x04D7E0u);                                        /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, r->a[5] + 0x1398u) & 0x80u) != 0u || (rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) {
        if (Kk_096D1A(m, r) < 0) return -1;
    } else {
        r->a[7] += 4u;                                                 /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 2u;                                                     /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
}

int Kk_01642C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0x0Cu);            /* 0x01642C move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0001u)); /* 0x016430 andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x016434 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x016436 move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0006u)); /* 0x01643A subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x000Eu)); /* 0x01643C addi.w #$e, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0xAEu));                  /* 0x016440 move.w $ae(a2), d2 */
    r->d[3] = 0x0u;                                                    /* 0x016444 moveq #$0, d3 */
    push_long(m, r, r->a[1]);                                          /* 0x016446 movem.l a1, -(a7) */
    push_long(m, r, 0x016450u);                                        /* 0x01644A jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x016450 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, r->a[2] + 0x03u, (uint8_t)(rd8(m, r->a[2] + 0x03u) | 0x01u));         /* 0x016454 bset.b #$0, $3(a2) */
    wr16(m, r->a[5] + 0x6166u, 0x0020u);                               /* 0x01645A move.w #$20, $6166(a5) */
    r->d[0] = 0x0u;                                                    /* 0x016460 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0xAEu));                  /* 0x016462 move.w $ae(a2), d1 */
    push_long(m, r, r->a[1]);                                          /* 0x016466 movem.l a1, -(a7) */
    push_long(m, r, 0x016470u);                                        /* 0x01646A jsr $4d7d6.l */
    if (spark(m, r) < 0) return -1;
    r->a[0] = r->a[4];                                                 /* 0x016470 movea.l a4, a0 */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                                     /* 0x016472 movea.l $6c(a2), a1 */
    push_long(m, r, 0x01647Cu);                                        /* 0x016476 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) return -1;
    r->a[1] = rd32(m, r->a[7]);                                        /* 0x01647C movem.l (a7)+, a1 */
    r->a[7] += 4u;
    push_long(m, r, 0x016484u);                                        /* 0x016480 jsr $7bc2.w */
    if (Kk_007BC2(m, r) < 0) return -1;
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) { r->pc = 0x016494u; return 0; } /* 0x016484..0x016488 tst.w $60(a3) ; bpl.b $16494 */
    wr16(m, r->a[2] + 0x64u, 0x001Eu);                                      /* 0x01648A move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                  /* 0x016490 st.b $139a(a5) */
    r->pc = 0x016494u; return 0;
}
