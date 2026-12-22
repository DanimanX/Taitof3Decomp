/* ROM 0x010906: aerial attack 0x34/0x3E with throw check (from the facing input read) */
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

int Kk_010906(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x010906 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01090A not.b d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_010948;                         /* 0x01090C beq.b $10948 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01090E andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 0x01u) goto L_010948;                      /* 0x010912..0x010916 cmpi.b #$1, d0 ; beq.b $10948 */
    push_long(m, r, 0x01091Cu);                                        /* 0x010918 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] > 0x44) goto L_010948;              /* 0x01091C..0x010920 cmpi.w #$44, d0 ; bgt.b $10948 */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, a2 + 0x6Cu) + 0x08u)); /* 0x010922 move.w ([$6c, a2], $8), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a2 + 0x08u))); /* 0x01092A sub.w $8(a2), d0 */
    if ((int16_t)(uint16_t)r->d[0] < -0x30) goto L_010948;             /* 0x01092E..0x010932 cmpi.w #$ffd0, d0 ; blt.b $10948 */
    if ((int16_t)(uint16_t)r->d[0] > 0x30) goto L_010948;              /* 0x010934..0x010938 cmpi.w #$30, d0 ; bgt.b $10948 */
    r->d[0] = 0x8u;                                                    /* 0x01093A moveq #$8, d0 */
    r->d[1] = 0x0u;                                                    /* 0x01093C moveq #$0, d1 */
    push_long(m, r, 0x010942u);                                        /* 0x01093E jsr $7b0c.w */
    if (Kk_007B0C(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x011A8Cu; return 0; } /* 0x010942..0x010944 tst.w d0 ; bpl.w $11a8c */
L_010948:
    if (play_sound(m, r, 0xB0u, 0x010956u) < 0) return -1;             /* 0x010948..0x010956 jsr $7c16.l, sound 0xB0 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01096A;                      /* 0x01095A..0x01095E tst.l $34(a2) ; bne.b $1096a */
    wr16(m, a2 + 0x5Au, 0x0034u);                                      /* 0x010960..0x010966 move.w #$34, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
L_01096A:
    wr16(m, a2 + 0x5Au, 0x003Eu);                                      /* 0x01096A..0x010970 move.w #$3e, $5a(a2) ; jmp $5ca8.w */
    r->pc = 0x005CA8u; return 0;
}
