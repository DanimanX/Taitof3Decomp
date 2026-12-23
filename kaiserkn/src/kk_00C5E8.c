/* ROM 0x00C5E8: update fighter A2+0x58 action state from button edge inputs (A2+0x68/0x69) or directional input (A2+0x67) jump table at 0x00C682, then bra to 0x00C4DE. */
#include "kk_auto.h"

/* Helper for 0x00C6A0/0x00C6CC/0x00C70C/0x00C742: choose between left_val and right_val from opponent X minus self X and facing bit. */
static uint16_t sKk_00C6A0_dir(const f3mem_t *m, uint32_t a2, uint32_t *d0_io,
                               uint16_t left_val, uint16_t right_val)
{
    int16_t opp_x = (int16_t)rd16(m, rd32(m, a2 + 0x6Cu) + 4u);    /* move.w ([$6c, a2], $4), d0 */
    int16_t self_x = (int16_t)rd16(m, a2 + 4u);                    /* sub.w $4(a2), d0 */

    *d0_io = set_word(*d0_io, (uint16_t)(opp_x - self_x));
    if (opp_x < self_x || (opp_x == self_x && (rd8(m, a2 + 0x0Cu) & 1u) != 0u)) {
        return left_val;
    }
    return right_val;
}

int Kk_00C5E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0 = 0u;                                              /* 0x00C5E8 moveq #$0, d0 */
    uint32_t d1 = r->d[1];
    uint8_t d1b = (uint8_t)((uint8_t)~rd8(m, a2 + 0x68u) & 7u);    /* 0x00C5EA..0x00C5F6 move.b $68(a2),d1 ; not.b d1 ; andi.b #$7,d1 */
    uint8_t d0b = (uint8_t)((uint8_t)~rd8(m, a2 + 0x69u) & 7u);    /* 0x00C5EE..0x00C5FA move.b $69(a2),d0 ; not.b d0 ; andi.b #$7,d0 */
    uint16_t d0w;
    int16_t disp;
    uint32_t target;

    d1b ^= d0b;                                                    /* 0x00C5FE eor.b d0, d1 */
    d1 = (d1 & 0xFFFFFF00u) | d1b;
    d0 = d0b;                                                      /* a button that is held stays in D0 when nothing changed */
    if (d1b != 0u) {                                               /* 0x00C600 beq.b $c658 */
        d0b &= d1b;                                                /* 0x00C602 and.b d1, d0 */
        d0 = d0b;
        if (d0b != 0u) {                                           /* 0x00C604 beq.b $c658 */
            if ((rd8(m, a2) & 0x80u) != 0u) {                      /* 0x00C606..0x00C60C btst.b #$7,$0(a2) ; beq.b $c614 */
                d0b = (uint8_t)(d0b + 0x0Eu);                      /* 0x00C60E addi.b #$e, d0 ; 0x00C612 bra.b $c61e */
            } else if ((rd8(m, a2 + 0x67u) & 2u) == 0u) {          /* 0x00C614..0x00C61A btst.b #$1,$67(a2) ; bne.b $c61e */
                d0b = (uint8_t)(d0b + 7u);                         /* 0x00C61C addq.b #$7, d0 */
            }
            d0w = (uint16_t)(d0b - 1u);                            /* 0x00C61E subq.w #$1, d0 */
            d0 = d0w;
            wr16(m, a2 + 0x58u,                                    /* 0x00C620 move.w $c62e(pc, d0.w*2), $58(a2) ; 0x00C626..0x00C628 nop ; DATA 0x00C62E-0x00C657: 21 action words, buttons 1..7 standing low / high / airborne */
                 rd16(m, 0x0000C62Eu + (uint32_t)(int32_t)(int16_t)d0w * 2u));
            r->d[0] = d0;
            r->d[1] = d1;
            { r->pc = 0x00C4DEu; return 0; }                                              /* 0x00C62A bra.w $c4de (stack untouched) */
        }
    }

    if ((rd8(m, a2 + 3u) & 4u) != 0u) {                            /* 0x00C658..0x00C65E btst.b #$2,$3(a2) ; bne.w $c4de */
        r->d[0] = d0;
        r->d[1] = d1;
        { r->pc = 0x00C4DEu; return 0; }                                                  /* exits to 0x00C4DE (stack untouched) */
    }

    d0b = (uint8_t)~rd8(m, a2 + 0x67u);                            /* 0x00C662..0x00C666 move.b $67(a2),d0 ; not.b d0 */
    d0w = (uint16_t)(d0b & 0x0Fu);                                 /* 0x00C668 andi.w #$f, d0 */
    d0 = d0w;
    if (d0w == 0u) {                                               /* 0x00C66C bne.b $c676 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x00C66E clr.w $58(a2) */
        r->d[0] = d0;
        r->d[1] = d1;
        { r->pc = 0x00C4DEu; return 0; }                                                  /* 0x00C672 bra.w $c4de (stack untouched) */
    }

    d0w = (uint16_t)((uint16_t)(d0w - 1u) * 2u);                   /* 0x00C676..0x00C678 subq.w #$1,d0 ; add.w d0,d0 */
    disp = (int16_t)rd16(m, 0x0000C682u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x00C67A move.w $c682(pc, d0.w), d0 */
    d0 = set_word(d0, (uint16_t)disp);
    target = (uint32_t)(0x0000C682 + (int32_t)disp);               /* 0x00C67E jmp $c682(pc, d0.w) */

    switch (target) {
    case 0x0000C6A0u:                                              /* ROM 0x00C6A0 */
        wr16(m, a2 + 0x58u, sKk_00C6A0_dir(m, a2, &d0, 2u, 1u));
        break;
    case 0x0000C6CCu:                                              /* ROM 0x00C6CC */
        wr16(m, a2 + 0x58u, sKk_00C6A0_dir(m, a2, &d0, 1u, 2u));
        break;
    case 0x0000C6F8u:                                              /* ROM 0x00C6F8 */
        wr16(m, a2 + 0x58u, 4u);                                   /* 0x00C6F8 move.w #$4, $58(a2) ; 0x00C6FE bra.w $c4de */
        break;
    case 0x0000C702u:                                              /* ROM 0x00C702 */
        wr16(m, a2 + 0x58u, 3u);                                   /* 0x00C702 move.w #$3, $58(a2) ; 0x00C708 bra.w $c4de */
        break;
    case 0x0000C70Cu:                                              /* ROM 0x00C70C */
        wr16(m, a2 + 0x58u, sKk_00C6A0_dir(m, a2, &d0, 6u, 5u));   /* 0x00C70C move.w ([$6c, a2], $4), d0 ; 0x00C714 sub.w $4(a2), d0 ; then the signs and the facing bit pick 6 or 5 */
        break;
    case 0x0000C738u:                                              /* ROM 0x00C738 */
        wr16(m, a2 + 0x58u, 3u);                                   /* 0x00C738 move.w #$3, $58(a2) ; 0x00C73E bra.w $c4de */
        break;
    case 0x0000C742u:                                              /* ROM 0x00C742 */
        wr16(m, a2 + 0x58u, sKk_00C6A0_dir(m, a2, &d0, 5u, 6u));
        break;
    case 0x0000C76Eu:                                              /* ROM 0x00C76E */
        wr16(m, a2 + 0x58u, 3u);                                   /* 0x00C76E move.w #$3, $58(a2) */
        break;
    default:
        return -1;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->pc = 0x00C4DEu;                                             /* bra.w $c4de (stack untouched) */
    return 0;
}
