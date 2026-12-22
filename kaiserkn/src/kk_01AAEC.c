/* ROM 0x01AAEC: aerial attack 0x3C/0x46; above height 0x4C with down held: dive 0x01AD18 */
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

int Kk_01AAEC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A7B0u; return 0; }      /* 0x01AAEC..0x01AAEE tst.b (a2) ; bpl.w $1a7b0 */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x4C0000) goto L_01AB18;        /* 0x01AAF2..0x01AAFA cmpi.l #$4c0000, $8(a2) ; blt.b $1ab18 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x01AAFC move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_01AB18;                        /* 0x01AB00..0x01AB04 btst.b #$0, d0 ; bne.b $1ab18 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x01AB06 move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x01AB0A not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x01AB0C andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x01AD18u; return 0; }      /* 0x01AB10..0x01AB14 btst.b #$1, d0 ; bne.w $1ad18 */
L_01AB18:
    if (play_sound(m, r, 0xB2u, 0x01AB26u) < 0) return -1;             /* 0x01AB18..0x01AB26 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x41u, 0x01AB38u) < 0) return -1;             /* 0x01AB2A..0x01AB38 jsr $7c16.l, sound 0x41 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01AB4C;                      /* 0x01AB3C..0x01AB40 tst.l $34(a2) ; bne.b $1ab4c */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x01AB42..0x01AB48 move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01AB4C:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x01AB4C..0x01AB52 move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
