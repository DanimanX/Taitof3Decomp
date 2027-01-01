/* ROM 0x04C326: UNVERIFIED (no callers; calls 0x12D8EC and 0x12DA9C which hold ROM data, not code): set bit 6 of A5+0x2E68 and call 0x12D8EC/0x12DA9C. */
#include "pb_auto.h"

int Pb_04C326(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0;
    uint16_t d0, d1;
    uint8_t byte_val;

    r->a[7] = save_sp;                              /* 0x04C326 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    a0 = a5 + 0x2E68u;                              /* 0x04C32A lea.l $2e68(a5), a0 */
    push_word(m, r, 6u);                            /* 0x04C32E move.w #$6, -(a7) */
    d0 = rd16(m, r->a[7]);                          /* 0x04C332 move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1 = (uint16_t)(d0 >> 3);                       /* 0x04C334..0x04C336 move.w d0, d1 ; lsr.w #$3, d1 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;           /* 0x04C338 adda.w d1, a0 */
    d0 &= 7u;                                       /* 0x04C33A andi.w #$7, d0 */
    byte_val = rd8(m, a0);                          /* 0x04C33E bset.b d0, (a0) */
    wr8(m, a0, (uint8_t)(byte_val | (uint8_t)(1u << (d0 & 7u))));

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C340 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp;

    push_word(m, r, 7u);                            /* 0x04C344 move.w #$7, -(a7) */
    push_word(m, r, 0x00DFu);                       /* 0x04C348 move.w #$df, -(a7) */
    push_word(m, r, 0u);                            /* 0x04C34C move.w #$0, -(a7) */
    push_word(m, r, 4u);                            /* 0x04C350 move.w #$4, -(a7) */
    push_long(m, r, 0x0004C35Au);                   /* 0x04C354 jsr $12d8ec.l (ROM data, not code) */
    r->pc = 0x0012D8ECu;
    return 0;
    /* 0x04C35A lea.l $8(a7), a7 ; 0x04C35E..0x04C36A push 5, 0xDF, 0, 4 ; 0x04C36E jsr $12da9c.l (ROM data) ; 0x04C374 lea.l $8(a7), a7 ; 0x04C378 rts */
}
