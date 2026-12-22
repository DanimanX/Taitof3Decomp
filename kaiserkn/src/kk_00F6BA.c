/* ROM 0x00F6BA, 0x00F6EC, 0x00F730: move of the character with the table at 0x00EE64, numbers 0x22 to 0x24: attacks in the air, straight or diagonal jump;
 * on the ground they are the normal ones. The third one, high enough and with down pressed, is the dive 0x00F9B0. */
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

int Kk_00F6BA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00F6ECu: goto L_00F6EC;
    case 0x00F730u: goto L_00F730;
    default: goto L_00F6BA;
    }
L_00F6BA:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x00F492u; return 0; }      /* 0x00F6BA..0x00F6BC tst.b (a2) ; bpl.w $f492 */
    if (play_sound(m, r, 0xADu, 0x00F6CEu) < 0) return -1;             /* 0x00F6C0..0x00F6CE jsr $7c16.l, sound 0xAD */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_00F6E2;                      /* 0x00F6D2..0x00F6D6 tst.l $34(a2) ; bne.b $f6e2 */
    wr16(m, a2 + 0x5Au, 0x003Au);                                      /* 0x00F6D8..0x00F6DE move.w #$3a, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_00F6E2:
    wr16(m, a2 + 0x5Au, 0x0044u);                                      /* 0x00F6E2..0x00F6E8 move.w #$44, $5a(a2) ; jmp $5cb4.w */
    r->pc = 0x005CB4u; return 0;
L_00F6EC:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x00F4C6u; return 0; }      /* 0x00F6EC..0x00F6EE tst.b (a2) ; bpl.w $f4c6 */
    if (play_sound(m, r, 0xAEu, 0x00F700u) < 0) return -1;             /* 0x00F6F2..0x00F700 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x83u, 0x00F712u) < 0) return -1;             /* 0x00F704..0x00F712 jsr $7c16.l, sound 0x83 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_00F726;                      /* 0x00F716..0x00F71A tst.l $34(a2) ; bne.b $f726 */
    wr16(m, a2 + 0x5Au, 0x003Bu);                                      /* 0x00F71C..0x00F722 move.w #$3b, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_00F726:
    wr16(m, a2 + 0x5Au, 0x0045u);                                      /* 0x00F726..0x00F72C move.w #$45, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_00F730:
    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x00F50Cu; return 0; }      /* 0x00F730..0x00F732 tst.b (a2) ; bpl.w $f50c */
    if ((int32_t)rd32(m, a2 + 0x08u) < 0x350000) goto L_00F75C;        /* 0x00F736..0x00F73E cmpi.l #$350000, $8(a2) ; blt.b $f75c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x69u);            /* 0x00F740 move.b $69(a2), d0 */
    if ((r->d[0] & 0x01u) != 0u) goto L_00F75C;                        /* 0x00F744..0x00F748 btst.b #$0, d0 ; bne.b $f75c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a2 + 0x67u);            /* 0x00F74A move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x00F74E not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x00F750 andi.b #$f, d0 */
    if ((r->d[0] & 0x02u) != 0u) { r->pc = 0x00F9B0u; return 0; }      /* 0x00F754..0x00F758 btst.b #$1, d0 ; bne.w $f9b0 */
L_00F75C:
    if (play_sound(m, r, 0xAEu, 0x00F76Au) < 0) return -1;             /* 0x00F75C..0x00F76A jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x84u, 0x00F77Cu) < 0) return -1;             /* 0x00F76E..0x00F77C jsr $7c16.l, sound 0x84 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_00F790;                      /* 0x00F780..0x00F784 tst.l $34(a2) ; bne.b $f790 */
    wr16(m, a2 + 0x5Au, 0x003Cu);                                      /* 0x00F786..0x00F78C move.w #$3c, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
L_00F790:
    wr16(m, a2 + 0x5Au, 0x0046u);                                      /* 0x00F790..0x00F796 move.w #$46, $5a(a2) ; jmp $5ccc.w */
    r->pc = 0x005CCCu; return 0;
}
