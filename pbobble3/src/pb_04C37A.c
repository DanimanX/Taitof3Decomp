/* ROM 0x04C37A: test and clear bit 6 of flag byte A5+0x2E68; if previously set, call 0x12D8EC and 0x12DA9C. */
#include "pb_auto.h"

int Pb_04C37A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint16_t d0, d1;
    uint8_t byte_val;

    r->a[7] = save_sp;                              /* 0x04C37A movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    a0 = a5 + 0x2E68u;                              /* 0x04C37E lea.l $2e68(a5), a0 */
    push_word(m, r, 6u);                            /* 0x04C382 move.w #$6, -(a7) */
    d0 = rd16(m, r->a[7]);                          /* 0x04C386 move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1 = (uint16_t)(d0 >> 3);                       /* 0x04C388..0x04C38A move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x04C38C adda.w d1, a0 */
    d0 &= 7u;                                       /* 0x04C38E andi.w #$7, d0 */
    byte_val = rd8(m, a0);                          /* 0x04C392 bclr.b d0, (a0) */
    wr8(m, a0, (uint8_t)(byte_val & (uint8_t)~(1u << (d0 & 7u))));

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C394 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    if ((byte_val & (uint8_t)(1u << (d0 & 7u))) != 0u) { /* 0x04C398 beq.b $4c3ce */
        /* 0x04C39A..0x04C3CA (no capture reaches it yet, not counted) */
        push_word(m, r, 0x000Fu);                   /* 0x04C39A move.w #$f, -(a7) */
        push_word(m, r, 0x00DFu);                   /* 0x04C39E move.w #$df, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x04C3A2 move.w #$0, -(a7) */
        push_word(m, r, 0x0004u);                   /* 0x04C3A6 move.w #$4, -(a7) */
        push_long(m, r, 0x0004C3B0u);               /* 0x04C3AA jsr $12d8ec.l */
        return -1;                                  /* 0x12D8EC not translated (ROM data) */
    }

    r->a[7] = sp + 4u;                              /* 0x04C3CE rts */
    return 0;
}
