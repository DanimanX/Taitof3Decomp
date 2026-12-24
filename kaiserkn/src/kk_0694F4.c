/* ROM 0x0694F4: copy A5+0x6A48 into A5+0x677E, step HUD sprite slot 7 (D0=0x7009F, D1=3), clear A5+0x6782, step slot 2 (D0=0x20097, D1=-1) via 0x05FB8A, and clear A5+0x677E. */
#include "kk_auto.h"

int Kk_0694F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 12u;                                   /* 0x0694F4 movem.l d0-d1/a0,-(a7) */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->a[0]);

    wr16(m, a5 + 0x677Eu, rd16(m, a5 + 0x6A48u));                  /* 0x0694F8 move.w $6a48(a5),$677e(a5) */
    r->d[0] = 0x0007009Fu;                                         /* 0x0694FE move.l #$7009f,d0 */
    r->d[1] = set_word(r->d[1], 3u);                               /* 0x069504 move.w #$3,d1 */
    push_long(m, r, 0x0006950Eu);                                  /* 0x069508 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    wr16(m, a5 + 0x6782u, 0u);                                     /* 0x06950E move.w #$0,$6782(a5) */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                          /* 0x069514 move.w #$ffff,d1 */
    r->d[0] = 0x00020097u;                                         /* 0x069518 move.l #$20097,d0 */
    push_long(m, r, 0x00069524u);                                  /* 0x06951E jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x069524 move.w #$0,$677e(a5) */
    sp = r->a[7];                                                  /* 0x06952A movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u + 4u;                                       /* 0x06952E rts */
    return 0;
}
