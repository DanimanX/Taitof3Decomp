/* ROM 0x00891A: test menu: wait until a button of player 1 is pressed. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_00891A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x008922u: goto L_008922;
    default: break;
    }
L_00891A:
    push_word(m, r, 1u);                                             /* 0x00891A move.w #$1, -(a7) */
    push_long(m, r, 0x008922u);                                      /* 0x00891E jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_008922:
    r->a[7] += 2u;                                                   /* 0x008922 addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x138Au));         /* 0x008924 move.w $138a(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)~r->d[0]);                  /* 0x008928 not.b d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & rd8(m, r->a[5] + 0x138Au))); /* 0x00892A and.b $138a(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 0xF0u));         /* 0x00892E andi.b #$f0, d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_00891A;                       /* 0x008932 beq.b $891a */
    r->pc = rd32(m, r->a[7]);                                        /* 0x008934 rts */
    r->a[7] += 4u;
    return 0;
}
