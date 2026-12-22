/* ROM 0x01AAA8: aerial attack 0x3B/0x45 */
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

int Kk_01AAA8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x01A76Au; return 0; }      /* 0x01AAA8..0x01AAAA tst.b (a2) ; bpl.w $1a76a */
    if (play_sound(m, r, 0xB2u, 0x01AABCu) < 0) return -1;             /* 0x01AAAE..0x01AABC jsr $7c16.l, sound 0xB2 */
    if (play_sound(m, r, 0x40u, 0x01AACEu) < 0) return -1;             /* 0x01AAC0..0x01AACE jsr $7c16.l, sound 0x40 */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01AAE2;                      /* 0x01AAD2..0x01AAD6 tst.l $34(a2) ; bne.b $1aae2 */
    wr16(m, a2 + 0x5Au, 0x003Bu);                                      /* 0x01AAD8..0x01AADE move.w #$3b, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
L_01AAE2:
    wr16(m, a2 + 0x5Au, 0x0045u);                                      /* 0x01AAE2..0x01AAE8 move.w #$45, $5a(a2) ; jmp $5cc0.w */
    r->pc = 0x005CC0u; return 0;
}
