/* ROM 0x01BEA6: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01B8C6: 0x01BEA6 (move 16), 0x01BEF0 (move 17). */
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

int Kk_01BEA6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01BEF0u: goto L_01BEF0;
    default: goto L_01BEA6;
    }
L_01BEA6:
    push_long(m, r, 0x01BEAAu);                                        /* 0x01BEA6 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BEBC;             /* 0x01BEAA..0x01BEB0 btst.b #$5, $1(a2) ; beq.b $1bebc */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BEB2..0x01BEB8 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BEBC:
    if (play_sound(m, r, 0xABu, 0x01BECAu) < 0) return -1;             /* 0x01BEBC..0x01BECA jsr $7c16.l, sound 0xAB */
    push_long(m, r, 0x01BED2u);                                        /* 0x01BECE jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01BED6u);                                        /* 0x01BED2 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x36) goto L_01BEE6;             /* 0x01BED6..0x01BEDA cmpi.w #$36, d0 ; ble.b $1bee6 */
    wr16(m, a2 + 0x5Au, 0x0024u);                                      /* 0x01BEDC..0x01BEE2 move.w #$24, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01BEE6:
    wr16(m, a2 + 0x5Au, 0x001Au);                                      /* 0x01BEE6..0x01BEEC move.w #$1a, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
L_01BEF0:
    push_long(m, r, 0x01BEF4u);                                        /* 0x01BEF0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01BF06;             /* 0x01BEF4..0x01BEFA btst.b #$5, $1(a2) ; beq.b $1bf06 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01BEFC..0x01BF02 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01BF06:
    if (play_sound(m, r, 0xACu, 0x01BF14u) < 0) return -1;             /* 0x01BF06..0x01BF14 jsr $7c16.l, sound 0xAC */
    push_long(m, r, 0x01BF1Cu);                                        /* 0x01BF18 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x01BF20u);                                        /* 0x01BF1C jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x36) goto L_01BF30;             /* 0x01BF20..0x01BF24 cmpi.w #$36, d0 ; ble.b $1bf30 */
    wr16(m, a2 + 0x5Au, 0x0025u);                                      /* 0x01BF26..0x01BF2C move.w #$25, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
L_01BF30:
    wr16(m, a2 + 0x5Au, 0x001Bu);                                      /* 0x01BF30..0x01BF36 move.w #$1b, $5a(a2) ; jmp $5b6e.w */
    r->pc = 0x005B6Eu; return 0;
}
