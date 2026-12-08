/* ROM 0x032446: emit one sprite-strip tile quad into sprite RAM: D1 = the
 * (x,y) tile coordinates looked up in the 0x35050 strip table, D6 = the ROM
 * strip descriptor; the 0x32748 dispatch (index 0 here) then blits it. */
#include "gl_auto.h"

int Gl_032446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a4;
    uint32_t a0;
    uint16_t idx;

    /* 0x032446 move.b (a1)+,d1 ; ext.w ; asl.w #$3,d1 ; add.w d3,d1 ; swap d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a1);
    a1 += 1u;
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[1]);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 3));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[3]));
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);

    /* 0x032450 move.b (a1)+,d1 ; ext.w ; asl.w #$3,d1 ; add.w d2,d1 ; andi.l #$fff0fff */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a1);
    a1 += 1u;
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[1]);
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 3));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2]));
    r->d[1] &= 0x0FFF0FFFu;
    r->a[1] = a1;

    /* 0x03245E move.l (a1,d6.w*4),d6 ; d0 = d6 ; d6 &= $ffffff ; a4 = d6 ;
     * 0x03246C rol.l #$4,d0 ; andi.w #$c,d0 ; moveq #$0,d4 */
    r->d[6] = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6] * 4u);
    r->d[0] = r->d[6];
    r->d[6] &= 0x00FFFFFFu;
    a4 = r->d[6];
    r->a[4] = a4;
    r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Cu));
    r->d[4] = 0u;

    /* 0x032474 jmp ([$32748,pc,d0.w]) */
    idx = (uint16_t)(r->d[0] & 0x0Fu);
    if (idx != 0u) {
        /* 0x32758 and 0x330F8/0x33B54/0x345BA blitters: no capture reaches them */
        return -1;
    }

    /* ---- handler ROM 0x32758 ---- */
    /* 0x32758 move.b (a4)+,d6 ; 0x3275A bmi.w $32854 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4);
    a4 += 1u;
    r->a[4] = a4;
    if ((r->d[6] & 0x80u) == 0u) {
        return -1;                                      /* 0x3275E/0x3280C: other strip formats */
    }

    /* 0x32854 moveq #$0,d0 ; move.b (a4),d0 ; lsl.w #$3 ; neg.w ; add.w a0,d0 ;
     * sub.w $6206(a5),d0 ; bmi.w $32650 */
    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3));
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->a[0]));
    r->d[0] = set_word(r->d[0],
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[5] + 0x6206u)));
    if (((uint16_t)r->d[0] & 0x8000u) != 0u) {
        r->a[7] += 4u;                                  /* 0x32862 bmi.w $32650 (rts) */
        return 0;
    }

    /* 0x32866 andi.w #$ff,d5 ; 0x3286A andi.w #$7f,d6 ; beq.b $328e2 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x00FFu));
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] & 0x007Fu));
    if ((uint16_t)r->d[6] == 0u) {
        return -1;                                      /* 0x328E2 (no capture reaches it yet) */
    }

    /* 0x32870 moveq #$0,d7 ; move.b (a4)+,d7 ; adda.w d7,a4 */
    r->d[7] = 0u;
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, a4);
    a4 += 1u;
    a4 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[7];
    r->a[4] = a4;

    /* 0x32876 jmp ([$3287e,pc,d6.w*4]) -- index 6 = 0x330CA */
    if ((uint16_t)r->d[6] != 6u) {
        return -1;
    }

    /* 0x330CA: three 0x7?00 + data pairs, the D5|0x800 slot and the (d1,d4) tail */
    a0 = r->a[0];
    a0 -= 8u; wr16(m, a0, 0x7400u);                     /* 0x330CA subq.l #8,a0 ; move.w #$7400,(a0) */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));       /* 0x330D0 */
    a0 -= 8u; wr16(m, a0, 0xCC00u);                     /* 0x330D4 */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));       /* 0x330DA */
    a0 -= 8u; wr16(m, a0, 0x7C00u);                     /* 0x330DE */
    a0 -= 8u; a4 -= 2u; wr16(m, a0, rd16(m, a4));       /* 0x330E4 */
    a0 -= 8u;                                           /* 0x330E8 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | 0x0800u)); /* 0x330EA ori.w #$800,d5 */
    wr16(m, a0, (uint16_t)r->d[5]);                     /* 0x330EE move.w d5,(a0) */
    a0 -= 4u; wr32(m, a0, r->d[1]);                     /* 0x330F0 move.l d1,-(a0) */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[4]);           /* 0x330F2 move.w d4,-(a0) */
    a4 -= 2u; a0 -= 2u; wr16(m, a0, rd16(m, a4));       /* 0x330F4 move.w -(a4),-(a0) */
    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                      /* 0x330F6 rts */
    return 0;
}
