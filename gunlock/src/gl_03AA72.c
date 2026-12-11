/* ROM 0x03AA72: advance Y-axis movement script at A4+0x50 (0x80 branch, 0x81 write byte to A4+off, else read Y velocity + duration). */
#include "gl_auto.h"

int Gl_03AA72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a6;
    uint8_t op;
    int16_t disp;
    uint32_t d0;

    wr32(m, sp - 8u, r->d[0]);                         /* 0x03AA72 movem.l d0/a6,-(a7) */
    wr32(m, sp - 4u, r->a[6]);
    r->a[7] = sp - 8u;

    a6 = rd32(m, a4 + 0x50u);                          /* 0x03AA76 movea.l $50(a4),a6 */
    for (;;) {
        op = rd8(m, a6);                               /* 0x03AA7A cmpi.b #$8f,(a6) */
        if ((int8_t)op > (int8_t)0x8Fu) {              /* 0x03AA7E ble.b $3aa9a */
            break;
        }
        a6 += 1u;                                      /* 0x03AA9A move.b (a6)+,d0 */
        op &= 0x7Fu;                                   /* 0x03AA9C andi.b #$7f,d0 */
        if (op == 0u) {                                /* 0x03AAA0 beq.b $3aab6 */
            a6 += 1u;                                  /* 0x03AAB6 addq.l #$1,a6 */
            disp = (int16_t)rd16(m, a6);               /* 0x03AAB8 move.w (a6)+,d0 */
            a6 += 2u;
            a6 += (uint32_t)(int32_t)disp;             /* 0x03AABA adda.w d0,a6 */
        } else if (op == 1u) {                         /* 0x03AAA2..0x03AAA6 cmpi.b #$1,d0 ; beq $3aabe */
            a6 += 1u;                                  /* 0x03AABE addq.l #$1,a6 */
            disp = (int16_t)rd16(m, a6);               /* 0x03AAC0 move.w (a6)+,d0 */
            a6 += 2u;
            wr8(m, a4 + (uint32_t)(int32_t)disp, rd8(m, a6 - 3u));
                                                       /* 0x03AAC2 move.b -$3(a6),(a4,d0.w) */
        } else {
            /* 0x03AAA8..0x03AAB4 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a6);      /* 0x03AA80..0x03AA82 move.w (a6)+,d0 ; ext.l d0 */
    a6 += 2u;
    wr32(m, a4 + 0x1Cu, d0);                           /* 0x03AA84 move.l d0,$1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);     /* 0x03AA88 add.l d0,$c(a4) */
    wr16(m, a4 + 0x54u, rd16(m, a6));                  /* 0x03AA8C move.w (a6)+,$54(a4) */
    a6 += 2u;
    wr32(m, a4 + 0x50u, a6);                           /* 0x03AA90 move.l a6,$50(a4) */

    r->d[0] = rd32(m, r->a[7]);                        /* 0x03AA94 movem.l (a7)+,d0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                 /* 0x03AA98 rts */
    return 0;
}
