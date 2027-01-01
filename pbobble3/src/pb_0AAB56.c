/* ROM 0x0AAB56: print 2-digit BCD byte D3.b at (D0.w, D1.w) palette D2.w (preceded by 6-byte "SEC." data prefix executed as subq.w #1,d5; chk.l $ff(a6),d1). */
#include "pb_auto.h"

static int draw_bcd_digit(const f3mem_t *m, f3regs_t *r, uint16_t idx,
                          uint32_t ret_a9326, uint32_t ret_2a70)
{
    uint32_t save_sp = r->a[7] - 8u;

    r->a[7] = save_sp;                              /* 0x0AAB62 / 0x0AAB9C movem.l d0-d1,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)(int16_t)idx); /* 0x0AAB68 / 0x0AABA2 */
    r->d[1] &= 0xFFFFFF00u;                         /* 0x0AAB6E / 0x0AABA8 move.b #0,d1 */
    push_long(m, r, ret_a9326);                     /* 0x0AAB72 / 0x0AABAC bsr.w $a9326 */
    if (Pb_0A9326(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0AAB76 / 0x0AABB0 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 8u;

    push_word(m, r, 0u);                            /* 0x0AAB7A / 0x0AABB4 move.w #0,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0AAB7E / 0x0AABB8 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0AAB80 / 0x0AABBA move.w d1,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0AAB82 / 0x0AABBC move.w d0,-(a7) */
    push_word(m, r, 0u);                            /* 0x0AAB84 / 0x0AABBE move.w #0,-(a7) */
    push_long(m, r, r->a[1]);                       /* 0x0AAB88 / 0x0AABC2 move.l a1,-(a7) */
    push_long(m, r, ret_2a70);                      /* 0x0AAB8A / 0x0AABC4 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) {
        return -1;
    }
    r->a[7] += 0x0Eu;                               /* 0x0AAB90 / 0x0AABCA lea $e(a7),a7 */
    return 0;
}

int Pb_0AAB56(const f3mem_t *m, f3regs_t *r)
{
    int32_t bound;
    uint8_t hi;
    uint8_t lo;
    uint16_t idx;

    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u)); /* 0x0AAB56 subq.w #1,d5 */
    bound = (int32_t)rd32(m, r->a[6] + 0x00FFu);    /* 0x0AAB58 chk.l $ff(a6),d1 */
    if ((int32_t)r->d[1] < 0 || (int32_t)r->d[1] > bound) {
        return -1;
    }

    hi = (uint8_t)((uint8_t)r->d[3] >> 4);          /* 0x0AAB5C..0x0AAB5E move.b d3,d4 ; lsr.b #4,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | hi;
    if (hi != 0u) {                                 /* 0x0AAB60 beq.b $aab94 */
        idx = (uint16_t)(int16_t)(int8_t)hi;        /* 0x0AAB66 ext.w d4 */
        r->d[4] = set_word(r->d[4], idx);
        if (draw_bcd_digit(m, r, idx, 0x000AAB76u, 0x000AAB90u) < 0) {
            return -1;
        }
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 8u)); /* 0x0AAB94 addi.w #8,d0 */

    lo = (uint8_t)(r->d[3] & 0x0Fu);                /* 0x0AAB98 andi.b #$f,d3 */
    idx = (uint16_t)(int16_t)(int8_t)lo;            /* 0x0AABA0 ext.w d3 */
    r->d[3] = set_word(r->d[3], idx);
    if (draw_bcd_digit(m, r, idx, 0x000AABB0u, 0x000AABCAu) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 8u)); /* 0x0AABCE addi.w #8,d0 */
    r->a[7] += 4u;                                  /* 0x0AABD2 rts */
    return 0;
}
