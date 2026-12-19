/* ROM 0x04DBB6: collision/overlap check using a table at 0xA3FC4, tail-calls 0x3E3C */
#include "kk_auto.h"

int Kk_04DBB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t d5 = r->d[5];
    uint32_t a0;
    uint32_t d1;
    uint32_t idx;
    int32_t  d0w, d1w, d2w;

    /* 0x04DBB6  move.w d0,-(a7) */
    r->a[7] = sp - 2u;
    wr16(m, r->a[7], (uint16_t)d0);

    /* 0x04DBB8  lea.l $a3fc4.l,a0 */
    a0 = 0x000A3FC4u;
    r->a[0] = a0;

    /* 0x04DBBE  move.w $4(a0,d0.w*8),d1  (scale=8 from ext word) */
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d1 = rd16(m, a0 + 4u + idx * 8u);

    /* 0x04DBC2  move.b ([a0,d0.w*8]),d0  (scale=8 from ext word) */
    d0 = rd8(m, a0 + idx * 8u);

    /* 0x04DBC6  ext.w d0 */
    d0w = (int32_t)(int16_t)(uint16_t)d0;

    /* 0x04DBC8  addq.w #1,d0 */
    d0w += 1;
    d0 = (uint32_t)(int32_t)d0w;

    /* 0x04DBCA  beq.b $4dc02 */
    if (d0w == 0) goto ret_pop;

    /* 0x04DBCC  btst.b #8,d5 */
    if ((d5 >> 8) & 1u) {
        /* 0x04DBD2  lsl.w #4,d0 */
        d0w <<= 4;
        /* 0x04DBD4  add.w d1,d0 */
        d0w += (int32_t)(int16_t)d1;
        /* 0x04DBD6  neg.w d0 */
        d0w = -d0w;
        /* 0x04DBD8  cmp.w d0,d2 */
        d2w = (int32_t)(int16_t)d2;
        /* 0x04DBDA  ble.b $4dc02 */
        if (d2w <= d0w) goto ret_pop;
        /* 0x04DBDC  neg.w d1 */
        d1w = -(int32_t)(int16_t)d1;
        /* 0x04DBDE  addi.w #$140,d1 */
        d1w += 0x140;
        d1 = (uint32_t)(int32_t)d1w;
        /* 0x04DBE2  cmp.w d1,d2 */
        /* 0x04DBE4  bge.b $4dc02 */
        if (d2w >= d1w) goto ret_pop;
        /* 0x04DBE6  move.w (a7)+,d0 */
        d0 = rd16(m, r->a[7]);
        r->a[7] = sp;
        /* 0x04DBE8  jmp $3e3c.w */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        return Kk_003E3C(m, r);
    } else {
        /* 0x04DBEC  cmp.w d1,d2 */
        d2w = (int32_t)(int16_t)d2;
        /* 0x04DBEE  ble.b $4dc02 */
        if (d2w <= (int32_t)(int16_t)d1) goto ret_pop;
        /* 0x04DBF0  lsl.w #4,d0 */
        d0w <<= 4;
        /* 0x04DBF2  add.w d1,d0 */
        d0w += (int32_t)(int16_t)d1;
        /* 0x04DBF4  addi.w #$140,d0 */
        d0w += 0x140;
        /* 0x04DBF8  cmp.w d0,d2 */
        /* 0x04DBFA  bge.b $4dc02 */
        if (d2w >= d0w) goto ret_pop;
        /* 0x04DBFC  move.w (a7)+,d0 */
        d0 = rd16(m, r->a[7]);
        r->a[7] = sp;
        /* 0x04DBFE  jmp $3e3c.w */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        return Kk_003E3C(m, r);
    }

ret_pop:
    /* 0x04DC02  move.w (a7)+,d0 */
    d0 = rd16(m, r->a[7]);
    r->a[7] = sp;
    /* 0x04DC04  rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
