/* ROM 0x03BE0E: CPU fighter AI wait loop: return to 0x03B6E0 if both ([$2C,A3],$1) and ([$30,A3],$1) are non-negative, else clear A2+0x58 if (A2+1)&3, update status via Kk_02A770, and yield 1 frame via 0x02A8A2/0x000A86. */
#include "kk_auto.h"

/* ROM 0x02A8A2: push frame count 1 and yield to scheduler at 0x000A86. */
static int sKk_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

int Kk_03BE0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t ptr;
    int16_t w;
    uint8_t b;

    if (r->pc != 0x03BE0Eu) {
        return -1;
    }

    ptr = rd32(m, a3 + 0x2Cu);                                     /* 0x03BE0E tst.w ([$2c, a3], $1) */
    w = (int16_t)rd16(m, ptr + 1u);
    if (w >= 0) {                                                  /* 0x03BE16 bmi.b $3be24 */
        ptr = rd32(m, a3 + 0x30u);                                 /* 0x03BE18 tst.w ([$30, a3], $1) */
        w = (int16_t)rd16(m, ptr + 1u);
        if (w >= 0) {                                              /* 0x03BE20 bpl.w $3b6e0 */
            r->pc = 0x0003B6E0u;
            return 0;
        }
    }

    b = rd8(m, a2 + 1u);                                           /* 0x03BE24 move.b $1(a2), d0 */
    b &= 0x03u;                                                    /* 0x03BE28 andi.b #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                                 /* 0x03BE2C beq.b $3be32 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x03BE2E clr.w $58(a2) */
    }

    push_long(m, r, 0x0003BE38u);                                  /* 0x03BE32 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0003BE3Eu);                                  /* 0x03BE38 jsr $2a8a2.l */
    return sKk_02A8A2(m, r);
}
