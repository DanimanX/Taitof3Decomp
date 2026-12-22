/* ROM 0x014246: fighter move code reached through the jump table at 0x013AA6: one entry per handler: 0x014246
 * (animation 0x28/0x1E, sound 0xAE/0x19), 0x0142A2 (animation 0x2E, sound 0xAB). */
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

int Kk_014246(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0142A2u: goto L_0142A2;
    default: goto L_014246;
    }
L_014246:
    push_long(m, r, 0x01424Au);                                        /* 0x014246 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01425C;             /* 0x01424A..0x014250 btst.b #$5, $1(a2) ; beq.b $1425c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x014252..0x014258 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_01425C:
    if (play_sound(m, r, 0xAEu, 0x01426Au) < 0) return -1;             /* 0x01425C..0x01426A jsr $7c16.l, sound 0xAE */
    if (play_sound(m, r, 0x19u, 0x01427Cu) < 0) return -1;             /* 0x01426E..0x01427C jsr $7c16.l, sound 0x19 */
    push_long(m, r, 0x014284u);                                        /* 0x014280 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x014288u);                                        /* 0x014284 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x55) goto L_014298;             /* 0x014288..0x01428C cmpi.w #$55, d0 ; ble.b $14298 */
    wr16(m, a2 + 0x5Au, 0x0028u);                                      /* 0x01428E..0x014294 move.w #$28, $5a(a2) ; bra.w $143d2 */
    r->pc = 0x0143D2u; return 0;
L_014298:
    wr16(m, a2 + 0x5Au, 0x001Eu);                                      /* 0x014298..0x01429E move.w #$1e, $5a(a2) ; jmp $5b7a.w */
    r->pc = 0x005B7Au; return 0;
L_0142A2:
    push_long(m, r, 0x0142A6u);                                        /* 0x0142A2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0142B8;             /* 0x0142A6..0x0142AC btst.b #$5, $1(a2) ; beq.b $142b8 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0142AE..0x0142B4 bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_0142B8:
    if (play_sound(m, r, 0xABu, 0x0142C6u) < 0) return -1;             /* 0x0142B8..0x0142C6 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x0142CA..0x0142D0 move.w #$2e, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
}
