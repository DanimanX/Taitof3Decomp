/* ROM 0x06ED56: name-entry button: A0 = cursor {.., +2 letters left, +3 copy}, A1 = name buffer. Confirms the letter ('#' = rub out:
 * back one column) and puts 'A' or the end mark '/' in the next column. D0.b = 0 when the cursor is already on '/', else 0xFF. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

int Kk_06ED56(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[1];                                              /* 0x06ED56 movea.l a1, a2 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[0] + 0x0002u));         /* 0x06ED58 move.b $2(a0), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] & 0xFFu)); /* 0x06ED5C andi.b #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0003u)); /* 0x06ED60 subq.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x06ED62 neg.w d0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];       /* 0x06ED64 adda.w d0, a1 */
    r->d[0] = set_byte(r->d[0], 0x00u);                             /* 0x06ED66 move.b #$0, d0 */
    if (rd8(m, r->a[1]) == 0x2Fu) goto L_06EDE4;                    /* 0x06ED6A..0x06ED6E cmpi.b #$2f, (a1) ; beq.b $6ede4 */
    r->d[0] = set_byte(r->d[0], 0xFFu);                             /* 0x06ED70 move.b #$ff, d0 */
    if (rd8(m, r->a[1]) != 0x23u) goto L_06EDAA;                    /* 0x06ED74..0x06ED7A cmpi.b #$23, (a1) ; beq.b $6ed7c ; bra.b $6edaa */
    r->d[1] = set_byte(r->d[1], 0x03u);                             /* 0x06ED7C move.b #$3, d1 */
    wr8(m, r->a[0] + 0x0002u, (uint8_t)(rd8(m, r->a[0] + 0x0002u) + 0x01u)); /* 0x06ED80 addq.b #$1, $2(a0) */
    if ((int8_t)rd8(m, r->a[0] + 0x0002u) > (int8_t)0x03u) goto L_06EDE0; /* 0x06ED84..0x06ED8A cmpi.b #$3, $2(a0) ; bgt.b $6ede0 */
    wr8(m, r->a[1], 0x20u);                                         /* 0x06ED8C move.b #$20, (a1) */
    wr8(m, r->a[0] + 0x0003u, rd8(m, r->a[0] + 0x0002u));           /* 0x06ED90 move.b $2(a0), $3(a0) */
    r->a[1] -= 1u;                                                  /* 0x06ED96 subq.w #$1, a1 */
    if (rd8(m, r->a[1]) != 0x20u) goto L_06EDE4;                    /* 0x06ED98..0x06ED9C cmpi.b #$20, (a1) ; bne.b $6ede4 */
    wr8(m, r->a[1], 0x41u);                                         /* 0x06ED9E move.b #$41, (a1) */
    wr8(m, r->a[1] + 0x0004u, 0x00u); goto L_06EDE4;                /* 0x06EDA2 move.b #$0, $4(a1) ; 0x06EDA8 bra.b $6ede4 */
L_06EDAA:
    r->d[1] = set_byte(r->d[1], 0x00u);                             /* 0x06EDAA move.b #$0, d1 */
    wr8(m, r->a[0] + 0x0002u, (uint8_t)(rd8(m, r->a[0] + 0x0002u) - 0x01u)); /* 0x06EDAE subq.b #$1, $2(a0) */
    if ((int8_t)rd8(m, r->a[0] + 0x0002u) < 0) goto L_06EDE0;       /* 0x06EDB2 bmi.b $6ede0 */
    wr8(m, r->a[0] + 0x0003u, rd8(m, r->a[0] + 0x0002u));           /* 0x06EDB4 move.b $2(a0), $3(a0) */
    r->a[1] += 1u;                                                  /* 0x06EDBA addq.w #$1, a1 */
    if (rd8(m, r->a[0] + 0x0002u) != 0u) goto L_06EDCE;             /* 0x06EDBC..0x06EDC0 tst.b $2(a0) ; bne.b $6edce */
    wr8(m, r->a[1], 0x2Fu);                                         /* 0x06EDC2 move.b #$2f, (a1) */
    wr8(m, r->a[1] + 0x0004u, 0x01u); goto L_06EDE4;                /* 0x06EDC6 move.b #$1, $4(a1) ; 0x06EDCC bra.b $6ede4 */
L_06EDCE:
    if (rd8(m, r->a[1]) != 0x20u) goto L_06EDE4;                    /* 0x06EDCE..0x06EDD2 cmpi.b #$20, (a1) ; bne.b $6ede4 */
    wr8(m, r->a[1], 0x41u);                                         /* 0x06EDD4 move.b #$41, (a1) */
    wr8(m, r->a[1] + 0x0004u, 0x00u); goto L_06EDE4;                /* 0x06EDD8 move.b #$0, $4(a1) ; 0x06EDDE bra.b $6ede4 */
L_06EDE0:
    wr8(m, r->a[0] + 0x0002u, (uint8_t)r->d[1]);                    /* 0x06EDE0 move.b d1, $2(a0) */
L_06EDE4:
    r->a[7] += 4u; return 0;                                        /* 0x06EDE4 rts */
}
