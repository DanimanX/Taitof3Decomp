/* ROM 0x01C0F6: moves 30 of the fighter move table 0x01B8C6. */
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

int Kk_01C0F6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    push_long(m, r, 0x01C0FAu);                                        /* 0x01C0F6 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01C10C;             /* 0x01C0FA..0x01C100 btst.b #$5, $1(a2) ; beq.b $1c10c */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01C102..0x01C108 bclr.b #$5, $1(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
L_01C10C:
    if (play_sound(m, r, 0x6Au, 0x01C11Au) < 0) return -1;             /* 0x01C10C..0x01C11A jsr $7c16.l, sound 0x6A */
    if (play_sound(m, r, 0xAEu, 0x01C12Cu) < 0) return -1;             /* 0x01C11E..0x01C12C jsr $7c16.l, sound 0xAE */
    wr16(m, a2 + 0x5Au, 0x0031u);                                      /* 0x01C130..0x01C136 move.w #$31, $5a(a2) ; jmp $5b76.w */
    r->pc = 0x005B76u; return 0;
}
