/* ROM 0x013EA4: fighter move code reached through the jump table at 0x013AA6: one entry per handler: 0x013EA4
 * (animation 0x2C, sound 0xAE/0x18), 0x013EE8 (animation 0x2D, sound 0xAE/0x19). */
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

int Kk_013EA4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x013EE8u: goto L_013EE8;
    default: goto L_013EA4;
    }
L_013EA4:
    push_long(m, r, 0x013EA8u);                                        /* 0x013EA4 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_013EBA;             /* 0x013EA8..0x013EAE btst.b #$5, $1(a2) ; beq.b $13eba */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x013EB0..0x013EB6 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_013EBA:
    if (play_sound(m, r, 0xAEu, 0x013EC8u) < 0) return -1;             /* 0x013EBA..0x013EC8 jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x18u, 0x013EDAu) < 0) return -1;             /* 0x013ECC..0x013EDA jsr $7c16.l, sound 0x18 */
    wr16(m, a2 + 0x5Au, 0x002Cu);                                      /* 0x013EDE..0x013EE4 move.w #$2c, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
L_013EE8:
    push_long(m, r, 0x013EECu);                                        /* 0x013EE8 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_013EFE;             /* 0x013EEC..0x013EF2 btst.b #$5, $1(a2) ; beq.b $13efe */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x013EF4..0x013EFA bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_013EFE:
    if (play_sound(m, r, 0xAEu, 0x013F0Cu) < 0) return -1;             /* 0x013EFE..0x013F0C jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x19u, 0x013F1Eu) < 0) return -1;             /* 0x013F10..0x013F1E jsr $7c16.l, sound 0x19 */
    wr16(m, a2 + 0x5Au, 0x002Du);                                      /* 0x013F22..0x013F28 move.w #$2d, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
}
