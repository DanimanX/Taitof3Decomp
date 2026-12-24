/* ROM 0x00BF2E: scale entry offset in D2, clamp to [-0xB00, 0xB00), and enqueue sprite via 0x003E3C. */
#include "kk_auto.h"

int Kk_00BF2E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1_w, d2_w, d0_w, d3_w;

    d2_w = (uint16_t)r->d[2];                                      /* 0x00BF2E move.w d2,d1 */
    d1_w = (uint16_t)(d2_w + 0x0B00u);                             /* 0x00BF30 addi.w #$b00,d1 */
    if (d1_w >= 0x1600u) {                                         /* 0x00BF34 subi.w #$1600,d1 ; 0x00BF38 bcc.b $bf46 */
        /* 0x00BF46 */
        r->d[1] = set_word(r->d[1], (uint16_t)(d1_w - 0x1600u));
        wr8(m, r->a[1] + 2u, (uint8_t)(rd8(m, r->a[1] + 2u) + 1u)); /* 0x00BF46 addq.b #$1,$2(a1) */
        r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));     /* 0x00BF4A subq.w #$1,d6 */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x00BF4C rts */
        return 0;
    }

    d1_w = (uint16_t)((int16_t)d2_w >> 2);                         /* 0x00BF3A..0x00BF3C move.w d2,d1 ; asr.w #$2,d1 */
    r->d[1] = set_word(r->d[1], d1_w);
    d2_w = (uint16_t)(d2_w + d1_w);                                /* 0x00BF3E add.w d1,d2 */
    wr16(m, r->a[1] + 4u, d2_w);                                   /* 0x00BF40 move.w d2,$4(a1) ; 0x00BF44 bra.b $bf4e */

    d0_w = (uint16_t)((int16_t)(int8_t)r->d[0] + 0x133Bu);         /* 0x00BF4E..0x00BF50 ext.w d0 ; addi.w #$133b,d0 */
    r->d[0] = set_word(r->d[0], d0_w);
    d2_w = (uint16_t)((int16_t)(uint16_t)(d2_w + (uint16_t)r->d[3]) >> 4); /* 0x00BF54..0x00BF56 add.w d3,d2 ; asr.w #$4,d2 */
    r->d[2] = set_word(r->d[2], d2_w);
    d3_w = rd16(m, r->a[6] + 0x62u);                               /* 0x00BF58 move.w $62(a6),d3 */
    r->d[3] = set_word(r->d[3], d3_w);
    r->d[4] = 0x00001000u;                                         /* 0x00BF5C..0x00BF5E moveq #0,d4 ; move.w #$1000,d4 */
    r->d[5] = set_word(r->d[5], 0x0300u);                          /* 0x00BF62 move.w #$300,d5 */

    r->a[7] -= 8u;                                                 /* 0x00BF66 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    push_long(m, r, 0x0000BF6Eu);                                  /* 0x00BF6A jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0)
        return -1;

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x00BF6E movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x00BF72 rts */
    return 0;
}
