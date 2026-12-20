/* ROM 0x038BF8: AI aggressiveness check via Kk_02AE04 (on miss update A2+0x11E from 0x038E7C and exit to 0x037B98); else roll PRNG mod 4 and check opponent state A3+0x5C and range D2.w/D3.w, exiting to 0x037B98 or yielding at 0x000A86 via Kk_02A770/0x02A8A2 or Kk_02A96A. */
#include "kk_auto.h"

static int s_yield_02A770_02A8A2(const f3mem_t *m, f3regs_t *r,
                                 uint32_t ret_770, uint32_t ret_8a2)
{
    push_long(m, r, ret_770);                                      /* jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* clr.w $58(a2) */
    push_long(m, r, ret_8a2);                                      /* jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

static int s_yield_02A96A(const f3mem_t *m, f3regs_t *r, uint16_t anim, uint32_t ret_pc)
{
    r->d[0] = set_word(r->d[0], anim);                             /* move.w #anim, d0 */
    push_long(m, r, ret_pc);                                       /* jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}

int Kk_038BF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint16_t d0w;
    uint16_t d2w = (uint16_t)r->d[2];
    int16_t d3s = (int16_t)(uint16_t)r->d[3];

    push_long(m, r, 0x00038BFEu);                                  /* 0x038BF8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x038BFE beq.w $38e6c */
        d0w = rd16(m, a5 + 0x13BCu);                               /* 0x038E6C move.w $13bc(a5), d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x038E70 add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x038E72 move.w $38e7c(pc,d0.w), $11e(a2) */
             rd16(m, 0x00038E7Cu + (uint32_t)(int32_t)(int16_t)d0w));
        r->pc = 0x00037B98u;
        return 0;                                                  /* 0x038E78 bra.w $37b98 (stack untouched) */
    }

    push_long(m, r, 0x00038C06u);                                  /* 0x038C02 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x038C06 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    if (d0w != 0u) {                                               /* 0x038C0A beq.b $38c40 */
        if (rd16(m, a3 + 0x5Cu) == 0u) {                           /* 0x038C0C..0x038C10 tst.w $5c(a3) ; beq.w $37b98 */
            r->pc = 0x00037B98u;
            return 0;
        }
        if (d2w > 0x005Eu || d3s > 0x0054) {                       /* 0x038C14..0x038C1E */
            return s_yield_02A770_02A8A2(m, r, 0x00038C26u, 0x00038C30u); /* 0x038C20..0x038C2A */
        }
        return s_yield_02A96A(m, r, 0x0036u, 0x00038C3Cu);         /* 0x038C32..0x038C36 */
    }

    if (rd16(m, a3 + 0x5Cu) == 0u) {                               /* 0x038C40..0x038C44 tst.w $5c(a3) ; beq.w $37b98 */
        r->pc = 0x00037B98u;
        return 0;
    }
    if (d2w > 0x005Eu || d3s > 0x0058) {                           /* 0x038C48..0x038C52 */
        return s_yield_02A770_02A8A2(m, r, 0x00038C5Au, 0x00038C64u); /* 0x038C54..0x038C5E */
    }
    return s_yield_02A96A(m, r, 0x003Du, 0x00038C70u);             /* 0x038C66..0x038C6A */
}
