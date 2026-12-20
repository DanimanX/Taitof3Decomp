/* ROM 0x03888A: AI fighter distance/state check; dispatches to 0x037B98, 0x038CE4, 0x038766, Kk_02A96A (yields at 0x000A86), or Kk_02A770 + 0x02A8A2 (yields at 0x000A86). */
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

int Kk_03888A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d2w = (uint16_t)r->d[2];
    int16_t d3s = (int16_t)(uint16_t)r->d[3];
    uint16_t st;

    if ((int32_t)r->d[6] >= 0) {                                   /* 0x03888A tst.l d6 / 0x03888C bpl.w $37b98 */
        r->pc = 0x00037B98u;
        return 0;                                                  /* 0x037B98 (stack untouched) */
    }
    st = rd16(m, a3 + 0x5Cu);
    if (st == 6u) {                                                /* 0x038890 cmpi.w #$6, $5c(a3) / 0x038896 beq.w $3895c */
        goto L_03895C;
    }
    if (st == 0x000Bu) {                                           /* 0x03889A cmpi.w #$b, $5c(a3) / 0x0388A0 beq.w $38ce4 */
        r->pc = 0x00038CE4u;
        return 0;                                                  /* 0x038CE4 (stack untouched) */
    }
    if ((int32_t)rd32(m, a3 + 0x3Cu) >= 0) {                       /* 0x0388A4 tst.l $3c(a3) / 0x0388A8 bmi.b $388bc */
        return s_yield_02A770_02A8A2(m, r, 0x000388B0u, 0x000388BAu); /* 0x0388AA..0x0388B4 */
    }

    /* 0x0388BC: d6 < 0, $5c != 6, $5c != 0xB (checks repeated at entry to loop) */
    if (d2w > 0x0050u || d3s > 0x0058) {                           /* 0x0388D6..0x0388F2 */
        return s_yield_02A770_02A8A2(m, r, 0x000388E2u, 0x000388ECu); /* 0x0388DC..0x0388E6 */
    }
    return s_yield_02A96A(m, r, 0x0018u, 0x000388FEu);             /* 0x0388F4..0x0388F8 */

L_03895C:
    push_long(m, r, 0x00038960u);                                  /* 0x03895C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x038960 bmi.w $38766 */
        r->pc = 0x00038766u;
        return 0;                                                  /* 0x038766 (stack untouched) */
    }

    /* 0x038902: d6 is negative when entered from 0x038964 */
    if (d2w > 0x0040u || d3s > 0x0050) {                           /* 0x038908..0x038912 */
        return s_yield_02A770_02A8A2(m, r, 0x0003891Au, 0x00038924u); /* 0x038914..0x03891E */
    }
    return s_yield_02A96A(m, r, 0x0038u, 0x00038930u);             /* 0x038926..0x03892A */
}
