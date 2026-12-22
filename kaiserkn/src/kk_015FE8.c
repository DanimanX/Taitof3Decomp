/* ROM 0x015FE8: fighter move code reached through the jump table at 0x0153B2: 0x015FE8 (animation 0x3C/0x46, sound
 * 0xAE/0x2A). */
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

int Kk_015FE8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x015B7Au; return 0; }      /* 0x015FE8..0x015FEA tst.b (a2) ; bpl.w $15b7a */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x4C0000) goto L_01601C;        /* 0x015FEE..0x015FF6 cmpi.l #$4c0000, $8(a2) ; blt.b $1601c */
    if ((rd8(m, a2 + 0x03u) & 0x02u) != 0u) goto L_01601C;             /* 0x015FF8..0x015FFE btst.b #$1, $3(a2) ; bne.b $1601c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x016000 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_01601C;                        /* 0x016004..0x016008 btst.b #$0, d0 ; bne.b $1601c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01600A move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01600E not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x016010 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x016124u; return 0; }      /* 0x016014..0x016018 btst.b #$1, d0 ; bne.w $16124 */
L_01601C:
    if (play_sound(m, r, 0xAEu, 0x01602Au) < 0) return -1;             /* 0x01601C..0x01602A jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x2Au, 0x01603Cu) < 0) return -1;             /* 0x01602E..0x01603C jsr $7c16.l, sound 0x2A */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_016050;                      /* 0x016040..0x016044 tst.l $34(a2) ; bne.b $16050 */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x016046..0x01604C move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_016050:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x016050 move.w #$46, $5a(a2) */
    r->pc = 0x016056u; return 0;
}
