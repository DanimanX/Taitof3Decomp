/* ROM 0x007A58: throw test of A2 on its opponent: D0 = -1 not possible, else both face each other, their sounds and tasks stop and A1 = the offset table of the throw D0. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_007A58(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x007AFEu: goto L_007AFE;          /* forced side */
    default: break;
    }
    r->a[3] = rd32(m, r->a[2] + 0x6Cu);                              /* 0x007A58 movea.l $6c(a2), a3 */
    if ((rd8(m, r->a[3]) & 0x80u) != 0u) goto L_007A54;              /* 0x007A5C btst.b #$7, $0(a3) ; 0x007A62 bne.b $7a54 */
    if ((rd8(m, r->a[3]) & 0x10u) == 0u) goto L_007A72;              /* 0x007A64 btst.b #$4, $0(a3) ; 0x007A6A beq.b $7a72 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_007A54;               /* 0x007A6C tst.w $1a(a3) ; 0x007A70 bne.b $7a54 */
L_007A72:
    if ((uint16_t)r->d[1] == 3u) goto L_007A80;                      /* 0x007A72 cmpi.w #$3, d1 ; 0x007A76 beq.b $7a80 */
    if ((rd8(m, r->a[3] + 1u) & 4u) != 0u) goto L_007A54;            /* 0x007A78 btst.b #$2, $1(a3) ; 0x007A7E bne.b $7a54 */
L_007A80:
    if ((rd8(m, r->a[3]) & 4u) != 0u) goto L_007A54;                 /* 0x007A80 btst.b #$2, $0(a3) ; 0x007A86 bne.b $7a54 */
    if (rd16(m, r->a[3] + 0xA6u) != 0u) goto L_007A54;               /* 0x007A88 tst.w $a6(a3) ; 0x007A8C bne.b $7a54 */
    if ((uint16_t)r->d[1] != 0u) goto L_007AC8;                      /* 0x007A8E tst.w d1 ; 0x007A90 bne.b $7ac8 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[2] + 0x67u))); /* 0x007A92 move.b $67(a2), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x007A96 not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x007A98 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == 4u) goto L_007AB8;                       /* 0x007A9C cmpi.b #$4, d1 ; 0x007AA0 beq.b $7ab8 */
    if ((uint8_t)r->d[1] != 8u) goto L_007A54;                       /* 0x007AA2 cmpi.b #$8, d1 ; 0x007AA6 bne.b $7a54 */
    wr8(m, r->a[2] + 0xCu, rd8(m, r->a[2] + 0xCu) | 0x01u);          /* 0x007AA8 bset.b #$0, $c(a2) */
    wr8(m, r->a[3] + 0x84u, rd8(m, r->a[3] + 0x84u) & 0xFEu);        /* 0x007AAE bclr.b #$0, $84(a3) */
    goto L_007B4A;                                                   /* 0x007AB4 bra.w $7b4a */
L_007AB8:
    wr8(m, r->a[2] + 0xCu, rd8(m, r->a[2] + 0xCu) & 0xFEu);          /* 0x007AB8 bclr.b #$0, $c(a2) */
    wr8(m, r->a[3] + 0x84u, rd8(m, r->a[3] + 0x84u) | 0x01u);        /* 0x007ABE bset.b #$0, $84(a3) */
    goto L_007B4A;                                                   /* 0x007AC4 bra.w $7b4a */
L_007AC8:
    if ((int16_t)r->d[1] >= 2) goto L_007AE6;                        /* 0x007AC8 cmpi.w #$2, d1 ; 0x007ACC bge.b $7ae6 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[2] + 0x67u))); /* 0x007ACE move.b $67(a2), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)~r->d[1]);                  /* 0x007AD2 not.b d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] & 0xFu));          /* 0x007AD4 andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == 4u) goto L_007AE6;                       /* 0x007AD8 cmpi.b #$4, d1 ; 0x007ADC beq.b $7ae6 */
    if ((uint8_t)r->d[1] != 8u) goto L_007A54;                       /* 0x007ADE cmpi.b #$8, d1 ; 0x007AE2 bne.w $7a54 */
L_007AE6:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 4u));              /* 0x007AE6 move.w $4(a2), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - rd16(m, r->a[3] + 4u))); /* 0x007AEA sub.w $4(a3), d2 */
    if ((int16_t)r->d[2] < 0) goto L_007AB8;                         /* 0x007AEE bmi.b $7ab8 */
    wr8(m, r->a[2] + 0xCu, rd8(m, r->a[2] + 0xCu) | 0x01u);          /* 0x007AF0 bset.b #$0, $c(a2) */
    wr8(m, r->a[3] + 0x84u, rd8(m, r->a[3] + 0x84u) & 0xFEu);        /* 0x007AF6 bclr.b #$0, $84(a3) */
    goto L_007B4A;                                                   /* 0x007AFC bra.b $7b4a */
L_007AFE:
    wr8(m, r->a[2] + 0xCu, rd8(m, r->a[2] + 0xCu) & 0xFEu);          /* 0x007AFE bclr.b #$0, $c(a2) */
    wr8(m, r->a[3] + 0x84u, rd8(m, r->a[3] + 0x84u) | 0x01u);        /* 0x007B04 bset.b #$0, $84(a3) */
    goto L_007B4A;                                                   /* 0x007B0A bra.b $7b4a */
L_007B4A:
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                       /* 0x007B4A move.w $14(a3), -(a7) */
    CALL(Kk_000B98, 0x000B98u, 0x007B52u);                           /* 0x007B4E jsr $b98.w */
    r->a[7] += 2u;                                                   /* 0x007B52 addq.l #$2, a7 */
    push_word(m, r, 0x10u);                                          /* 0x007B54 move.w #$10, -(a7) */
    CALL(Kk_000B56, 0x000B56u, 0x007B5Cu);                           /* 0x007B58 jsr $b56.w */
    r->a[7] += 2u;                                                   /* 0x007B5C addq.l #$2, a7 */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) & 0xEFu);              /* 0x007B5E bclr.b #$4, $2(a2) */
    wr16(m, r->a[3] + 0x12u, 0x10u);                                 /* 0x007B64 move.w #$10, $12(a3) */
    if (rd16(m, r->a[3] + 0x14u) == 6u) goto L_007B76;               /* 0x007B6A cmpi.w #$6, $14(a3) ; 0x007B70 beq.b $7b76 */
    wr16(m, r->a[3] + 0x12u, rd16(m, r->a[3] + 0x12u) + 2u);         /* 0x007B72 addq.w #$2, $12(a3) */
L_007B76:
    r->a[1] = 0x08B250u;                                             /* 0x007B76 lea.l $8b250.l, a1 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x007B7C movea.l (a1, d0.w * 4), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));           /* 0x007B80 move.w $56(a3), d0 */
    r->a[1] = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x007B84 movea.l (a1, d0.w * 4), a1 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007B88 rts */
    r->a[7] += 4u;
    return 0;
L_007A54:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x007A54 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007A56 rts */
    r->a[7] += 4u;
    return 0;
}
