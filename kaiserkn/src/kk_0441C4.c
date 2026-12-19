/* ROM 0x0441C4: clamp a value at A6+4 to the range [0, A2+0xEC], and if the
 * value was out of range (or the clamp changed it), call Kk_000CDC with
 * (3, &A2[0xEC]) and set a flag byte at A6+0x10. */
#include "kk_auto.h"

int Kk_0441C4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0441C4  move.w $ec(a2), d6 */
    uint16_t d6 = rd16(m, r->a[2] + 0x00ECu);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;

    /* 0x0441C8  move.w $4(a6), d1 */
    uint16_t d1 = rd16(m, r->a[6] + 0x0004u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    /* 0x0441CC  cmpi.w #$c8, d6 */
    /* 0x0441D0  bls.b $441f6 */
    if (d6 <= 0x00C8u) {
        goto at_441F6;
    }

    /* 0x0441D2  move.w #$c8, d6 */
    d6 = 0x00C8u;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;

    /* 0x0441D6  move.w d6, $ec(a2) */
    wr16(m, r->a[2] + 0x00ECu, d6);

    /* 0x0441DA  tst.b $10(a6) */
    /* 0x0441DE  bne.b $441f6 */
    if (rd8(m, r->a[6] + 0x0010u) != 0) {
        goto at_441F6;
    }

    /* 0x0441E0  st.b $10(a6) */
    wr8(m, r->a[6] + 0x0010u, 1u);

    /* 0x0441E4  move.l $4421c(pc, d7.w), -(a7) */
    /* 0x0441EC  move.w #$3, -(a7) */
    /* 0x0441F0  jsr $cdc.w */
    /* 0x0441F4  addq.l #$6, a7 */
    {
        uint32_t ret_addr = 0x0441F4u;
        push_long(m, r, ret_addr);
        push_word(m, r, 3u);
        Kk_000CDC(m, r);
        r->a[7] += 6u;
    }

at_441F6:
    /* 0x0441F6  cmp.w d6, d1 */
    /* 0x0441F8  beq.b $4421a */
    if (d1 == d6) {
        goto at_4421A;
    }
    /* 0x0441FA  blt.b $4420e */
    if ((int16_t)d1 < (int16_t)d6) {
        goto at_4420E;
    }

    /* 0x0441FC  sf.b $10(a6) */
    wr8(m, r->a[6] + 0x0010u, 0u);

    /* 0x044200  subq.w #$5, d1 */
    d1 = (uint16_t)(d1 - 5u);

    /* 0x044202  cmp.w d6, d1 */
    /* 0x044204  bge.b $44208 */
    if ((int16_t)d1 >= (int16_t)d6) {
        goto at_44208;
    }

    /* 0x044206  move.w d6, d1 */
    d1 = d6;

at_44208:
    /* 0x044208  move.w d1, $4(a6) */
    wr16(m, r->a[6] + 0x0004u, d1);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    /* 0x04420C  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;

at_4420E:
    /* 0x04420E  addq.w #$5, d1 */
    d1 = (uint16_t)(d1 + 5u);

    /* 0x044210  cmp.w d6, d1 */
    /* 0x044212  bls.b $44216 */
    if (d1 <= d6) {
        goto at_44216;
    }

    /* 0x044214  move.w d6, d1 */
    d1 = d6;

at_44216:
    /* 0x044216  move.w d1, $4(a6) */
    wr16(m, r->a[6] + 0x0004u, d1);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

at_4421A:
    /* 0x04421A  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
