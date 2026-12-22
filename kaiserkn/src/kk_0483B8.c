/* ROM 0x0483B8: a stage limit breaks: sound 0x1EB and new left (A5+0x6156) or right (A5+0x6158) limit from the next barrier of the list A5+0x6178 */
#include "kk_auto.h"

/* ROM 0x096D0A: sound command (word in the stack), only when the sound is on: 0x096D1A */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) < 0) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
    if ((rd8(m, a5 + 0x3156u) & 0x40u) != 0u) { const uint32_t ret = rd32(m, r->a[7]); if (Kk_096D1A(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x096D10..0x096D16 btst.b #$6, $3156(a5) ; bne.b $96d1a */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x096D18 rts  */
    return 0;
}

int Kk_0483B8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_word(m, r, 0x01EBu);                                          /* 0x0483B8 move.w #$1eb, -(a7) */
    push_long(m, r, 0x000483C2u);                                      /* 0x0483BC jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) return -1;
    r->a[7] += 2u;                                                     /* 0x0483C2 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x0483C4 move.w (a4), d0 */
    if ((uint16_t)r->d[0] == rd16(m, a5 + 0x6156u)) goto L_0483E6;     /* 0x0483C6..0x0483CA cmp.w $6156(a5), d0 ; beq.b $483e6 */
    wr16(m, a5 + 0x618Cu, (uint16_t)(rd16(m, a5 + 0x618Cu) + 0x0001u)); /* 0x0483CC addq.w #$1, $618c(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x618Cu));                /* 0x0483D0 move.w $618c(a5), d0 */
    r->a[0] = rd32(m, a5 + 0x6178u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x0483D4 movea.l $6178(a5, d0.w * 4), a0 */
    wr16(m, a5 + 0x6158u, rd16(m, rd32(m, r->a[0] - 0x8u) + 0x2u));    /* 0x0483DA move.w ([$fff8, a0], $2), $6158(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483E4 rts  */
    return 0;
L_0483E6:
    wr16(m, a5 + 0x618Au, (uint16_t)(rd16(m, a5 + 0x618Au) - 0x0001u)); /* 0x0483E6 subq.w #$1, $618a(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x618Au));                /* 0x0483EA move.w $618a(a5), d0 */
    r->a[0] = rd32(m, a5 + 0x6178u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x0483EE movea.l $6178(a5, d0.w * 4), a0 */
    wr16(m, a5 + 0x6156u, rd16(m, rd32(m, r->a[0] - 0x8u) + 0x0u));    /* 0x0483F4 move.w ([$fff8, a0]), $6156(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0483FC rts  */
    return 0;
}
