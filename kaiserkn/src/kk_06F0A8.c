/* ROM 0x06F0A8: name entry: step the letter of player state A1 (D0.b = 0 back, else forward) in the letter struct A0
 * (+4 = index, wraps at both ends) over the letter list 0x06F126 (first and second letter) or 0x06F145 (last). */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

int Kk_06F0A8(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[1] + 0x0002u));         /* 0x06F0A8 move.b $2(a1), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); /* 0x06F0AC andi.w #$ff, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0003u)); /* 0x06F0B0 subq.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1])); /* 0x06F0B2 neg.w d1 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];       /* 0x06F0B4 adda.w d1, a0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                           /* 0x06F0B6 move.w #$ffff, d1 */
    if ((uint8_t)r->d[0] == 0u) goto L_06F0C4;                      /* 0x06F0BA..0x06F0BC tst.b d0 ; beq.w $6f0c4 */
    r->d[1] = set_word(r->d[1], 0x0001u);                           /* 0x06F0C0 move.w #$1, d1 */
L_06F0C4:
    r->a[3] = 0x0006F126u;                                          /* 0x06F0C4 lea.l $6f126(pc), a3 */
    if (rd8(m, r->a[1] + 0x0002u) != 0u) goto L_06F0D2;             /* 0x06F0C8..0x06F0CC tst.b $2(a1) ; bne.b $6f0d2 */
    r->a[3] = 0x0006F145u;                                          /* 0x06F0CE lea.l $6f145(pc), a3 */
L_06F0D2:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);                 /* 0x06F0D2 move.w d1, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x06F0D4 moveq #$0, d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[0] + 0x0004u));         /* 0x06F0D6 move.b $4(a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); /* 0x06F0DA andi.w #$ff, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0])); /* 0x06F0DE add.w d0, d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_06F0F2;              /* 0x06F0E0 bmi.b $6f0f2 */
    if (rd8(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[1]) == 0u) goto L_06F118; /* 0x06F0E2..0x06F0E6 tst.b (a3, d1.w) ; beq.b $6f118 */
    wr8(m, r->a[0] + 0x0004u, (uint8_t)r->d[1]);                    /* 0x06F0E8 move.b d1, $4(a0) */
L_06F0EC:
    wr8(m, r->a[0], rd8(m, r->a[3] + (uint32_t)(int32_t)(int16_t)r->d[1])); /* 0x06F0EC move.b (a3, d1.w), (a0) */
    r->a[7] += 4u; return 0;                                        /* 0x06F0F0 rts */
L_06F0F2:
    wr8(m, r->a[0] + 0x0004u, 0x1Du);                               /* 0x06F0F2 move.b #$1d, $4(a0) */
    r->d[1] = set_byte(r->d[1], 0x1Du);                             /* 0x06F0F8 move.b #$1d, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); /* 0x06F0FC andi.w #$ff, d1 */
    if (rd8(m, r->a[1] + 0x0002u) != 0u) goto L_06F0EC;             /* 0x06F100..0x06F104 tst.b $2(a1) ; bne.b $6f0ec */
    wr8(m, r->a[0] + 0x0004u, 0x01u);                               /* 0x06F106 move.b #$1, $4(a0) */
    r->d[1] = set_byte(r->d[1], 0x01u);                             /* 0x06F10C move.b #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); goto L_06F0EC; /* 0x06F110 andi.w #$ff, d1 ; 0x06F114 bra.w $6f0ec */
L_06F118:
    wr8(m, r->a[0] + 0x0004u, 0x00u);                               /* 0x06F118 move.b #$0, $4(a0) */
    r->d[1] = set_word(r->d[1], 0x0000u); goto L_06F0EC;            /* 0x06F11E move.w #$0, d1 ; 0x06F122 bra.w $6f0ec */
}
