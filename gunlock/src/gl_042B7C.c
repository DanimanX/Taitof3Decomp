/* ROM 0x042B7C: draw the marker's sprite once per frame through 0x02D184 and
   retire it when the frame index A4+0x70 reaches 7. */
#include "gl_auto.h"

int Gl_042B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1;

    /* 0x042B7C tst.l $60(a4) ; 0x042B80 bmi.b $42bd4 */
    if ((rd32(m, a4 + 0x60u) & 0x80000000u) != 0u) {
        r->a[7] += 4u;                                          /* 0x042BD4 rts */
        return 0;
    }
    /* 0x042B82 move.w $64(a4),d0 ; 0x042B86 move.w $66(a4),d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x64u) << 8;   /* 0x042B8A ext.l d0 ; 0x042B8E lsl.l #$8 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x66u) << 8;   /* 0x042B8C ext.l d1 ; 0x042B90 lsl.l #$8 */
    /* 0x042B92 tst.b $40(a4) ; 0x042B96 beq.b $42ba4 */
    if (rd8(m, a4 + 0x40u) != 0u) {
        /* 0x042B98 movea.l $60(a4),a1 ; 0x042B9C add.l $8(a1),d0 ; 0x042BA0 add.l $c(a1),d1 */
        a1 = rd32(m, a4 + 0x60u);
        r->a[1] = a1;
        r->d[0] += rd32(m, a1 + 0x08u);
        r->d[1] += rd32(m, a1 + 0x0Cu);
    }
    /* 0x042BA4 move.w #$32,d3 ; 0x042BA8 move.w $70(a4),d5 ; 0x042BAC subq.w #$1,d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0032u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x70u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] - 1u);
    /* 0x042BAE lea.l $42bd6(pc),a1 ; 0x042BB4 move.w (a1,d5.w*2),d5 */
    r->a[1] = 0x00042BD6u;
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | rd16(m, 0x00042BD6u + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u);
    /* 0x042BB8 lea.l $c05ae.l,a0 ; 0x042BBE jsr $2d184.l */
    r->a[0] = 0x000C05AEu;
    push_long(m, r, 0x00042BC4u);
    Gl_02D184(m, r);
    /* 0x042BC4 cmpi.w #$7,$70(a4) ; 0x042BCA bne.b $42bd4 */
    if (rd16(m, a4 + 0x70u) != 0x7u) {
        r->a[7] += 4u;                                          /* 0x042BD4 rts */
        return 0;
    }
    /* 0x042BCC move.l #$ffffffff,$60(a4) */
    wr32(m, a4 + 0x60u, 0xFFFFFFFFu);

    r->a[7] += 4u;                                              /* 0x042BD4 rts */
    return 0;
}
