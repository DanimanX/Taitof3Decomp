/* ROM 0x0343B4: draw 32-bit RNG via 0x001FF4, pick action 0x2E..0x31 from (D0.w & 3) + 0x2E, and call Kk_02A96A (yields at 0x000A86 via 0x02A8A2; resume at 0x0343C6 branches to 0x0337C8). */
#include "kk_auto.h"

/* ROM 0x001FF4: call Kk_001FFA into high word, swap, and fall through into Kk_001FFA for low word. */
static int sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    d0 = r->d[0];
    r->d[0] = (d0 << 16) | (d0 >> 16);                             /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* 0x001FFA fall-through (pops caller ret addr) */
}

int Kk_0343B4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    if (r->pc == 0x000343C6u) goto L_0343C6;

    push_long(m, r, 0x000343B8u);                                  /* 0x0343B4 jsr $1ff4.w */
    if (sKk_001FF4(m, r) < 0) return -1;

    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x0343B8 andi.w #$3, d0 */
    d0w = (uint16_t)(d0w + 0x002Eu);                               /* 0x0343BC addi.w #$2e, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x000343C6u);                                  /* 0x0343C0 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                              /* yielded: the task goes on below, at 0x0343C6 */
L_0343C6:
    r->pc = 0x000337C8u;                                           /* 0x0343C6 bra.w $337c8 */
    return 0;
}
