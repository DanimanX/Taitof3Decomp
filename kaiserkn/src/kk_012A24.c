/* ROM 0x012A24: check AI via Kk_006A32, branch to 0x012384 if bit 5 of A2+1 is set, else play sound 0xAF via Kk_007C16, pick animation 0x24 (> 0x45) or 0x1A (<= 0x45) from X-distance via Kk_0076F0/Kk_007722, and tail-jump to 0x005BF0. */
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

/* jump into another routine, whose rts goes back to our caller (older C does not set r->pc there) */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    uint32_t sp = r->a[7], ret = rd32(m, sp);

    r->pc = target;
    if (fn(m, r) < 0) return -1;
    if (r->pc != 0x000A86u && r->a[7] == sp + 4u) r->pc = ret;
    return 0;
}

int Kk_012A24(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x012A28u);                                        /* 0x012A24 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_012A3A;             /* 0x012A28..0x012A2E btst.b #$5, $1(a2) ; beq.b $12a3a */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x012A30..0x012A36 bclr.b #$5, $1(a2) ; bra.w $12384 */
    r->pc = 0x012384u; return 0;
L_012A3A:
    if (play_sound(m, r, 0xAFu, 0x012A48u) < 0) return -1;             /* 0x012A3A..0x012A48 jsr $7c16.l, sound 0xAF */
    push_long(m, r, 0x012A50u);                                        /* 0x012A4C jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x012A54u);                                        /* 0x012A50 jsr $7722.w */
    if (Kk_007722(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] <= 0x45) goto L_012A64;             /* 0x012A54..0x012A58 cmpi.w #$45, d0 ; ble.b $12a64 */
    wr16(m, a2 + 0x5Au, 0x0024u);                                      /* 0x012A5A..0x012A60 move.w #$24, $5a(a2) ; jmp $5bf0.w */
    return tail(m, r, Kk_005BF0, 0x005BF0u);
L_012A64:
    wr16(m, a2 + 0x5Au, 0x001Au);                                      /* 0x012A64..0x012A6A move.w #$1a, $5a(a2) ; jmp $5bf0.w */
    return tail(m, r, Kk_005BF0, 0x005BF0u);
}
