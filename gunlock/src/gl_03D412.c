/* ROM 0x03D412: queue a sprite entry for the object at A4. The three longs at
 * A4+0x30..0x38 (X, Y, depth) take the deltas at A4+8/A4+0xC; the depth's low
 * byte is cleared and +0x100 added, then 0x02A04E divides X/Y by it (the
 * zero-depth case uses the 0x02DE84 variant). Afterwards A4+0x62 is flipped:
 * while the result is non-zero the object just returns, otherwise the frame
 * index at A4+0x60 advances by 0x20 and reaches 0x80 kills the object
 * (clr.w (A4)). */
#include "gl_auto.h"

/* 0x02DE84 (no capture reaches it yet, not counted): same queue as 0x02DE44
 * but writes D4, D3, D0, D1, D5, A0 and tag 0x3257E; the pointer walk clamps
 * to D0=D1=0x7FF, D2=0xFFFF. */
static void de84_queue(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x0982u);               /* 0x02DE84 movea.l $982(a5),a1 */

    if (a1 >= 0x00408E88u) {                           /* 0x02DE88 cmpa.l #$408e88,a1 */
        r->d[0] = set_word(r->d[0], 0x07FFu);          /* 0x02DEB6 move.w #$7ff,d0 */
        r->d[1] = set_word(r->d[1], 0x07FFu);          /* 0x02DEBA move.w #$7ff,d1 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);          /* 0x02DEBE move.w #$ffff,d2 */
        r->a[7] += 4u;                                 /* 0x02DEC2 rts */
        return;
    }

    wr16(m, a5 + 0x0986u, (uint16_t)(rd16(m, a5 + 0x0986u) + 1u)); /* 0x02DE90 addq.w #1,$986(a5) */
    r->d[0] -= rd32(m, a5 - 0x2968u);                  /* 0x02DE94 sub.l -$2968(a5),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);       /* 0x02DE98 asr.l #8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);       /* 0x02DE9A asr.l #8,d1 */

    wr16(m, a1 + 0u, 0u);                              /* 0x02DE9C clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);               /* 0x02DE9E move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);               /* 0x02DEA0 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);               /* 0x02DEA2 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);               /* 0x02DEA4 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);              /* 0x02DEA6 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, r->a[0]);                        /* 0x02DEA8 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x0003257Eu);                    /* 0x02DEAA move.l #$3257e,(a1)+ */
    r->a[1] = a1 + 20u;
    wr32(m, a5 + 0x0982u, r->a[1]);                    /* 0x02DEB0 move.l a1,$982(a5) */
    r->a[7] += 4u;                                     /* 0x02DEB4 rts */
}

int Gl_03D412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    {   /* 0x03D412 movem.l ([$30,a4]),d0-d2 : the vector at *(a4+0x30) */
        uint32_t p = rd32(m, a4 + 0x30u);
        r->d[0] = rd32(m, p + 0u);
        r->d[1] = rd32(m, p + 4u);
        r->d[2] = rd32(m, p + 8u);
    }
    r->d[0] += rd32(m, a4 + 0x08u);                    /* 0x03D41A add.l $8(a4),d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                    /* 0x03D41E add.l $c(a4),d1 */
    r->d[2] &= 0xFFFFFF00u;                            /* 0x03D422 clr.b d2 */

    if (r->d[2] != 0u) {                               /* 0x03D424 tst.l d2 ; 0x03D426 beq */
        r->d[2] += 0x0100u;                            /* 0x03D428 addi.l #$100,d2 */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x03D42E move.w $46(a4),d3 */
        r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u)); /* 0x03D432 move.w $44(a4),d4 */
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x60u)); /* 0x03D436 move.w $60(a4),d5 */
        r->a[0] = rd32(m, a4 + 0x64u);                 /* 0x03D43A movea.l $64(a4),a0 */
        push_long(m, r, 0x0003D444u);                  /* 0x03D43E jsr $2a04e */
        Gl_02A04E(m, r);
    } else {
        /* 0x03D45A (no capture reaches it yet, not counted) */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x60u));
        r->a[0] = rd32(m, a4 + 0x64u);
        push_long(m, r, 0x0003D470u);                  /* 0x03D46A jsr $2de84 */
        de84_queue(m, r);
    }

    {   /* 0x03D444 not.b $62(a4) ; 0x03D448 bne -> rts */
        uint8_t b = (uint8_t)~rd8(m, a4 + 0x62u);
        wr8(m, a4 + 0x62u, b);
        if (b != 0u) {
            r->a[7] += 4u;                             /* 0x03D458 rts */
            return 0;
        }
    }
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 0x20u)); /* 0x03D44A addi.w #$20,$60(a4) */
    if (rd16(m, a4 + 0x60u) >= 0x0080u) {              /* 0x03D450 cmpi.w #$80,$60(a4) ; bcc */
        wr16(m, a4, 0u);                               /* 0x03D486 clr.w (a4) */
    }
    r->a[7] += 4u;                                     /* 0x03D456/0x03D484/0x03D488 rts */
    return 0;
}
