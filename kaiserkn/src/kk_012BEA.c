/* ROM 0x012BEA: fighter move code reached through the jump table at 0x012392: one entry per handler: 0x012BEA
 * (animation 0x2E, sound 0xAF), 0x012C1C (animation 0x2F, sound 0xB0). */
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

int Kk_012BEA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x012C1Cu: goto L_012C1C;
    default: goto L_012BEA;
    }
L_012BEA:
    push_long(m, r, 0x012BEEu);                                        /* 0x012BEA jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012C00;             /* 0x012BEE..0x012BF4 btst.b #$5, $1(a2) ; beq.b $12c00 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012BF6..0x012BFC bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012C00:
    if (play_sound(m, r, 0xAFu, 0x012C0Eu) < 0) return -1;             /* 0x012C00..0x012C0E jsr $7c16.l, sound 0xAF */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x012C12..0x012C18 move.w #$2e, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_012C1C:
    push_long(m, r, 0x012C20u);                                        /* 0x012C1C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012C32;             /* 0x012C20..0x012C26 btst.b #$5, $1(a2) ; beq.b $12c32 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012C28..0x012C2E bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012C32:
    if (play_sound(m, r, 0xB0u, 0x012C40u) < 0) return -1;             /* 0x012C32..0x012C40 jsr $7c16.l, sound 0xB0 */
    wr16(m, a2 + 0x5Au, 0x002Fu);                                      /* 0x012C44..0x012C4A move.w #$2f, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
}
