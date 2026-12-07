/* ROM 0x02606A: step player launch/scripted movement from A4+0xA4 pointer and draw thruster sprite */
#include "gl_auto.h"

/* ROM 0x02CC44: append sprite entry with ROM handler 0x032542 to 0x406664 list */
static int sGl_02CC44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[5] - 0x1A42u);

    /* 0x02CC44..0x02CC4E */
    r->a[1] = a1;
    if (a1 >= 0x406664u) {
        /* 0x02CC76..0x02CC82 */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x02CC50..0x02CC74 */
    wr16(m, r->a[5] - 0x1A3Eu, (uint16_t)(rd16(m, r->a[5] - 0x1A3Eu) + 1u));
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, r->a[5] - 0x2968u)) >> 8);
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);
    wr16(m, a1, 0u);
    wr16(m, a1 + 2u, 0u);
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);
    wr32(m, a1 + 12u, r->a[0]);
    wr32(m, a1 + 16u, 0x00032542u);
    r->a[1] = a1 + 20u;
    wr32(m, r->a[5] - 0x1A42u, r->a[1]);
    r->a[7] += 4u;
    return 0;
}

int Gl_02606A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b;
    int32_t d0s;

    /* 0x02606A movea.l $a4(a4),a0 ; moveq #$0,d5 ; move.b (a0)+,d5 */
    r->a[0] = rd32(m, r->a[4] + 0xA4u);
    b = rd8(m, r->a[0]);
    r->a[0] += 1u;
    r->d[5] = b;

    /* 0x026072 bmi.b $260b0 */
    if (b & 0x80u) {
        /* 0x0260B0 move.l #$ffffffff,$a4(a4) ; rts */
        wr32(m, r->a[4] + 0xA4u, 0xFFFFFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026074 move.l a0,$a4(a4) */
    wr32(m, r->a[4] + 0xA4u, r->a[0]);
    /* 0x026078 cmpi.b #$7e,d5 ; beq.b $260ae ; 0x02607E cmpi.b #$7f,d5 ; beq.b $260ae */
    if (b == 0x7Eu || b == 0x7Fu) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026084 move.l -$2954(a5),d0 ; cmpi.l #$200,d0 ; ble.b $26096 ; move.l #$200,d0 */
    d0s = (int32_t)rd32(m, r->a[5] - 0x2954u);
    if (d0s > 0x200) {
        d0s = 0x200;
    }
    /* 0x026096 sub.l d0,$c(a4) */
    wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) - (uint32_t)d0s);

    /* 0x02609A..0x0260A8 */
    r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[3] = 0x0Au;
    r->a[0] = 0x000C001Eu;
    return sGl_02CC44(m, r);
}
