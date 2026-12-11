/* ROM 0x03ACDA: advance X/Y/Z-axis movement script at A4+0x50 (0x80 branch, 0x81 write byte to A4+off, else read X/Y/Z velocities + duration). */
#include "gl_auto.h"

int Gl_03ACDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a6;
    uint8_t op;
    int16_t disp;
    uint32_t d0;

    wr32(m, sp - 8u, r->d[0]);                         /* 0x03ACDA movem.l d0/a6,-(a7) */
    wr32(m, sp - 4u, r->a[6]);
    r->a[7] = sp - 8u;

    a6 = rd32(m, a4 + 0x50u);                          /* 0x03ACDE movea.l $50(a4),a6 */
    for (;;) {
        op = rd8(m, a6);                               /* 0x03ACE2 cmpi.b #$8f,(a6) */
        if ((int8_t)op > (int8_t)0x8Fu) {              /* 0x03ACE6 ble.b $3ad1a */
            break;
        }
        a6 += 1u;                                      /* 0x03AD1A move.b (a6)+,d0 */
        op &= 0x7Fu;                                   /* 0x03AD1C andi.b #$7f,d0 */
        if (op == 0u) {                                /* 0x03AD20 beq.b $3ad36 */
            a6 += 1u;                                  /* 0x03AD36 addq.l #$1,a6 */
            disp = (int16_t)rd16(m, a6);               /* 0x03AD38 move.w (a6)+,d0 */
            a6 += 2u;
            a6 += (uint32_t)(int32_t)disp;             /* 0x03AD3A adda.w d0,a6 */
        } else if (op == 1u) {                         /* 0x03AD22..0x03AD26 cmpi.b #$1,d0 ; beq $3ad3e */
            a6 += 1u;                                  /* 0x03AD3E addq.l #$1,a6 */
            disp = (int16_t)rd16(m, a6);               /* 0x03AD40 move.w (a6)+,d0 */
            a6 += 2u;
            wr8(m, a4 + (uint32_t)(int32_t)disp, rd8(m, a6 - 3u));
                                                       /* 0x03AD42 move.b -$3(a6),(a4,d0.w) */
        } else {
            /* 0x03AD28..0x03AD34 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a6);      /* 0x03ACE8..0x03ACEA move.w (a6)+,d0 ; ext.l d0 */
    a6 += 2u;
    wr32(m, a4 + 0x18u, d0);                           /* 0x03ACEC move.l d0,$18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);     /* 0x03ACF0 add.l d0,$8(a4) */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a6);      /* 0x03ACF4..0x03ACF6 move.w (a6)+,d0 ; ext.l d0 */
    a6 += 2u;
    wr32(m, a4 + 0x1Cu, d0);                           /* 0x03ACF8 move.l d0,$1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);     /* 0x03ACFC add.l d0,$c(a4) */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a6);      /* 0x03AD00..0x03AD02 move.w (a6)+,d0 ; ext.l d0 */
    a6 += 2u;
    wr32(m, a4 + 0x20u, d0);                           /* 0x03AD04 move.l d0,$20(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d0);     /* 0x03AD08 add.l d0,$10(a4) */
    wr16(m, a4 + 0x54u, rd16(m, a6));                  /* 0x03AD0C move.w (a6)+,$54(a4) */
    a6 += 2u;
    wr32(m, a4 + 0x50u, a6);                           /* 0x03AD10 move.l a6,$50(a4) */

    r->d[0] = rd32(m, r->a[7]);                        /* 0x03AD14 movem.l (a7)+,d0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                 /* 0x03AD18 rts */
    return 0;
}
