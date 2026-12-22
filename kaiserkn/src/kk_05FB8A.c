/* ROM 0x05FB8A: step and draw the animated sprite of slot (D0>>16)&0xFF (table 0x05F884); D1.b = last frame to reach
 * (negative = free running), D0 < 0 = hold the last frame, offset by A5+0x677E / A5+0x6782. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

int Kk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x67C2u) == 0x44u) goto L_05FC46;               /* 0x05FB8A..0x05FB90 cmpi.b #$44, $67c2(a5) ; beq.w $5fc46 */
    push_long(m, r, r->a[4]);                                       /* 0x05FB94 movem.l d0-d7/a0-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[2] = r->d[0];                                              /* 0x05FB98 move.l d0, d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                    /* 0x05FB9A swap d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] & 0x00FFu)); /* 0x05FB9C andi.w #$ff, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x05FBA0 add.w d2, d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2])); /* 0x05FBA2 add.w d2, d2 */
    r->a[0] = 0x0005F884u;                                          /* 0x05FBA4 lea.l $5f884(pc), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[2];       /* 0x05FBA8 adda.w d2, a0 */
    r->a[0] = rd32(m, r->a[0]);                                     /* 0x05FBAA movea.l (a0), a0 */
    wr8(m, r->a[0] + 0x000Eu, (uint8_t)r->d[1]);                    /* 0x05FBAC move.b d1, $e(a0) */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0x0004u));        /* 0x05FBB0 move.w $4(a0), d1 */
    r->a[1] = rd32(m, r->a[0]);                                     /* 0x05FBB4 movea.l (a0), a1 */
    if ((int16_t)(uint16_t)r->d[1] >= (int16_t)rd16(m, r->a[1])) goto L_05FBC0; /* 0x05FBB6..0x05FBB8 cmp.w (a1), d1 ; bge.w $5fbc0 */
    goto L_05FC10;                                                  /* 0x05FBBC bra.w $5fc10 */
L_05FBC0:
    if ((int8_t)rd8(m, r->a[0] + 0x000Eu) < 0) goto L_05FBD6;       /* 0x05FBC0..0x05FBC4 tst.b $e(a0) ; bmi.w $5fbd6 */
    r->d[1] = 0x00000000u;                                          /* 0x05FBC8 moveq #$0, d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[0] + 0x000Fu));         /* 0x05FBCA move.b $f(a0), d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[0] + 0x000Eu)) goto L_05FC10; /* 0x05FBCE..0x05FBD2 cmp.b $e(a0), d1 ; beq.w $5fc10 */
L_05FBD6:
    wr32(m, r->a[0] + 0x0006u, rd32(m, r->a[0] + 0x0006u) + 0x00000002u); /* 0x05FBD6 addq.l #$2, $6(a0) */
    wr8(m, r->a[0] + 0x000Fu, (uint8_t)(rd8(m, r->a[0] + 0x000Fu) + 0x01u)); /* 0x05FBDA addq.b #$1, $f(a0) */
    r->a[2] = rd32(m, r->a[0] + 0x0006u);                           /* 0x05FBDE movea.l $6(a0), a2 */
    if ((int16_t)rd16(m, r->a[2]) >= 0) goto L_05FC0A;              /* 0x05FBE2..0x05FBE4 tst.w (a2) ; bpl.w $5fc0a */
    if ((int32_t)r->d[0] >= 0) goto L_05FBFA;                       /* 0x05FBE8..0x05FBEA tst.l d0 ; bpl.w $5fbfa */
    wr32(m, r->a[0] + 0x0006u, rd32(m, r->a[0] + 0x0006u) - 0x00000002u); /* 0x05FBEE subq.l #$2, $6(a0) */
    wr8(m, r->a[0] + 0x000Fu, (uint8_t)(rd8(m, r->a[0] + 0x000Fu) - 0x01u)); /* 0x05FBF2 subq.b #$1, $f(a0) */
    goto L_05FC0A;                                                  /* 0x05FBF6 bra.w $5fc0a */
L_05FBFA:
    wr32(m, r->a[0] + 0x0006u, rd32(m, r->a[0] + 0x000Au));         /* 0x05FBFA move.l $a(a0), $6(a0) */
    wr8(m, r->a[0] + 0x000Fu, 0x00u);                               /* 0x05FC00 move.b #$0, $f(a0) */
    goto L_05FC0A;                                                  /* 0x05FC06 bra.w $5fc0a */
L_05FC0A:
    wr16(m, r->a[0] + 0x0004u, 0x0000u);                            /* 0x05FC0A move.w #$0, $4(a0) */
L_05FC10:
    r->a[2] = rd32(m, r->a[0] + 0x0006u);                           /* 0x05FC10 movea.l $6(a0), a2 */
    if (rd16(m, r->a[2]) == 0u) goto L_05FC3E;                      /* 0x05FC14..0x05FC16 tst.w (a2) ; beq.w $5fc3e */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2]));                  /* 0x05FC1A move.w (a2), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[1] + 0x0002u));        /* 0x05FC1C move.w $2(a1), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + 0x0004u));        /* 0x05FC20 move.w $4(a1), d3 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 + 0x677Eu))); /* 0x05FC24 add.w $677e(a5), d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 + 0x6782u))); /* 0x05FC28 add.w $6782(a5), d3 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[1] + 0x0006u));        /* 0x05FC2C move.w $6(a1), d5 */
    push_long(m, r, r->a[0]);                                       /* 0x05FC30 movem.l a0, -(a7) */
    if (call(m, r, 0x0005FC3Au, Kk_003E3C) < 0) return -1;          /* 0x05FC34 jsr $3e3c.l */
    pop_long(m, r, &r->a[0]);                                       /* 0x05FC3A movem.l (a7)+, a0 */
L_05FC3E:
    wr16(m, r->a[0] + 0x0004u, (uint16_t)(rd16(m, r->a[0] + 0x0004u) + 0x0001u)); /* 0x05FC3E addq.w #$1, $4(a0) */
    pop_long(m, r, &r->d[0]);                                       /* 0x05FC42 movem.l (a7)+, d0-d7/a0-a4 */
    pop_long(m, r, &r->d[1]);
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->d[4]);
    pop_long(m, r, &r->d[5]);
    pop_long(m, r, &r->d[6]);
    pop_long(m, r, &r->d[7]);
    pop_long(m, r, &r->a[0]);
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    pop_long(m, r, &r->a[3]);
    pop_long(m, r, &r->a[4]);
L_05FC46:
    r->a[7] += 4u; return 0;                                        /* 0x05FC46 rts */
}
