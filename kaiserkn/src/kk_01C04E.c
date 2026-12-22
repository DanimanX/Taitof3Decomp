/* ROM 0x01C04E: poll AI/input via 0x006A32; if bit 5 of A2+1 is clear, play sound 0xAB via 0x007C16, set state 0x2E, and jump to 0x005BF0. */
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

int Kk_01C04E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x01C052u);                                        /* 0x01C04E jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01C064;             /* 0x01C052..0x01C058 btst.b #$5, $1(a2) ; beq.b $1c064 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01C05A..0x01C060 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01C064:
    if (play_sound(m, r, 0xABu, 0x01C072u) < 0) return -1;             /* 0x01C064..0x01C072 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x002Eu);                                      /* 0x01C076..0x01C07C move.w #$2e, $5a(a2) ; jmp $5bf0.w */
    return tail(m, r, Kk_005BF0, 0x005BF0u);
}
