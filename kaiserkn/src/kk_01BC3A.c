/* ROM 0x01BC3A: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01BC3A (move C), 0x01BC6C (move D), 0x01BC9E (move E). */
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

int Kk_01BC3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01BC6Cu: goto L_01BC6C;
    case 0x01BC9Eu: goto L_01BC9E;
    default: goto L_01BC3A;
    }
L_01BC3A:
    push_long(m, r, 0x01BC3Eu);                                        /* 0x01BC3A jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BC50;             /* 0x01BC3E..0x01BC44 btst.b #$5, $1(a2) ; beq.b $1bc50 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BC46..0x01BC4C bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BC50:
    if (play_sound(m, r, 0xABu, 0x01BC5Eu) < 0) return -1;             /* 0x01BC50..0x01BC5E jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x01BC62..0x01BC68 move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01BC6C:
    push_long(m, r, 0x01BC70u);                                        /* 0x01BC6C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BC82;             /* 0x01BC70..0x01BC76 btst.b #$5, $1(a2) ; beq.b $1bc82 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BC78..0x01BC7E bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BC82:
    if (play_sound(m, r, 0xACu, 0x01BC90u) < 0) return -1;             /* 0x01BC82..0x01BC90 jsr $7c16.l, sound 0xAC */
    wr16(m, a2 + 0x5Au, 0x002Au);                                      /* 0x01BC94..0x01BC9A move.w #$2a, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01BC9E:
    push_long(m, r, 0x01BCA2u);                                        /* 0x01BC9E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BCB4;             /* 0x01BCA2..0x01BCA8 btst.b #$5, $1(a2) ; beq.b $1bcb4 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BCAA..0x01BCB0 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BCB4:
    if (play_sound(m, r, 0x6Au, 0x01BCC2u) < 0) return -1;             /* 0x01BCB4..0x01BCC2 jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xADu, 0x01BCD4u) < 0) return -1;             /* 0x01BCC6..0x01BCD4 jsr $7c16.l, sound 0xAD */
    wr16(m, a2 + 0x5Au, 0x002Bu);                                      /* 0x01BCD8..0x01BCDE move.w #$2b, $5a(a2) ; jmp $5b72.w */
    r->pc = 0x005B72u; return 0;
}
