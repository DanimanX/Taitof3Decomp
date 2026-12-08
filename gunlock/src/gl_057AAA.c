/* ROM 0x057AAA: sample the 0x57AF6/0x57B16/0x57B36 tables with the (D6 & 0xF)
 * pose index, scale the offsets by (0x100 - A4+0x44), add the object position
 * (A4+0x24/0x26/0x10) and emit the effect through 0x29A0E (D7.b == 0) or
 * 0x29A60. */
#include "gl_auto.h"

int Gl_057AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t idx, d0, d1, d2;
    uint16_t t0, t1, t2, scale, w;
    int32_t p;

    /* 0x057AAA  move.w #$100,d4 ; 0x057AAE sub.w $44(a4),d4 (word ops) */
    scale = (uint16_t)(0x0100u - rd16(m, a4 + 0x0044u));
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)scale;

    /* 0x057AB2  andi.w #$f,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[6] & 0x0000000Fu);
    idx = r->d[6] & 0xFu;

    /* 0x057AB6  move.w $57af6(pc,d6.w),d0 : word index, scale 2 */
    t0 = rd16(m, 0x057AF6u + idx * 2u);
    /* 0x057AC2  muls.w d4,d0 (full 32-bit product) */
    p = (int32_t)(int16_t)scale * (int32_t)(int16_t)t0;
    d0 = (uint32_t)p;
    /* 0x057AC4  asr.w #8,d0 (word shift: high word of the product stays) */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)(uint16_t)d0 >> 8);
    /* 0x057AC6  add.w $24(a4),d0 */
    w = rd16(m, a4 + 0x0024u);
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + w);
    r->d[0] = d0;

    /* 0x057ABC  move.w $57b16(pc,d6.w),d1 ; 0x057ACA muls.w d4,d1 */
    t1 = rd16(m, 0x057B16u + idx * 2u);
    p = (int32_t)(int16_t)scale * (int32_t)(int16_t)t1;
    d1 = (uint32_t)p;
    /* 0x057ACC  asr.w #8,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)(uint16_t)d1 >> 8);
    /* 0x057ACE  add.w $26(a4),d1 */
    w = rd16(m, a4 + 0x0026u);
    d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d1 + w);
    r->d[1] = d1;

    /* 0x057AD2  move.w $57b36(pc,d6.w),d2 ; 0x057AD8 ext.l d2 */
    t2 = rd16(m, 0x057B36u + idx * 2u);
    d2 = (uint32_t)(int32_t)(int16_t)t2;
    /* 0x057ADA  add.l $10(a4),d2 */
    d2 += rd32(m, a4 + 0x0010u);
    r->d[2] = d2;

    /* 0x057ADE  move.w $44(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0044u);

    /* 0x057AE2  tst.b d7 ; 0x057AE4 bne.b $57aee */
    if ((r->d[7] & 0xFFu) == 0u) {
        /* 0x057AE6  jsr $29a0e.l */
        push_long(m, r, 0x057AECu);
        if (Gl_029A0E(m, r) < 0)
            return -1;
    } else {
        /* 0x057AEE  jsr $29a60.l */
        push_long(m, r, 0x057AF4u);
        if (Gl_029A60(m, r) < 0)
            return -1;
    }

    /* 0x057AEC / 0x057AF4  rts */
    r->a[7] = sp + 4u;
    return 0;
}
