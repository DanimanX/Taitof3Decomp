/* ROM 0x0128C2: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x0128C2
 * (animation 0x2D, sound 0xB2/0x06), 0x012906 (animation 0x33/0x3D, sound 0xAF), 0x012938 (sound 0xB0). */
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

int Kk_0128C2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012906u: goto L_012906;
    case 0x012938u: goto L_012938;
    default: goto L_0128C2;
    }
L_0128C2:
    push_long(m, r, 0x0128C6u);                                        /* 0x0128C2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0128D8;             /* 0x0128C6..0x0128CC btst.b #$5, $1(a2) ; beq.b $128d8 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0128CE..0x0128D4 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_0128D8:
    if (play_sound(m, r, 0xB2u, 0x0128E6u) < 0) return -1;             /* 0x0128D8..0x0128E6 jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x06u, 0x0128F8u) < 0) return -1;             /* 0x0128EA..0x0128F8 jsr $7c16.l, sound 0x06 */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x0128FC..0x012902 move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_012906:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x0125F0u; return 0; }      /* 0x012906..0x012908 tst.b (a2) ; bpl.w $125f0 */
    if (play_sound(m, r, 0xAFu, 0x01291Au) < 0) return -1;             /* 0x01290C..0x01291A jsr $7c16.l, sound 0xAF */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01292E;                      /* 0x01291E..0x012922 tst.l $34(a2) ; bne.b $1292e */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x012924..0x01292A move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_01292E:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x01292E..0x012934 move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_012938:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x012644u; return 0; }      /* 0x012938..0x01293A tst.b (a2) ; bpl.w $12644 */
    if (play_sound(m, r, 0xB0u, 0x01294Cu) < 0) return -1;             /* 0x01293E..0x01294C jsr $7c16.l, sound 0xB0 */
    if (rd32(m, a2 + 0x34u) != 0u) { r->pc = 0x012960u; return 0; }    /* 0x012950..0x012954 tst.l $34(a2) ; bne.b $12960 */
    r->pc = 0x012956u; return 0;
}
