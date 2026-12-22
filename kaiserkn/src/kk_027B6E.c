/* ROM 0x027B6E: initialize 16-entry local particle/sprite table at A6-0x100 from ROM table 0x027E20[*(uint8_t*)SP] and target word 0x027E2C[idx], then fall through to 0x027BBA. */
#include "kk_auto.h"

int Kk_027B6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint32_t a3;
    uint32_t a4;
    uint16_t d7w;

    r->d[0] = 0u;                                                    /* 0x027B6E moveq #$0,d0 */
    d0 = rd8(m, r->a[7]);                                            /* 0x027B70 move.b (a7),d0 */
    r->d[0] = d0;
    push_long(m, r, r->a[6]);                                        /* 0x027B72 link.w a6,#$fef8 */
    r->a[6] = r->a[7];
    r->a[7] = (uint32_t)((int32_t)r->a[7] - 0x0108);

    wr32(m, r->a[6] - 0x0108u,
         rd32(m, 0x00027E20u + (uint32_t)((int32_t)(int16_t)d0 * 4))); /* 0x027B76..0x027B7E move.l (0x2a8,pc,d0.w*4),-$108(a6) ; nop */
    wr16(m, r->a[6] - 0x0102u,
         rd16(m, 0x00027E2Cu + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x027B80..0x027B88 move.w (0x2aa,pc,d0.w*2),-$102(a6) ; nop */

    d7w = 0x000Fu;                                                   /* 0x027B8A moveq #$f,d7 */
    a4 = r->a[6] - 0x0100u;                                          /* 0x027B8C lea -$100(a6),a4 */
    a3 = rd32(m, r->a[6] - 0x0108u);                                 /* 0x027B90 movea.l -$108(a6),a3 */

    for (;;) {
        wr16(m, a4, rd16(m, a3)); a3 += 2u;                          /* 0x027B94 move.w (a3)+,(a4) */
        wr16(m, a4 + 2u, 0x8000u);                                   /* 0x027B96 move.w #$8000,$2(a4) */
        d0 = rd16(m, a3); a3 += 2u;                                  /* 0x027B9C moveq #$0,d0 ; 0x027B9E move.w (a3)+,d0 */
        d0 = (d0 << 16) | (d0 >> 16);                                /* 0x027BA0 swap d0 */
        d0 = (uint32_t)((int32_t)d0 >> 2);                           /* 0x027BA2 asr.l #$2,d0 */
        wr32(m, a4 + 4u, d0);                                        /* 0x027BA4 move.l d0,$4(a4) */
        a3 += 2u;                                                    /* 0x027BA8 addq.l #$2,a3 */
        wr32(m, a4 + 8u, 0u);                                        /* 0x027BAA clr.l $8(a4) */
        wr16(m, a4 + 0x0Cu, rd16(m, a3)); a3 += 2u;                  /* 0x027BAE move.w (a3)+,$c(a4) */
        a4 += 0x10u;                                                 /* 0x027BB2 lea $10(a4),a4 */
        d7w = (uint16_t)(d7w - 1u);                                  /* 0x027BB6 dbra d7,$27b94 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = d0;
    r->d[7] = 0x0000FFFFu;
    r->a[3] = a3;
    r->a[4] = a4;
    r->pc = 0x00027BBAu;                                             /* fall through to 0x027BBA */
    return 0;
}
