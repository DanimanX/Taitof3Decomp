/* ROM 0x012DE2: aerial attack 0x3C/0x46; above height 0x4C with down held: dive 0x012F4A */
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

int Kk_012DE2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x012B8Eu; return 0; }      /* 0x012DE2..0x012DE4 tst.b (a2) ; bpl.w $12b8e */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x4C0000) goto L_012E16;        /* 0x012DE8..0x012DF0 cmpi.l #$4c0000, $8(a2) ; blt.b $12e16 */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_012E16;             /* 0x012DF2..0x012DF8 btst.b #$1, $3(a2) ; bne.b $12e16 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x012DFA move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_012E16;                        /* 0x012DFE..0x012E02 btst.b #$0, d0 ; bne.b $12e16 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x012E04 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x012E08 not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x012E0A andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x012F4Au; return 0; }      /* 0x012E0E..0x012E12 btst.b #$1, d0 ; bne.w $12f4a */
L_012E16:
    if (play_sound(m, r, 0xB2u, 0x012E24u) < 0) return -1;             /* 0x012E16..0x012E24 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x06u, 0x012E36u) < 0) return -1;             /* 0x012E28..0x012E36 jsr $7c16.l, sound 0x06 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_012E4A;                      /* 0x012E3A..0x012E3E tst.l $34(a2) ; bne.b $12e4a */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x012E40..0x012E46 move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_012E4A:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x012E4A..0x012E50 move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
