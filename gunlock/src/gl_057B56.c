/* ROM 0x057B56: project the object position (A4+8/0xC, relative to A5-0x2968)
 * by the perspective depth from the 0x57B36 pose table, cache the result in
 * A4+0x144/0x146 and emit the pose offset through 0x29A0E / 0x29A60. */
#include "gl_auto.h"

int Gl_057B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int32_t idx = (int16_t)(uint16_t)r->d[6];
    uint32_t d0, d1, d2, d4;
    uint16_t t, scale, w;
    int32_t num, q;

    /* 0x057B56  move.w $57b36(pc,d6.w),d2 ; 0x057B5A ext.l d2 */
    t = rd16(m, (uint32_t)(0x057B36 + idx * 2));
    d2 = (uint32_t)(int32_t)(int16_t)t;
    /* 0x057B5C  add.l $10(a4),d2 */
    d2 += rd32(m, a4 + 0x0010u);

    /* 0x057B60  move.l $8(a4),d0 ; 0x057B64 move.l $c(a4),d1 */
    d0 = rd32(m, a4 + 0x0008u);
    d1 = rd32(m, a4 + 0x000Cu);

    /* 0x057B68  move.l d2,d4 ; 0x057B6A asr.l #8,d4 ; 0x057B6C addi.w #$100,d4 */
    d4 = d2 >> 8;
    d4 = (d4 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d4 + 0x0100u);

    /* 0x057B70  sub.l -$2968(a5),d0 */
    d0 -= rd32(m, a5 - 0x2968u);

    /* 0x057B74  divs.w d4,d0 : quotient in the low word, remainder in the high */
    num = (int32_t)d0;
    q = num / (int32_t)(int16_t)(uint16_t)d4;
    if (q > 32767 || q < -32768) {
        /* DIVS.W overflow leaves the destination untouched (and sets V) */
    } else {
        int32_t rem = num % (int32_t)(int16_t)(uint16_t)d4;
        d0 = ((uint32_t)(uint16_t)(uint16_t)(rem & 0xFFFFu) << 16) | (uint16_t)q;
    }
    /* 0x057B76  divs.w d4,d1 */
    num = (int32_t)d1;
    q = num / (int32_t)(int16_t)(uint16_t)d4;
    if (q > 32767 || q < -32768) {
        /* overflow: destination untouched */
    } else {
        int32_t rem = num % (int32_t)(int16_t)(uint16_t)d4;
        d1 = ((uint32_t)(uint16_t)(uint16_t)(rem & 0xFFFFu) << 16) | (uint16_t)q;
    }
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x057B78  move.w d0,$144(a4) ; 0x057B7C move.w d1,$146(a4) */
    wr16(m, a4 + 0x0144u, (uint16_t)d0);
    wr16(m, a4 + 0x0146u, (uint16_t)d1);

    /* 0x057B80  move.w (bd,pc,d6.w*2),d0 : full ext word 0x6320, BD = -0x8C
     *           from 0x57B82 -> 0x57AF6, i.e. the 0x57AF6 pose table */
    d0 = rd16(m, (uint32_t)(0x057AF6 + idx * 2));
    /* 0x057B86  move.w $57b16(pc,d6.w),d1 */
    d1 = rd16(m, (uint32_t)(0x057B16 + idx * 2));

    /* 0x057B8A  move.w #$100,d4 ; 0x057B8E sub.w $44(a4),d4 */
    scale = (uint16_t)(0x0100u - rd16(m, a4 + 0x0044u));
    d4 = (d4 & 0xFFFF0000u) | (uint32_t)scale;

    /* 0x057B92  muls.w d4,d0 ; 0x057B94 asr.w #8,d0 */
    d0 = (uint32_t)((int32_t)(int16_t)scale * (int32_t)(int16_t)(uint16_t)d0);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)(uint16_t)d0 >> 8);
    /* 0x057B96  muls.w d4,d1 ; 0x057B98 asr.w #8,d1 */
    d1 = (uint32_t)((int32_t)(int16_t)scale * (int32_t)(int16_t)(uint16_t)d1);
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)(uint16_t)d1 >> 8);

    /* 0x057B9A  move.w $44(a4),d4 */
    d4 = (d4 & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0044u);

    /* 0x057B9E  add.w $144(a4),d0 ; 0x057BA2 add.w $146(a4),d1 */
    w = rd16(m, a4 + 0x0144u);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + w);
    w = rd16(m, a4 + 0x0146u);
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 + w);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;

    /* 0x057BA6  tst.w d7 ; 0x057BA8 bne.b $57bb2 */
    if ((uint16_t)r->d[7] == 0u) {
        /* 0x057BAA  jsr $29a0e.l */
        push_long(m, r, 0x057BB0u);
        if (Gl_029A0E(m, r) < 0)
            return -1;
    } else {
        /* 0x057BB2  jsr $29a60.l */
        push_long(m, r, 0x057BB8u);
        if (Gl_029A60(m, r) < 0)
            return -1;
    }

    /* 0x057BB0 / 0x057BB8  rts */
    r->a[7] = sp + 4u;
    return 0;
}
