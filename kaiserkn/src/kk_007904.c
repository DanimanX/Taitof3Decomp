/* ROM 0x007904: input ring matcher: look for the pattern A1 (A0 when the opponent is to the left, or by the facing bit from 0x007916) in the inputs at A2+0x70. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_007904(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x007916u: goto L_007916;          /* pattern by the facing side */
    default: break;
    }
    r->d[0] = rd32(m, rd32(m, r->a[2] + 0x6Cu) + 4u);                /* 0x007904 move.l ([$6c, a2], $4), d0 */
    if ((int32_t)r->d[0] > (int32_t)rd32(m, r->a[2] + 4u)) goto L_007920; /* 0x00790C cmp.l $4(a2), d0 ; 0x007910 bgt.b $7920 */
    r->a[1] = r->a[0];                                               /* 0x007912 movea.l a0, a1 */
    goto L_007920;                                                   /* 0x007914 bra.b $7920 */
L_007916:
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_007920;          /* 0x007916 btst.b #$0, $c(a2) ; 0x00791C beq.b $7920 */
    r->a[1] = r->a[0];                                               /* 0x00791E movea.l a0, a1 */
L_007920:
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x007920 move.w #$9, d0 */
    r->a[0] = rd32(m, r->a[2] + 0x70u);                              /* 0x007924 movea.l $70(a2), a0 */
L_007928:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0])));         /* 0x007928 move.b (a0), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x00792A not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x00792C andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_00793C;          /* 0x007930 cmp.b (a1), d1 ; 0x007932 beq.b $793c */
    r->a[0] += 1u;                                                   /* 0x007934 addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x007936 dbra d0, $7928 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_007928;
    r->pc = rd32(m, r->a[7]);                                        /* 0x00793A rts */
    r->a[7] += 4u;
    return 0;
L_00793C:
    r->a[0] += 1u;                                                   /* 0x00793C addq.w #$1, a0 */
    r->a[1] += 1u;                                                   /* 0x00793E addq.w #$1, a1 */
    r->d[0] = 9u;                                                    /* 0x007940 moveq #$9, d0 */
L_007942:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0])));         /* 0x007942 move.b (a0), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x007944 not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x007946 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == rd8(m, r->a[1])) goto L_007956;          /* 0x00794A cmp.b (a1), d1 ; 0x00794C beq.b $7956 */
    r->a[0] += 1u;                                                   /* 0x00794E addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x007950 dbra d0, $7942 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_007942;
    r->pc = rd32(m, r->a[7]);                                        /* 0x007954 rts */
    r->a[7] += 4u;
    return 0;
L_007956:
    r->a[0] += 1u;                                                   /* 0x007956 addq.w #$1, a0 */
    r->a[1] += 1u;                                                   /* 0x007958 addq.w #$1, a1 */
    r->d[0] = 9u;                                                    /* 0x00795A moveq #$9, d0 */
    if ((int8_t)rd8(m, r->a[1]) >= 0) goto L_007942;                 /* 0x00795C tst.b (a1) ; 0x00795E bpl.b $7942 */
    r->a[0] += 0xAu;                                                 /* 0x007960 adda.w #$a, a0 */
    r->a[1] += 1u;                                                   /* 0x007964 addq.w #$1, a1 */
    r->d[0] = 0u;                                                    /* 0x007966 moveq #$0, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[1])));         /* 0x007968 move.b (a1)+, d0 */
    r->a[1] += 1u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xBu));         /* 0x00796A subi.w #$b, d0 */
L_00796E:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[0])));         /* 0x00796E move.b (a0), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x007970 not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x007972 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] != rd8(m, r->a[1])) goto L_007984;          /* 0x007976 cmp.b (a1), d1 ; 0x007978 bne.b $7984 */
    r->a[0] += 1u;                                                   /* 0x00797A addq.w #$1, a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x00797C dbra d0, $796e */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_00796E;
    r->d[0] = 0u;                                                    /* 0x007980 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007982 rts */
    r->a[7] += 4u;
    return 0;
L_007984:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x007984 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007986 rts */
    r->a[7] += 4u;
    return 0;
}
