/* ROM 0x01AE40: run fighter throw/attack state 0x4A on A2/A3, initializing animation via Kk_0066D0, stopping sound via Kk_007C2E, ticking Kk_0075F8/0x005ED0/Kk_0066DE, and exiting to 0x01A0EA. */
#include "kk_auto.h"

/* ROM 0x01AF26: initialize shared throw/attack loop for A2/A3, run frame checks, and exit to 0x01A0EA when A2+0x5E is set. */
static int sKk_01AF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    push_long(m, r, 0x0001AF2Au);                                  /* 0x01AF26 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, r->d[0]);                                      /* 0x01AF2A movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x01AF2E move.w $14(a3),d0 */
    push_long(m, r, 0x0001AF38u);                                  /* 0x01AF32 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01AF38 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr8(m, a3 + 0u, (uint8_t)(rd8(m, a3 + 0u) | 0x04u));           /* 0x01AF3C bset.b #$2,$0(a3) */
    wr8(m, a3 + 0u, (uint8_t)(rd8(m, a3 + 0u) | 0x01u));           /* 0x01AF42 bset.b #$0,$0(a3) */
    wr8(m, a2 + 2u, (uint8_t)(rd8(m, a2 + 2u) | 0x04u));           /* 0x01AF48 bset.b #$2,$2(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));          /* 0x01AF4E bclr.b #$0,$3(a2) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x01AF54 move.l $4(a2),$4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01AF5A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01AF5E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01AF62 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01AF66 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01AF6A clr.w $62(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x01AF6E move.w #$30,$a8(a2) */
    r->d[5] = 0u;                                                  /* 0x01AF74 moveq #$0,d5 */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x01AF76 clr.w $1e(a2) */
    r->d[7] = 0u;                                                  /* 0x01AF7A moveq #$0,d7 */

    r->pc = 0x01AF7Cu;
    return Kk_01B076(m, r);
}

int Kk_01AE40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* 0x01AE40 move.w $c(a2),$c(a3) */
    wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u));/* 0x01AE46 eori.w #$100,$c(a2) */
    wr16(m, a3 + 0x1Au, 0x0028u);                                  /* 0x01AE4C move.w #$28,$1a(a3) */
    wr16(m, a2 + 0x5Au, 0x004Au);                                  /* 0x01AE52 move.w #$4a,$5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x01AE58 clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01AE5C move.w #$b,$10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x01AE62 move.w #$a,$10(a3) */
    wr16(m, a2 + 0xB0u, 0xFFF4u);                                  /* 0x01AE68 move.w #$fff4,$b0(a2) */
    wr16(m, a2 + 0xB2u, 0x000Cu);                                  /* 0x01AE6E move.w #$c,$b2(a2) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x01AE74 clr.l $b8(a2) */
    wr16(m, a3 + 0x1Eu, 0u);                                       /* 0x01AE78 clr.w $1e(a3) */
    push_long(m, r, 0u);                                           /* 0x01AE7C move.l #$0,-(a7) */
    wr32(m, a2 + 0xB8u, 0u);                                       /* 0x01AE82 clr.l $b8(a2) */
    return sKk_01AF26(m, r);                                       /* 0x01AE86 bra.w $1af26 */
}
