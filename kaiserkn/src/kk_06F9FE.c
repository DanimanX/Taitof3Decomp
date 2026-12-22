/* ROM 0x06F9FE: ranking screen: draw the row of rank D7 (table A5+0x6AAC, 8 bytes each) at its place in the scrolling layer:
 * rank, name and score (region 1) or rank, name, wins and defeats (other regions). */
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

/* ROM 0x048114: write the bytes of the string at A1 as tiles (D0 high word = attribute) at A0, right to left. */
static int sKk_048114(const f3mem_t *m, f3regs_t *r)
{
    goto L_048114;
L_048112:
    if (call(m, r, 0x00048114u, Kk_04811C) < 0) return -1;          /* 0x048112 bsr.b $4811c */
L_048114:
    r->d[0] = set_word(r->d[0], 0u);                                /* 0x048114 clr.w d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[1])); r->a[1] += 1u;    /* 0x048116 move.b (a1)+, d0 */
    if ((uint8_t)r->d[0] != 0u) goto L_048112;                      /* 0x048118 bne.b $48112 */
    r->a[7] += 4u; return 0;                                        /* 0x04811A rts */
}

/* ROM 0x04813E: draw the string at A1 with 0x048146. */
static int sKk_04813E(const f3mem_t *m, f3regs_t *r)
{
    goto L_04813E;
L_04813C:
    if (call(m, r, 0x0004813Eu, Kk_048146) < 0) return -1;          /* 0x04813C bsr.b $48146 */
L_04813E:
    r->d[0] = set_word(r->d[0], 0u);                                /* 0x04813E clr.w d0 */
    r->d[0] = set_byte(r->d[0], rd8(m, r->a[1])); r->a[1] += 1u;    /* 0x048140 move.b (a1)+, d0 */
    if ((uint8_t)r->d[0] != 0u) goto L_04813C;                      /* 0x048142 bne.b $4813c */
    r->a[7] += 4u; return 0;                                        /* 0x048144 rts */
}

/* DATA 0x06FA56-0x06FA61: the strings "WIN" and "DEFEAT" (after the rts at 0x06FA54), read through lea at 0x06FA9E and 0x06FADA. */
int Kk_06F9FE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06FA1Cu: goto L_06FA1C;
    default: goto L_06F9FE;
    }

L_06F9FE:
    push_long(m, r, r->a[2]);                                       /* 0x06F9FE movem.l d4/a2, -(a7) */
    push_long(m, r, r->d[4]);
    r->a[2] = 0x00615F80u;                                          /* 0x06FA02 lea.l $615f80.l, a2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                 /* 0x06FA08 move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x06FA0A andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 8)); /* 0x06FA0E lsl.w #$8, d0 */
    r->a[2] -= (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];       /* 0x06FA10 suba.w d0, a2 */
    /* ROM word 0x1FFFFE is the region (3 in this set): the block for 1 is verified by injecting at 0x06FA1C */
    if (rd16(m, 0x001FFFFEu) != 0x0001u) goto L_06FA62;             /* 0x06FA12..0x06FA1A cmpi.w #$1, $1ffffe.l ; bne.b $6fa62 */
L_06FA1C:
    r->a[0] = r->a[2] + 0x0054u;                                    /* 0x06FA1C lea.l $54(a2), a0 */
    if (call(m, r, 0x0006FA24u, Kk_06FB04) < 0) return -1;          /* 0x06FA20 jsr $6fb04(pc) */
    if (call(m, r, 0x0006FA28u, Kk_06FB16) < 0) return -1;          /* 0x06FA24 jsr $6fb16(pc) */
    r->a[0] = r->a[2] + 0x003Cu;                                    /* 0x06FA28 lea.l $3c(a2), a0 */
    r->a[1] = a5 + 0x6AACu + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u; /* 0x06FA2C lea.l $6aac(a5, d7.w * 8), a1 ; 0x06FA32 nop */
    if (call(m, r, 0x0006FA3Au, sKk_04813E) < 0) return -1;         /* 0x06FA34 jsr $4813e.l */
    r->d[0] = set_word(r->d[0], 0xC500u);                           /* 0x06FA3A move.w #$c500, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06FA3E swap d0 */
    r->a[0] = r->a[2] + 0x0024u;                                    /* 0x06FA40 lea.l $24(a2), a0 */
    r->d[2] = rd32(m, a5 + 0x6AB0u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u); /* 0x06FA44 move.l $6ab0(a5, d7.w * 8), d2 ; 0x06FA4A nop */
    if (call(m, r, 0x0006FA50u, Kk_06FBA8) < 0) return -1;          /* 0x06FA4C jsr $6fba8(pc) */
    pop_long(m, r, &r->d[4]);                                       /* 0x06FA50 movem.l (a7)+, d4/a2 */
    pop_long(m, r, &r->a[2]);
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06FA54 rts */
L_06FA62:
    r->a[0] = r->a[2] + 0x0054u;                                    /* 0x06FA62 lea.l $54(a2), a0 */
    if (call(m, r, 0x0006FA6Au, Kk_06FB04) < 0) return -1;          /* 0x06FA66 jsr $6fb04(pc) */
    if (call(m, r, 0x0006FA6Eu, Kk_06FB16) < 0) return -1;          /* 0x06FA6A jsr $6fb16(pc) */
    r->a[0] = r->a[2] + 0x0040u;                                    /* 0x06FA6E lea.l $40(a2), a0 */
    r->a[1] = a5 + 0x6AACu + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u; /* 0x06FA72 lea.l $6aac(a5, d7.w * 8), a1 ; 0x06FA78 nop */
    if (call(m, r, 0x0006FA80u, sKk_04813E) < 0) return -1;         /* 0x06FA7A jsr $4813e.l */
    r->d[0] = set_word(r->d[0], 0xC500u);                           /* 0x06FA80 move.w #$c500, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06FA84 swap d0 */
    r->a[0] = r->a[2] + 0x0028u;                                    /* 0x06FA86 lea.l $28(a2), a0 */
    r->d[2] = 0x00000000u;                                          /* 0x06FA8A moveq #$0, d2 */
    r->d[2] = set_byte(r->d[2], rd8(m, a5 + 0x6AB0u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u)); /* 0x06FA8C move.b $6ab0(a5, d7.w * 8), d2 ; 0x06FA92 nop */
    if (call(m, r, 0x0006FA98u, Kk_06FB74) < 0) return -1;          /* 0x06FA94 jsr $6fb74(pc) */
    r->d[0] = set_word(r->d[0], 0xC4C0u);                           /* 0x06FA98 move.w #$c4c0, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06FA9C swap d0 */
    r->a[1] = 0x0006FA56u;                                          /* 0x06FA9E lea.l $6fa56(pc), a1 */
    if (call(m, r, 0x0006FAA8u, sKk_048114) < 0) return -1;         /* 0x06FAA2 jsr $48114.l */
    if ((uint16_t)r->d[2] == 0x0001u) goto L_06FABA;                /* 0x06FAA8..0x06FAAC cmpi.w #$1, d2 ; beq.w $6faba */
    r->d[0] = set_word(r->d[0], 0x0053u);                           /* 0x06FAB0 move.w #$53, d0 */
    if (call(m, r, 0x0006FABAu, Kk_04811C) < 0) return -1;          /* 0x06FAB4 jsr $4811c.l */
L_06FABA:
    r->d[0] = set_word(r->d[0], 0xC500u);                           /* 0x06FABA move.w #$c500, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06FABE swap d0 */
    r->a[0] = r->a[2] - 0x0058u;                                    /* 0x06FAC0 lea.l -$58(a2), a0 */
    r->d[2] = 0x00000000u;                                          /* 0x06FAC4 moveq #$0, d2 */
    r->d[2] = set_byte(r->d[2], rd8(m, a5 + 0x6AB1u + (uint32_t)(int32_t)(int16_t)r->d[7] * 8u)); /* 0x06FAC6 move.b $6ab1(a5, d7.w * 8), d2 ; 0x06FACC nop */
    r->d[2] = set_byte(r->d[2], (uint8_t)~(uint8_t)r->d[2]);        /* 0x06FACE not.b d2 */
    if (call(m, r, 0x0006FAD4u, Kk_06FB74) < 0) return -1;          /* 0x06FAD0 jsr $6fb74(pc) */
    r->d[0] = set_word(r->d[0], 0xC4C2u);                           /* 0x06FAD4 move.w #$c4c2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06FAD8 swap d0 */
    r->a[1] = 0x0006FA5Au;                                          /* 0x06FADA lea.l $6fa5a(pc), a1 */
    if (call(m, r, 0x0006FAE4u, sKk_048114) < 0) return -1;         /* 0x06FADE jsr $48114.l */
    if ((uint16_t)r->d[2] == 0x0001u) goto L_06FAF6;                /* 0x06FAE4..0x06FAE8 cmpi.w #$1, d2 ; beq.w $6faf6 */
    r->d[0] = set_word(r->d[0], 0x0053u);                           /* 0x06FAEC move.w #$53, d0 */
    if (call(m, r, 0x0006FAF6u, Kk_04811C) < 0) return -1;          /* 0x06FAF0 jsr $4811c.l */
L_06FAF6:
    pop_long(m, r, &r->d[4]);                                       /* 0x06FAF6 movem.l (a7)+, d4/a2 */
    pop_long(m, r, &r->a[2]);
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x06FAFA rts */
}
