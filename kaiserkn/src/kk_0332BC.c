/* ROM 0x0332BC: AI random action selector; picks nonzero retry count and table entry from 0x0332FC via RNG 0x001FF4, calls 0x02AC2E (distance check/approach) and if in range 0x02A96A, yielding at 0x000A86. */
#include "kk_auto.h"

/* ROM 0x001FF4: PRNG updating word at -0x1E40(A5) twice to fill both halves of D0. */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x1E40u;
    uint16_t w;

    /* 0x001FF4  jsr $1ffa(pc) */
    push_long(m, r, 0x00001FF8u);
    /* 0x001FFA..0x00200C */
    w = rd16(m, addr);
    w ^= 0x9630u;
    w = (uint16_t)(w - 0x6553u);
    w = (uint16_t)((w << 2) | (w >> 14));
    wr16(m, addr, w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->a[7] += 4u;                                                 /* 0x00200C rts -> 0x001FF8 */

    /* 0x001FF8  swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x001FFA..0x00200C (fall-through) */
    w = rd16(m, addr);
    w ^= 0x9630u;
    w = (uint16_t)(w - 0x6553u);
    w = (uint16_t)((w << 2) | (w >> 14));
    wr16(m, addr, w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_0332BC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;

    /* 0x0332BC..0x0332C4  jsr $1ff4.w ; andi.w #$3, d0 ; beq.b $332bc */
    do {
        push_long(m, r, 0x000332C0u);
        sKk_001FF4(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    } while (d0w == 0u);

    /* 0x0332C6  lsl.w #$3, d0 */
    d0w = (uint16_t)(d0w << 3);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0332C8  swap d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    /* 0x0332CA  movem.l d0, -(a7) */
    push_long(m, r, r->d[0]);
    /* 0x0332CE  jsr $1ff4.w */
    push_long(m, r, 0x000332D2u);
    sKk_001FF4(m, r);
    /* 0x0332D2  andi.w #$7, d0 */
    d0w = (uint16_t)(r->d[0] & 0x0007u);
    /* 0x0332D6  add.w d0, d0 */
    d0w = (uint16_t)(d0w + d0w);
    /* 0x0332D8  add.w d0, d0 */
    d0w = (uint16_t)(d0w + d0w);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0332DA  movea.l $332fc(pc, d0.w), a0 */
    r->a[0] = rd32(m, (uint32_t)(0x000332FC + (int16_t)d0w));
    /* 0x0332DE  movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x0332E2  move.w $2(a0), d0 */
    d0w = rd16(m, r->a[0] + 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x0332E6  jsr $2ac2e.l */
    push_long(m, r, 0x000332ECu);
    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    if ((int16_t)d2w >= 0 && d2w > d0w) {
        /* 0x02AC2E..0x02AC3A -> 0x02ABB0..0x02ABEC -> 0x02A8A2 -> 0x000A86 */
        /* 0x02ABEC  swap d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
        /* 0x02ABEE  move.l d0, -(a7) */
        push_long(m, r, r->d[0]);
        /* 0x02ABF0  move.w #$1, $58(a2) */
        wr16(m, r->a[2] + 0x58u, 1u);
        /* 0x02ABF6  jsr $2a8a2(pc) */
        push_long(m, r, 0x0002ABFAu);
        /* 0x02A8A2  move.w #$1, -(a7) ; 0x02A8A6  jsr $a86.w */
        push_word(m, r, 1u);
        push_long(m, r, 0x0002A8AAu);
        r->pc = 0x00000A86u;
        return 0;
    }
    if (Kk_02AC2E(m, r) != 0)
        return -1;
    /* 0x0332EC  beq.w $30ff6 (Kk_02AC2E sets D0 = -1, so Z=0) */
    if (r->d[0] == 0u) {
        /* 0x030FF6 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x0332F0  move.w (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[0]);
    /* 0x0332F2  jsr $2a96a.l */
    push_long(m, r, 0x000332F8u);
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
