/* ROM 0x00BF1A: decrement counter at A1+1; if negative advance A1+2 and set D2 step +-0x10 before falling into 0x00BF2E, else draw sprite directly at 0x00BF4E via Kk_003E3C. */
#include "kk_auto.h"

int Kk_00BF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t cnt;
    uint16_t d0w, d2w, d3w;

    cnt = (uint8_t)(rd8(m, a1 + 1u) - 1u);                        /* 0x00BF1A subq.b #$1, $1(a1) */
    wr8(m, a1 + 1u, cnt);
    if ((int8_t)cnt < 0) {                                         /* 0x00BF1E bpl.b $bf4e */
        wr8(m, a1 + 2u, (uint8_t)(rd8(m, a1 + 2u) + 1u));          /* 0x00BF20 addq.b #$1, $2(a1) */
        r->d[2] = 0x00000010u;                                     /* 0x00BF24 moveq #$10, d2 */
        d3w = (uint16_t)r->d[3];                                   /* 0x00BF26..0x00BF2A cmpi.w #$a80, d3 ; bpl.b $bf2e */
        if (((uint16_t)(d3w - 0x0A80u) & 0x8000u) != 0u) {
            r->d[2] = set_word(r->d[2], (uint16_t)(-(int16_t)(uint16_t)r->d[2])); /* 0x00BF2C neg.w d2 */
        }
        return Kk_00BF2E(m, r);                                    /* fall through to 0x00BF2E */
    }

    d0w = (uint16_t)((int16_t)(int8_t)r->d[0] + 0x133Bu);          /* 0x00BF4E..0x00BF50 ext.w d0 ; addi.w #$133b, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d2w = (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[3]);       /* 0x00BF54 add.w d3, d2 */
    d2w = (uint16_t)((int16_t)d2w >> 4);                           /* 0x00BF56 asr.w #$4, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = rd16(m, r->a[6] + 0x62u);                                /* 0x00BF58 move.w $62(a6), d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = 0x00001000u;                                         /* 0x00BF5C..0x00BF5E moveq #0, d4 ; move.w #$1000, d4 */
    r->d[5] = set_word(r->d[5], 0x0300u);                          /* 0x00BF62 move.w #$300, d5 */

    r->a[7] -= 8u;                                                 /* 0x00BF66 movem.l a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    push_long(m, r, 0x0000BF6Eu);                                  /* 0x00BF6A jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x00BF6E movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] += 4u;                                                 /* 0x00BF72 rts */
    return 0;
}
