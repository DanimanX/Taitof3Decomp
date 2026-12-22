/* ROM 0x0165B0: action 0x4D of 0x0164E2, script event 2: launch the second projectile (object at +0x30) */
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

int Kk_0165B0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->a[0] = rd32(m, a2 + 0x30u);                                     /* 0x0165B0 movea.l $30(a2), a0 */
    wr32(m, r->a[0] + 0x2Cu, a2);                                      /* 0x0165B4 move.l a2, $2c(a0) */
    wr8(m, r->a[0] + 0x01u, 0x80u);                                    /* 0x0165B8 move.b #$80, $1(a0) */
    if (rd16(m, a2 + 0x14u) == 0x0006u) goto L_0165CC;                 /* 0x0165BE..0x0165C4 cmpi.w #$6, $14(a2) ; beq.b $165cc */
    wr8(m, r->a[0] + 0x01u, (uint8_t)(rd8(m, r->a[0] + 0x01u) | 0x40u)); /* 0x0165C6 bset.b #$6, $1(a0) */
L_0165CC:
    wr16(m, r->a[0] + 0x04u, rd16(m, a2 + 0x04u));                     /* 0x0165CC move.w $4(a2), $4(a0) */
    wr16(m, r->a[0] + 0x0Cu, rd16(m, a2 + 0x0Cu));                     /* 0x0165D2 move.w $c(a2), $c(a0) */
    wr16(m, r->a[0] + 0x12u, rd16(m, a2 + 0x12u));                     /* 0x0165D8 move.w $12(a2), $12(a0) */
    wr16(m, r->a[0] + 0x56u, (uint16_t)r->d[6]);                       /* 0x0165DE move.w d6, $56(a0) */
    wr16(m, r->a[0] + 0x14u, 0x001Fu);                                 /* 0x0165E2 move.w #$1f, $14(a0) */
    wr16(m, r->a[0] + 0x1Au, 0u);                                      /* 0x0165E8 clr.w $1a(a0) */
    push_long(m, r, r->a[0]);                                          /* 0x0165EC move.l a0, -(a7) */
    push_word(m, r, 0x001Fu);                                          /* 0x0165EE move.w #$1f, -(a7) */
    push_long(m, r, 0x0165F6u);                                        /* 0x0165F2 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x0165F6 addq.l #$6, a7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x08u));         /* 0x0165F8 bset.b #$3, $2(a2) */
    if (play_sound(m, r, 0x8Eu, 0x01660Cu) < 0) return -1;             /* 0x0165FE..0x01660C jsr $7c16.l, sound 0x8E */
    r->pc = 0x016610u; return 0;
}
