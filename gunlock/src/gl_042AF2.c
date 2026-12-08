/* ROM 0x042AF2: emit the marker's main sprite record plus a second "core" record
   into the display list at A0, stopping above the limit A5+0x6204. */
#include "gl_auto.h"

int Gl_042AF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t cam = rd32(m, r->a[5] - 0x2968u);

    /* 0x042AF2 movea.l $6204(a5),a1 ; 0x042AF6 cmpa.l a1,a0 ; 0x042AF8 ble.w $42b76 */
    a1 = rd32(m, r->a[5] + 0x6204u);
    r->a[1] = a1;
    if (a0 <= a1) {
        r->a[7] += 4u;                                          /* 0x042B76 rts */
        return 0;
    }
    /* 0x042AFC subq.w #$8,a0 ; 0x042AFE move.w $6c(a4),(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4 + 0x6Cu));
    /* 0x042B02 movem.l $8(a4),d4-d5 ; 0x042B08 movem.l $74(a4),d0-d1 */
    r->d[4] = rd32(m, a4 + 0x08u);
    r->d[5] = rd32(m, a4 + 0x0Cu);
    r->d[0] = rd32(m, a4 + 0x74u);
    r->d[1] = rd32(m, a4 + 0x78u);
    /* 0x042B0E add.l d0,d4 ; 0x042B10 add.l d1,d5 */
    r->d[4] += r->d[0];
    r->d[5] += r->d[1];
    /* 0x042B12 sub.l -$2968(a5),d4 ; asr.l #$8 both ; subq.l #$8 both */
    r->d[4] -= cam;
    r->d[4] = (uint32_t)((int32_t)r->d[4] >> 8);
    r->d[5] = (uint32_t)((int32_t)r->d[5] >> 8);
    r->d[4] -= 8u;
    r->d[5] -= 8u;
    /* 0x042B1E move.w d4,d6 ; 0x042B20 move.w d5,d7 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)r->d[4];
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[5];
    /* 0x042B22 andi.w #$fff,d4 ; 0x042B26 andi.w #$fff,d5 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((uint16_t)r->d[4] & 0xFFFu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)r->d[5] & 0xFFFu);
    /* 0x042B2A move.w d4,-(a0) ; 0x042B2C move.w d5,-(a0) ; 0x042B2E clr.l -(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[5]);
    a0 -= 4u;
    wr32(m, a0, 0u);
    /* 0x042B30 move.w $6a(a4),(a0) */
    wr16(m, a0, rd16(m, a4 + 0x6Au));
    /* 0x042B34 addi.w #$a0,d6 ; 0x042B38 cmpi.w #$140,d6 ; 0x042B3C bhi.b $42b78 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 0xA0u);
    if ((uint16_t)r->d[6] > 0x140u) {
        wr16(m, a4, 0u);                                        /* 0x042B78 clr.w (a4) */
        r->a[0] = a0;
        r->a[7] += 4u;                                          /* 0x042B7A rts */
        return 0;
    }
    /* 0x042B3E addi.w #$d0,d7 ; 0x042B42 cmpi.w #$1a0,d7 ; 0x042B46 bhi.b $42b78 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] + 0xD0u);
    if ((uint16_t)r->d[7] > 0x1A0u) {
        wr16(m, a4, 0u);
        r->a[0] = a0;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x042B48 cmpa.l a1,a0 ; 0x042B4A ble.b $42b76 */
    if (a0 <= a1) {
        r->a[0] = a0;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x042B4C subq.w #$8,a0 ; 0x042B4E move.w $6e(a4),(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4 + 0x6Eu));
    /* 0x042B52 movem.l $8(a4),d4-d5 */
    r->d[4] = rd32(m, a4 + 0x08u);
    r->d[5] = rd32(m, a4 + 0x0Cu);
    /* 0x042B58 sub.l -$2968(a5),d4 ; asr.l #$8 both ; subq.l #$8 both */
    r->d[4] -= cam;
    r->d[4] = (uint32_t)((int32_t)r->d[4] >> 8);
    r->d[5] = (uint32_t)((int32_t)r->d[5] >> 8);
    r->d[4] -= 8u;
    r->d[5] -= 8u;
    /* 0x042B64 andi.w #$fff,d4 ; 0x042B68 andi.w #$fff,d5 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((uint16_t)r->d[4] & 0xFFFu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)r->d[5] & 0xFFFu);
    /* 0x042B6C move.w d4,-(a0) ; 0x042B6E move.w d5,-(a0) ; 0x042B70 clr.l -(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[5]);
    a0 -= 4u;
    wr32(m, a0, 0u);
    /* 0x042B72 move.w $6a(a4),(a0) */
    wr16(m, a0, rd16(m, a4 + 0x6Au));

    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x042B76 rts */
    return 0;
}
