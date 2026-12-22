/* ROM 0x01BDDA, 0x01BE1E, 0x01BE62: three attacks in the air (animation 0x35/0x3F, 0x36/0x40, 0x37/0x41: straight or diagonal jump);
 * on the ground they go to the normal version of the attack. */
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

int Kk_01BDDA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01BE1Eu: goto L_01BE1E;
    case 0x01BE62u: goto L_01BE62;
    default: goto L_01BDDA;
    }
L_01BDDA:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BAF0u; return 0; }      /* 0x01BDDA..0x01BDDC tst.b (a2) ; bpl.w $1baf0 */
    if (play_sound(m, r, 0x6Au, 0x01BDEEu) < 0) return -1;             /* 0x01BDE0..0x01BDEE jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xADu, 0x01BE00u) < 0) return -1;             /* 0x01BDF2..0x01BE00 jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01BE14;                      /* 0x01BE04..0x01BE08 tst.l $34(a2) ; bne.b $1be14 */
    wr16(m, a2 + 0x5Au, 0x0035u);                                      /* 0x01BE0A..0x01BE10 move.w #$35, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01BE14:
    wr16(m, a2 + 0x5Au, 0x003Fu);                                      /* 0x01BE14..0x01BE1A move.w #$3f, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_01BE1E:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BB6Eu; return 0; }      /* 0x01BE1E..0x01BE20 tst.b (a2) ; bpl.w $1bb6e */
    if (play_sound(m, r, 0x6Au, 0x01BE32u) < 0) return -1;             /* 0x01BE24..0x01BE32 jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01BE44u) < 0) return -1;             /* 0x01BE36..0x01BE44 jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01BE58;                      /* 0x01BE48..0x01BE4C tst.l $34(a2) ; bne.b $1be58 */
    wr16(m, a2 + 0x5Au, 0x0036u);                                      /* 0x01BE4E..0x01BE54 move.w #$36, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01BE58:
    wr16(m, a2 + 0x5Au, 0x0040u);                                      /* 0x01BE58..0x01BE5E move.w #$40, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01BE62:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01BBD4u; return 0; }      /* 0x01BE62..0x01BE64 tst.b (a2) ; bpl.w $1bbd4 */
    if (play_sound(m, r, 0x6Au, 0x01BE76u) < 0) return -1;             /* 0x01BE68..0x01BE76 jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01BE88u) < 0) return -1;             /* 0x01BE7A..0x01BE88 jsr $7c16.l, sound 0xAE */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01BE9C;                      /* 0x01BE8C..0x01BE90 tst.l $34(a2) ; bne.b $1be9c */
    wr16(m, a2 + 0x5Au, 0x0037u);                                      /* 0x01BE92..0x01BE98 move.w #$37, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_01BE9C:
    wr16(m, a2 + 0x5Au, 0x0041u);                                      /* 0x01BE9C..0x01BEA2 move.w #$41, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
