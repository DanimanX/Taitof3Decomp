/* ROM 0x040852: clamp the object's velocity-X (A4+0x18) to [-3..3], store it as a
 * word at A4+0x62, ease A4+0x1C toward zero when A4+0xD2 is clear, then add
 * A4+0x18 to A4+0x08 and A4+0x1C to A4+0x0C (position/velocity integration). */
#include "gl_auto.h"

int Gl_040852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0;
    int16_t c;

    /* 0x040852 move.l $18(a4),d0 */
    d0 = (int32_t)rd32(m, a4 + 0x18u);

    /* 0x040856 asr.l #$7,d0 */
    d0 >>= 7;

    /* 0x040858 cmpi.w #$3,d0 ; 0x04085C ble.b $40862 */
    c = (int16_t)((uint32_t)d0 & 0xFFFFu);
    if (c <= 3) {
        /* 0x040862 cmpi.w #$FFFD,d0 ; 0x040866 bpl.b $4086C */
        c = (int16_t)((uint32_t)d0 & 0xFFFFu);
        if (c >= 0) {
            /* 0x04086C */
        } else {
            d0 = (int32_t)(int16_t)0xFFFD;   /* 0x040868 move.w #$FFFD,d0 */
        }
    } else {
        d0 = 3;                              /* 0x04085E moveq #$3,d0 */
    }

    /* 0x04086C addq.w #$3,d0 */
    d0 += 3;

    /* 0x04086E move.w d0,$62(a4) */
    wr16(m, a4 + 0x62u, (uint16_t)((uint32_t)d0 & 0xFFFFu));

    /* 0x040872 tst.b $d2(a4) ; 0x040876 bne.b $40888 */
    if (rd8(m, a4 + 0xD2u) == 0) {
        /* 0x040878 move.l $64(a4),d0 */
        d0 = (int32_t)rd32(m, a4 + 0x64u);
        /* 0x04087C neg.l d0 */
        d0 = -d0;
        /* 0x04087E sub.l $1c(a4),d0 */
        d0 -= (int32_t)rd32(m, a4 + 0x1Cu);
        /* 0x040882 asr.l #$5,d0 */
        d0 >>= 5;
        /* 0x040884 add.l d0,$1c(a4) */
        wr32(m, a4 + 0x1Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) + d0));
    }

    /* 0x040888 move.l $18(a4),d0 */
    d0 = (int32_t)rd32(m, a4 + 0x18u);
    /* 0x04088C add.l d0,$8(a4) */
    wr32(m, a4 + 0x08u, (uint32_t)((int32_t)rd32(m, a4 + 0x08u) + d0));

    /* 0x040890 move.l $1c(a4),d0 */
    d0 = (int32_t)rd32(m, a4 + 0x1Cu);
    /* 0x040894 add.l d0,$c(a4) */
    wr32(m, a4 + 0x0Cu, (uint32_t)((int32_t)rd32(m, a4 + 0x0Cu) + d0));

    /* 0x040898 rts */
    r->a[7] = r->a[7] + 4u;
    r->d[0] = (uint32_t)d0;
    return 0;
}
