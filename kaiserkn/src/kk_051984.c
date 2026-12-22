/* ROM 0x051984: print the text A0 at the cursor (A5+0x630C, 0x630E) with the attribute A5+0x6312, one letter every A5+0x6310 frames, or clear A5+0x6314 cells when it is not negative (yields) */
#include "kk_auto.h"

int Kk_051984(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00051984u: goto L_051984;
    case 0x000519D6u: goto L_0519D6;
    case 0x000519FCu: goto L_0519FC;
    default: goto L_051984;
    }

L_051984:
    push_long(m, r, r->a[1]);                                          /* 0x051984 movem.l d0-d1/a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    wr8(m, a5 + 0x6313u, 0xFFu);                                       /* 0x051988 move.b #$ff, $6313(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x630Cu));                /* 0x05198E move.w $630c(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x630Eu));                /* 0x051992 move.w $630e(a5), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 1));   /* 0x051996 lsl.w #$1, d0 */
    r->d[1] = (uint32_t)((int32_t)128 * (int32_t)(int16_t)r->d[1]);    /* 0x051998 muls.w #$80, d1 */
    r->a[1] = 0x0061CECEu;                                             /* 0x05199C movea.l #$61cece, a1 */
    r->a[1] -= (uint32_t)(int32_t)(int16_t)r->d[0];                    /* 0x0519A2 suba.w d0, a1 */
    r->a[1] -= (uint32_t)(int32_t)(int16_t)r->d[1];                    /* 0x0519A4 suba.w d1, a1 */
    if ((int16_t)rd16(m, a5 + 0x6314u) >= 0) goto L_0519E8;            /* 0x0519A6..0x0519AA tst.w $6314(a5) ; bpl.w $519e8 */
    r->d[0] = 0u;                                                      /* 0x0519AE moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x6312u);          /* 0x0519B0 move.b $6312(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x7Eu); /* 0x0519B4 andi.b #$7e, d0 */
    r->d[0] = (uint32_t)(r->d[0] | 0x80u);                             /* 0x0519B8 bset.b #$7, d0 */
    r->d[0] = (uint32_t)(r->d[0] | 0x1u);                              /* 0x0519BC bset.b #$0, d0 */
L_0519C0:
    wr8(m, r->a[1], (uint8_t)r->d[0]);                                 /* 0x0519C0 move.b d0, (a1) */
    wr8(m, r->a[1] + 0x1u, rd8(m, r->a[0]));                           /* 0x0519C2 move.b (a0)+, $1(a1) */
    r->a[0] += 1u;
    if (rd8(m, r->a[0]) == 0u) goto L_0519DC;                          /* 0x0519C6..0x0519C8 tst.b (a0) ; beq.w $519dc */
    r->a[1] += 0xFFFFFFFEu;                                            /* 0x0519CC adda.w #$fffe, a1 */
    push_long(m, r, 0x000519D6u);                                      /* 0x0519D0 jsr $51a14.l */
    if (Kk_051A14(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0519D6:
    goto L_0519C0;                                                     /* 0x0519D6 jmp $519c0.l */
L_0519DC:
    wr8(m, a5 + 0x6313u, 0xFFu);                                       /* 0x0519DC move.b #$ff, $6313(a5) */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0519E2 movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0519E6 rts  */
    return 0;
L_0519E8:
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6314u));                /* 0x0519E8 move.w $6314(a5), d0 */
L_0519EC:
    if ((uint16_t)r->d[0] == 0u) goto L_051A08;                        /* 0x0519EC..0x0519EE tst.w d0 ; beq.w $51a08 */
    wr16(m, r->a[1], 0x0000u);                                         /* 0x0519F2 move.w #$0, (a1) */
    push_long(m, r, 0x000519FCu);                                      /* 0x0519F6 jsr $51a14.l */
    if (Kk_051A14(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0519FC:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x0519FC subq.w #$1, d0 */
    r->a[1] += 0xFFFFFFFEu;                                            /* 0x0519FE adda.w #$fffe, a1 */
    goto L_0519EC;                                                     /* 0x051A02 jmp $519ec.l */
L_051A08:
    wr16(m, a5 + 0x6314u, 0xFFFFu);                                    /* 0x051A08 move.w #$ffff, $6314(a5) */
    goto L_0519DC;                                                     /* 0x051A0E jmp $519dc.l */
}
