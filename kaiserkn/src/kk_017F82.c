/* ROM 0x017F82: action 0x60 of 0x017ED4 after its frame wait: repeat while the button is mashed (count and mask by strength) */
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

int Kk_017F82(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    goto L_017F82;
L_017F4E:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_017F84;                      /* 0x017F4E..0x017F52 tst.w $5e(a2) ; bne.b $17f84 */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_017F7E;                  /* 0x017F54..0x017F58 tst.b $6(a4) ; beq.b $17f7e */
    if (play_sound(m, r, 0x59u, 0x017F68u) < 0) return -1;             /* 0x017F5A..0x017F68 jsr $7c16.l, sound 0x59 */
    if (play_sound(m, r, 0xADu, 0x017F7Au) < 0) return -1;             /* 0x017F6C..0x017F7A jsr $7c16.l, sound 0xAD */
L_017F7E:
    push_long(m, r, 0x017F82u);                                        /* 0x017F7E jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_017F82:
    goto L_017F4E;                                                     /* 0x017F82 bra.b $17f4e */
L_017F84:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x017F84 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x017F88 clr.w $5e(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x5Au));                  /* 0x017F8C move.w $5a(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x005Bu)); /* 0x017F90 subi.w #$5b, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x017FBBu + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x017F94 move.b $17fbb(pc, d0.w), d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x017FB6u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x017F98 move.b $17fb6(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x017F9C andi.w #$ff, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00FFu)); /* 0x017FA0 andi.w #$ff, d1 */
    push_long(m, r, 0x017FA8u);                                        /* 0x017FA4 jsr $78c0.w */
    if (Kk_0078C0(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] < 0) { r->pc = 0x016B3Eu; return 0; } /* 0x017FA8..0x017FAA tst.w d0 ; bmi.w $16b3e */
    wr16(m, a2 + 0x5Cu, 0x0005u);                                      /* 0x017FAE..0x017FB4 move.w #$5, $5c(a2) ; bra.b $17f3a */
    r->pc = 0x017F3Au; return 0;
}
