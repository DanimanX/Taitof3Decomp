/* ROM 0x002354: format nibble D0[19:16] as one uppercase ASCII/tile hex digit (keeping D6[15:8] attr) into -(A0). */
#include "kk_auto.h"

int Kk_002354(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t d4 = r->d[0];                         /* 0x00235C move.l d0,d4 */
    uint32_t d6 = r->d[6];
    uint16_t d5w = 0x0000u;                        /* 0x002358 move.w #$0,d5 */

    r->a[7] = sp - 8u;                             /* 0x002354 movem.l d4-d5,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);

    d4 = (d4 >> 4) | (d4 << 28);                   /* 0x00235E ror.l #$4,d4 ; 0x002360 bra.b $237a */

    for (;;) {                                     /* 0x002360 bra.b $237a */
        uint16_t d4w = (uint16_t)(d4 & 0xFFFFu);
        uint8_t ch;

        d4w = (uint16_t)((d4w << 4) | (d4w >> 12)); /* 0x00237A rol.w #$4,d4 */
        d4 = (d4 & 0xFFFF0000u) | d4w;
        ch = (uint8_t)(((uint8_t)d4w & 0x0Fu) + 0x30u); /* 0x00237C..0x002382 move.b d4,d6 ; andi.b #$f,d6 ; addi.b #$30,d6 */
        if (ch >= 0x3Au) {                         /* 0x002386..0x00238A cmpi.b #$3a,d6 ; bcs.b $238e */
            ch = (uint8_t)(ch + 7u);               /* 0x00238C addq.b #$7,d6 */
        }
        d6 = (d6 & 0xFFFFFF00u) | ch;
        a0 -= 2u;                                  /* 0x00238E move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)(d6 & 0xFFFFu));

        d5w = (uint16_t)(d5w - 1u);                /* 0x002390 dbra d5,$237a */
        if (d5w == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = d6;
    r->a[0] = a0;
    r->d[4] = rd32(m, r->a[7] + 0u);               /* 0x002394 movem.l (a7)+,d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                             /* 0x002398 rts */
    return 0;
}
