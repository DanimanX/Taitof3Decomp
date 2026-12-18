/* ROM 0x027AFE: step one particle slot A4 (accelerate if age >= 0x28, integrate Y, scale, and tail-call Kk_003E3C). */
#include "kk_auto.h"

int Kk_027AFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint16_t age = rd16(m, a4);                                    /* 0x027AFE tst.w (a4) */
    uint32_t d0, d1;
    uint16_t d2w, d3w, scale;

    if ((int16_t)age < 0) {                                        /* 0x027B00 bmi.b $27b6c */
        r->a[7] += 4u;                                             /* 0x027B6C rts */
        return 0;
    }

    if (age >= 0x0028u) {                                          /* 0x027B02..0x027B06 cmpi.w #$28,(a4) ; bcs.b $27b18 */
        int32_t vy = (int32_t)rd32(m, a4 + 8u);                    /* 0x027B08 move.l $8(a4),d0 */
        d0 = (uint32_t)(vy >> 4);                                  /* 0x027B0C asr.l #$4,d0 */
        d1 = (uint32_t)((int32_t)d0 >> 1);                         /* 0x027B0E..0x027B10 move.l d0,d1 ; asr.l #$1,d1 */
        d0 += d1;                                                  /* 0x027B12 add.l d1,d0 */
        wr32(m, a4 + 8u, (uint32_t)vy + d0);                       /* 0x027B14 add.l d0,$8(a4) */
        r->d[1] = d1;
    }

    d0 = rd32(m, a4 + 8u) + rd32(m, a4 + 4u);                      /* 0x027B18..0x027B1C move.l $8(a4),d0 ; add.l $4(a4),d0 */
    wr32(m, a4 + 4u, d0);                                          /* 0x027B20 move.l d0,$4(a4) */

    d0 = rd32(m, a4 + 8u) << 6;                                    /* 0x027B24..0x027B28 move.l $8(a4),d0 ; lsl.l #$6,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x027B2A swap d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 >= 0x0100u) {                                 /* 0x027B2C..0x027B30 cmpi.w #$100,d0 ; bcc.b $27b68 */
        wr16(m, a4, 0xFFFFu);                                      /* 0x027B68 move.w #$ffff,(a4) */
        r->a[7] += 4u;                                             /* 0x027B6C rts */
        return 0;
    }

    wr16(m, a4, (uint16_t)(age + 1u));                             /* 0x027B32 addq.w #$1,(a4) */
    scale = (uint16_t)(((uint16_t)(uint8_t)d0 << 8) | (uint8_t)d0); /* 0x027B34..0x027B38 move.b d0,d4 ; lsl.w #8,d4 ; move.b d0,d4 */
    r->d[4] = ((uint32_t)scale << 16) | 0x01FEu;                   /* 0x027B3A..0x027B3C swap d4 ; move.w #$1fe,d4 */
    d2w = (uint16_t)(rd16(m, a4 + 2u) + 0x00A0u);                  /* 0x027B40..0x027B44 move.w $2(a4),d2 ; addi.w #$a0,d2 */
    d3w = (uint16_t)(rd16(m, a4 + 4u) + rd16(m, a6 - 0x0108u) + 0x0020u); /* 0x027B48..0x027B50 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    if ((int16_t)d3w >= 0x0100) {                                  /* 0x027B54..0x027B58 cmpi.w #$100,d3 ; bge.b $27b6c */
        r->a[7] += 4u;                                             /* 0x027B6C rts */
        return 0;
    }

    r->d[5] = set_word(r->d[5], 0x0320u);                          /* 0x027B5A move.w #$320,d5 */
    r->d[0] = set_word(d0, rd16(m, a4 + 0x0Cu));                   /* 0x027B5E move.w $c(a4),d0 */
    return Kk_003E3C(m, r);                                        /* 0x027B62 jmp $3e3c.l */
}
