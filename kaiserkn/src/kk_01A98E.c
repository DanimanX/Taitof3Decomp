/* ROM 0x01A98E: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01A98E (move 20), 0x01A9C0 (move 21). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_01A98E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01A9C0u: goto L_01A9C0;
    default: goto L_01A98E;
    }
L_01A98E:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A69Eu; return 0; }      /* 0x01A98E..0x01A990 tst.b (a2) ; bpl.w $1a69e */
    if (play_sound(m, r, 0xAFu, 0x01A9A2u) < 0) return -1;             /* 0x01A994..0x01A9A2 jsr $7c16.l, sound 0xAF */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01A9B6;                      /* 0x01A9A6..0x01A9AA tst.l $34(a2) ; bne.b $1a9b6 */
    wr16(m, a2 + 0x5Au, 0x0038u);                                      /* 0x01A9AC..0x01A9B2 move.w #$38, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01A9B6:
    wr16(m, a2 + 0x5Au, 0x0042u);                                      /* 0x01A9B6..0x01A9BC move.w #$42, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01A9C0:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A6D2u; return 0; }      /* 0x01A9C0..0x01A9C2 tst.b (a2) ; bpl.w $1a6d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01A9C6 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01A9CA not.b d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_01AA08;                         /* 0x01A9CC beq.b $1aa08 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01A9CE andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 0x01u) goto L_01AA08;                      /* 0x01A9D2..0x01A9D6 cmpi.b #$1, d0 ; beq.b $1aa08 */
    push_long(m, r, 0x01A9DCu);                                        /* 0x01A9D8 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x44) goto L_01AA08;              /* 0x01A9DC..0x01A9E0 cmpi.w #$44, d0 ; bgt.b $1aa08 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x6Cu) + 0x08u)); /* 0x01A9E2 move.w ([$6c, a2], $8), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x01A9EA sub.w $8(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] < -0x20) goto L_01AA08;             /* 0x01A9EE..0x01A9F2 cmpi.w #$ffe0, d0 ; blt.b $1aa08 */
    if ((int16_t)(uint16_t)r->d[0] > 0x20) goto L_01AA08;              /* 0x01A9F4..0x01A9F8 cmpi.w #$20, d0 ; bgt.b $1aa08 */
    r->d[0] = 0x1Au;                                                   /* 0x01A9FA moveq #$1a, d0 */
    r->d[1] = 0x2u;                                                    /* 0x01A9FC moveq #$2, d1 */
    push_long(m, r, 0x01AA02u);                                        /* 0x01A9FE jsr $7b0c.w */
    if (Kk_007B0C(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x01AE8Au; return 0; } /* 0x01AA02..0x01AA04 tst.w d0 ; bpl.w $1ae8a */
L_01AA08:
    if (play_sound(m, r, 0xB0u, 0x01AA16u) < 0) return -1;             /* 0x01AA08..0x01AA16 jsr $7c16.l, sound 0xB0 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01AA2A;                      /* 0x01AA1A..0x01AA1E tst.l $34(a2) ; bne.b $1aa2a */
    wr16(m, a2 + 0x5Au, 0x0039u);                                      /* 0x01AA20..0x01AA26 move.w #$39, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01AA2A:
    wr16(m, a2 + 0x5Au, 0x0043u);                                      /* 0x01AA2A..0x01AA30 move.w #$43, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
}
