/* ROM 0x03AA06: advance X-axis movement script at A4+0x50 (0x80 branch, 0x81 write byte to A4+off, else read X velocity + duration). */
#include "gl_auto.h"

int Gl_03AA06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a6;
    uint8_t op;
    int16_t disp;
    uint32_t d0;

    wr32(m, sp - 8u, r->d[0]);                         /* 0x03AA06 movem.l d0/a6,-(a7) */
    wr32(m, sp - 4u, r->a[6]);
    r->a[7] = sp - 8u;

    a6 = rd32(m, a4 + 0x50u);                          /* 0x03AA0A movea.l $50(a4),a6 */
    for (;;) {
        op = rd8(m, a6);                               /* 0x03AA0E cmpi.b #$8f,(a6) */
        if ((int8_t)op > (int8_t)0x8Fu) {              /* 0x03AA12 ble.b $3aa2e */
            break;
        }
        a6 += 1u;                                      /* 0x03AA2E move.b (a6)+,d0 */
        op &= 0x7Fu;                                   /* 0x03AA30 andi.b #$7f,d0 */
        if (op == 0u) {                                /* 0x03AA34 beq.b $3aa4a */
            a6 += 1u;                                  /* 0x03AA4A addq.l #$1,a6 */
            disp = (int16_t)rd16(m, a6);               /* 0x03AA4C move.w (a6)+,d0 */
            a6 += 2u;
            a6 += (uint32_t)(int32_t)disp;             /* 0x03AA4E adda.w d0,a6 */
        } else if (op == 1u) {                         /* 0x03AA36..0x03AA3A cmpi.b #$1,d0 ; beq $3aa52 */
            a6 += 1u;                                  /* 0x03AA52 addq.l #$1,a6 */
            disp = (int16_t)rd16(m, a6);               /* 0x03AA54 move.w (a6)+,d0 */
            a6 += 2u;
            wr8(m, a4 + (uint32_t)(int32_t)disp, rd8(m, a6 - 3u));
                                                       /* 0x03AA56 move.b -$3(a6),(a4,d0.w) */
        } else {
            /* 0x03AA3C..0x03AA48 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a6);      /* 0x03AA14..0x03AA16 move.w (a6)+,d0 ; ext.l d0 */
    a6 += 2u;
    wr32(m, a4 + 0x18u, d0);                           /* 0x03AA18 move.l d0,$18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);     /* 0x03AA1C add.l d0,$8(a4) */
    wr16(m, a4 + 0x54u, rd16(m, a6));                  /* 0x03AA20 move.w (a6)+,$54(a4) */
    a6 += 2u;
    wr32(m, a4 + 0x50u, a6);                           /* 0x03AA24 move.l a6,$50(a4) */

    r->d[0] = rd32(m, r->a[7]);                        /* 0x03AA28 movem.l (a7)+,d0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                 /* 0x03AA2C rts */
    return 0;
}
