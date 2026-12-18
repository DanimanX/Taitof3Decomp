/* ROM 0x02A804: initialize A2+0x66/0x68 to 0xFFFF and clear their high bytes when frame bit (A5-0x7EF2 & 7) is set in table 0x02A800[A5+0x13BC]. */
#include "kk_auto.h"

int Kk_02A804(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint16_t d1w;
    uint8_t mask;

    wr16(m, a2 + 0x66u, 0xFFFFu);                                  /* 0x02A804 move.w #$ffff,$66(a2) */
    wr16(m, a2 + 0x68u, 0xFFFFu);                                  /* 0x02A80A move.w #$ffff,$68(a2) */
    d0w = rd16(m, a5 - 0x7EF2u) & 7u;                              /* 0x02A810..0x02A814 move.w -$7ef2(a5),d0 ; andi.w #7,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d1w = rd16(m, a5 + 0x13BCu);                                   /* 0x02A818 move.w $13bc(a5),d1 */
    r->d[1] = set_word(r->d[1], d1w);

    mask = rd8(m, (uint32_t)(0x0002A800 + (int32_t)(int16_t)d1w)); /* 0x02A81C btst.l d0,$2a800(pc,d1.w) */
    if ((mask & (uint8_t)(1u << (d0w & 7u))) != 0u) {              /* 0x02A820 beq.b $2a82a */
        wr8(m, a2 + 0x66u, 0u);                                    /* 0x02A822 clr.b $66(a2) */
        wr8(m, a2 + 0x68u, 0u);                                    /* 0x02A826 clr.b $68(a2) */
    }
    r->a[7] += 4u;                                                 /* 0x02A82A rts */
    return 0;
}
