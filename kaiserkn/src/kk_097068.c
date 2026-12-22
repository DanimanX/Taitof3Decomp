/* ROM 0x097068: queue the sound command 7 (sound number, two values, 0) for the voice of the sound in the stack, if that voice is on */
#include "kk_auto.h"

/* ROM 0x096C5C: copy the command at A5+0x76A2 (length byte first) to the sound ring A1+D1.w, 0x400 bytes long */
static int sKk_096C5C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    r->a[2] = a5 + 0x76A2u;                                            /* 0x096C5C lea.l $76a2(a5), a2 */
    r->d[0] = 0u;                                                      /* 0x096C60 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2]);               /* 0x096C62 move.b (a2)+, d0 */
    r->a[2] += 1u;
    wr8(m, r->a[1] + 0x00000000u + (uint32_t)(int32_t)(int16_t)r->d[1], (uint8_t)r->d[0]); /* 0x096C64 move.b d0, (a1, d1.w) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x096C68 subq.w #$1, d0 */
    goto L_096C70;                                                     /* 0x096C6A bra.b $96c70 */
L_096C6C:
    wr8(m, r->a[1] + 0x00000000u + (uint32_t)(int32_t)(int16_t)r->d[1], rd8(m, r->a[2])); /* 0x096C6C move.b (a2)+, (a1, d1.w) */
    r->a[2] += 1u;
L_096C70:
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x0001u)); /* 0x096C70 addq.w #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x03FFu)); /* 0x096C72 andi.w #$3ff, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x096C76 dbra d0, $96c6c */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_096C6C;
    r->a[7] += 4u;                                                     /* 0x096C7A rts  */
    return 0;
}

int Kk_097068(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->a[2]);                                          /* 0x097068 movem.l d0-d1/a0-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x18u));             /* 0x09706C move.w $18(a7), d0 */
    r->a[0] = rd32(m, a5 + 0x761Cu);                                   /* 0x097070 movea.l $761c(a5), a0 */
    r->a[0] = rd32(m, r->a[0] + 0x00000000u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x097074 movea.l (a0, d0.w * 4), a0 */
    r->a[0] += 1u;                                                     /* 0x097078 adda.w #$1, a0 */
    r->d[0] = 0u;                                                      /* 0x09707C moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x09707E move.b (a0), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x007Fu)); /* 0x097080 andi.w #$7f, d0 */
    r->a[1] = a5 + 0x7622u;                                            /* 0x097084 lea.l $7622(a5), a1 */
    if (rd8(m, r->a[1] + 0x00000000u + (uint32_t)(int32_t)(int16_t)r->d[0]) == 0u) goto L_0970D6; /* 0x097088..0x09708C tst.b (a1, d0.w) ; beq.b $970d6 */
    r->a[1] = 0x00C00000u;                                             /* 0x09708E lea.l $c00000.l, a1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + 0x480u));            /* 0x097094 move.w $480(a1), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 1));   /* 0x097098 lsr.w #$1, d1 */
    if ((int8_t)rd8(m, r->a[7] + 0x1Du) >= 0) goto L_0970A6;           /* 0x09709A..0x09709E tst.b $1d(a7) ; bpl.b $970a6 */
    wr8(m, r->a[7] + 0x1Du, rd8(m, r->a[0] + 0x1u));                   /* 0x0970A0 move.b $1(a0), $1d(a7) */
L_0970A6:
    if ((int8_t)rd8(m, r->a[7] + 0x1Fu) >= 0) goto L_0970B2;           /* 0x0970A6..0x0970AA tst.b $1f(a7) ; bpl.b $970b2 */
    wr8(m, r->a[7] + 0x1Fu, rd8(m, r->a[0] + 0x1u));                   /* 0x0970AC move.b $1(a0), $1f(a7) */
L_0970B2:
    r->a[2] = a5 + 0x76A2u;                                            /* 0x0970B2 lea.l $76a2(a5), a2 */
    wr16(m, r->a[2], 0x0789u);                                         /* 0x0970B6 move.w #$789, (a2)+ */
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));                                  /* 0x0970BA move.b (a0), (a2)+ */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[7] + 0x1Du));                          /* 0x0970BC move.b $1d(a7), (a2)+ */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[7] + 0x1Fu));                          /* 0x0970C0 move.b $1f(a7), (a2)+ */
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, r->a[7] + 0x1Bu));                          /* 0x0970C4 move.b $1b(a7), (a2)+ */
    r->a[2] += 1u;
    wr8(m, r->a[2], 0x00u);                                            /* 0x0970C8 move.b #$0, (a2)+ */
    r->a[2] += 1u;
    push_long(m, r, 0x000970D0u);                                      /* 0x0970CC bsr.w $96c5c */
    if (sKk_096C5C(m, r) < 0) return -1;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x0970D0 add.w d1, d1 */
    wr16(m, r->a[1] + 0x480u, (uint16_t)r->d[1]);                      /* 0x0970D2 move.w d1, $480(a1) */
L_0970D6:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0970D6 movem.l (a7)+, d0-d1/a0-a2 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                                     /* 0x0970DA rts  */
    return 0;
}

