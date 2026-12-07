/* ROM 0x003178: take the caller's packed command byte at (A0) (low 7 bits) as
 * an index into the byte table at A5-0x7EAC; if that entry is non-zero, clear
 * it and emit the two queued messages at A5-0x7E2C (0x486 04 <byte> 00 and
 * 0x382 <byte>) through the copy/pack routine at 0x2E8C. */
#include "ea_auto.h"

int Ea_003178(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t idx;
    uint8_t  sel;

    r->d[0] = 0x00000000u;                         /* 0x003178 moveq #0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0); /* 0x00317A move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |           /* 0x00317C andi.b #$7F */
              (uint8_t)(r->d[0] & 0x7Fu);

    a2 = a5 - 0x7EACu;                             /* 0x003180 lea -$7eac(a5),a2 */
    r->a[2] = a2;
    idx = (uint16_t)r->d[0];
    sel = rd8(m, a2 + idx);                        /* 0x003184 move.b (a2,d0.w),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | sel;
    if (sel == 0)                                  /* 0x003188 beq $31ae */
        goto done;

    wr8(m, a2 + idx, 0x00u);                       /* 0x00318A clr.b (a2,d0.w) */

    a2 = a5 - 0x7E2Cu;                             /* 0x00318E lea -$7e2c(a5),a2 */
    wr16(m, a2, 0x0486u);                          /* 0x003192 move.w #$486,(a2)+ */
    a2 += 2u;
    wr8(m, a2, (uint8_t)r->d[2]);                  /* 0x003196 move.b d2,(a2)+ */
    a2 += 1u;
    wr8(m, a2, 0x00u);                             /* 0x003198 move.b #0,(a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x000031A0u);                  /* 0x00319C bsr.w $2e8c */
    Ea_002E8C(m, r);

    a2 = a5 - 0x7E2Cu;                             /* 0x0031A0 (same offset: $81d4) */
    wr16(m, a2, 0x0382u);                          /* 0x0031A4 move.w #$382,(a2)+ */
    a2 += 2u;
    wr8(m, a2, (uint8_t)r->d[2]);                  /* 0x0031A8 move.b d2,(a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x000031AEu);                  /* 0x0031AA bsr.w $2e8c */
    Ea_002E8C(m, r);

done:
    r->a[7] += 4u;                                 /* 0x0031AE rts */
    return 0;
}
