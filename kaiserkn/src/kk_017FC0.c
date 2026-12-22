/* ROM 0x017FC0: fighter move code reached by a branch (bpl 0x0176BA): 0x017FC0 (animation 0x61, sound 0x60). */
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

int Kk_017FC0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x0061u);                                      /* 0x017FC0 move.w #$61, $5a(a2) */
    push_long(m, r, 0x017FCAu);                                        /* 0x017FC6 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, r->d[0]);                                          /* 0x017FCA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));             /* 0x017FCE move.w $14(a3), d0 */
    push_long(m, r, 0x017FD8u);                                        /* 0x017FD2 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x017FD8 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (play_sound(m, r, 0x60u, 0x017FEAu) < 0) return -1;             /* 0x017FDC..0x017FEA jsr $7c16.l, sound 0x60 */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x04u));               /* 0x017FEE bset.b #$2, $0(a3) */
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 0x01u));               /* 0x017FF4 bset.b #$0, $0(a3) */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) | 0x04u));         /* 0x017FFA bset.b #$2, $2(a2) */
    r->pc = 0x018000u; return 0;
}
