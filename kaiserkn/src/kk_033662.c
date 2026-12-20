/* ROM 0x033662: roll non-zero 32-bit PRNG via 0x001FF4, pick entry from pointer table 0x0332FC[D0&7], check range with Kk_02AC2E(0x00A00000|A0[2]), then call Kk_02A96A(A0[0]) (yields at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x001FF4: call Kk_001FFA into high word, swap, and fall through into Kk_001FFA for low word. */
static int sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    d0 = r->d[0];
    r->d[0] = (d0 << 16) | (d0 >> 16);                             /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* 0x001FFA fall-through (pops caller ret addr) */
}

int Kk_033662(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t a0;

    do {
        push_long(m, r, 0x00033666u);                              /* 0x033662 jsr $1ff4.w */
        if (sKk_001FF4(m, r) < 0)
            return -1;
    } while ((r->d[0] & 0xFFFFu) == 0u);                           /* 0x033666 beq.b $33662 */

    d0w = (uint16_t)(r->d[0] & 0x0007u);                           /* 0x033668 andi.w #$7, d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x03366C add.w d0, d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x03366E add.w d0, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x033670 movea.l $fc8a(pc, d0.w), a0 (full ext 0x0120, base=0x033672-0x0376=0x0332FC) */
    a0 = rd32(m, 0x000332FCu + (uint32_t)(int32_t)(int16_t)d0w);
    r->a[0] = a0;

    r->d[0] = 0x00A00000u | (uint32_t)rd16(m, a0 + 2u);            /* 0x033676 move.l #$a00000, d0 ; 0x03367C move.w $2(a0), d0 */
    push_long(m, r, 0x00033686u);                                  /* 0x033680 jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0)
        return -1;

    if (r->d[0] == 0u) {                                           /* 0x033686 beq.w $30ff6 (no capture reaches it yet, not counted) */
        r->pc = 0x00030FF6u;
        return -1;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a0));                      /* 0x03368A move.w (a0), d0 */
    push_long(m, r, 0x00033692u);                                  /* 0x03368C jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);                                        /* yields at 0x000A86; 0x033692 unreached */
}
