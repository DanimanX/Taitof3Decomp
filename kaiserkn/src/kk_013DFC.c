/* ROM 0x013DFC: grounded attack 0x29 */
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

int Kk_013DFC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x013E00u);                                        /* 0x013DFC jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_013E12;             /* 0x013E00..0x013E06 btst.b #$5, $1(a2) ; beq.b $13e12 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x013E08..0x013E0E bclr.b #$5, $1(a2) ; bra.w $13a98 */
    r->pc = 0x013A98u; return 0;
L_013E12:
    if (play_sound(m, r, 0xABu, 0x013E20u) < 0) return -1;             /* 0x013E12..0x013E20 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x0029u);                                      /* 0x013E24..0x013E2A move.w #$29, $5a(a2) ; jmp $5bf0.w */
    r->pc = 0x005BF0u; return 0;
}
