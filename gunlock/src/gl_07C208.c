/* ROM 0x07C208: fires the object at A4 as a homing shot: counts the collision
 * layers with 0x30798 (subtracting the speed from A4+0x36), selects the frame
 * group (A4+0x3A), projects and queues the sprite with 0x29BD8 / 0x2B310 and
 * hands the actual emission to 0x3058A. */
#include "gl_auto.h"

int Gl_07C208(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x07C208 addq.w #$1,$60(a4) */
    push_long(m, r, 0x0007C212u);                        /* 0x07C20C jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                       /* 0x07C212 beq.b $7c232 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]); /* 0x07C214 sub.w d1,$36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {
            /* 0x07C218 bmi.w $7c364 - the shared death block at 0x07C364
             * (0x07C364 no capture reaches it yet, not counted) */
            return -1;
        }
        if (rd8(m, a4 + 0x3Au) == 0u) {                  /* 0x07C21C tst.b $3a(a4) ; 0x07C220 bne */
            wr8(m, a4 + 0x3Au, 0xFFu);                   /* 0x07C222 st.b $3a(a4) */
            w = (uint16_t)((uint16_t)(rd16(m, a4 + 0x46u) & 0x00C0u) + 2u); /* 0x07C226 move.w $46(a4),d3 ; 0x07C22A andi.w #$c0 ; 0x07C22E addq.w #$2 */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | w;
            goto l23A;                                   /* 0x07C230 bra.b $7c23a */
        }
    }
    wr8(m, a4 + 0x3Au, 0u);                              /* 0x07C232 sf.b $3a(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07C236 move.w $46(a4),d3 */

l23A:
    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07C23A movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = 0u;                                        /* 0x07C240 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                /* 0x07C242 move.b $38(a4),d5 ; 0x07C246 addq.b #$8 */
              (uint8_t)(rd8(m, a4 + 0x38u) + 0x08u);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |                /* 0x07C248 lsr.b #$4,d5 */
              (uint8_t)((uint8_t)r->d[5] >> 4);
    r->a[0] = 0x000C2484u;                               /* 0x07C24A lea $c2484.l,a0 */
    push_long(m, r, 0x0007C256u);                        /* 0x07C250 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);              /* 0x07C256 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);              /* 0x07C25C move.w d4,$44(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07C260 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07C266 move.w $46(a4),d3 */
    push_long(m, r, 0x0007C270u);                        /* 0x07C26A jsr $2b310.l */
    if (Gl_02B310(m, r) < 0)
        return -1;

    if ((int8_t)rd8(m, a4 + 0x62u) < 0) {                /* 0x07C270 tst.b $62(a4) ; 0x07C274 bpl */
        /* 0x07C276..0x07C29E: scale D4 from A4+0x11, then jsr 0x47E0A with
         * A3 = A4+0xC0 (0x07C276 no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u); /* 0x07C2A4 move.w $44(a4),d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;         /* 0x07C2A8 move.w #$4,d2 */
    /* 0x07C2AC jmp $3058a.l - a tail call: the callee's rts pops our own
     * return address, so no extra frame. */
    return Gl_03058A(m, r);
}
