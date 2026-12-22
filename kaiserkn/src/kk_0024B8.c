/* ROM 0x0024B8: draw a horizontal gauge leftwards from A0: D0.w pixels, 8 per tile (tile 7 = full), empty tiles for the rest of the D1 tiles. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

int Kk_0024B8(const f3mem_t *m, f3regs_t *r)
{
L_0024B8:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 8u));           /* 0x0024B8 subq.w #$8, d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - 8u) goto L_0024C6;             /* 0x0024BA bcs.b $24c6 */
    r->d[6] = set_byte(r->d[6], 7u);                                 /* 0x0024BC move.b #$7, d6 */
    r->a[0] -= 2u;                                                   /* 0x0024C0 move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x0024C2 subq.w #$1, d1 */
    goto L_0024B8;                                                   /* 0x0024C4 bra.b $24b8 */
L_0024C6:
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x0024C6 neg.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 7u));           /* 0x0024C8 addq.w #$7, d0 */
    r->d[6] = set_byte(r->d[6], (uint8_t)r->d[0]);                   /* 0x0024CA move.b d0, d6 */
    r->a[0] -= 2u;                                                   /* 0x0024CC move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
L_0024CE:
    r->a[0] -= 2u;                                                   /* 0x0024CE clr.w -(a0) */
    wr16(m, r->a[0], 0u);
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x0024D0 dbra d1, $24ce */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_0024CE;
    r->pc = rd32(m, r->a[7]);                                        /* 0x0024D4 rts */
    r->a[7] += 4u;
    return 0;
}
