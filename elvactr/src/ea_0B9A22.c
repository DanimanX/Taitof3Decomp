/* ROM 0x0B9A22: per-frame walk of the A5-0x866 background section table
 * (variant of 0x0B9A28/0x0B9A2E whose walker 0x0B9B0C steps A0 while the
 * entry is live and camera A5+0x1BC6 + 0x38 reaches entry+4), then the
 * shared tail at 0x0B9A32: record the walked pointer at A5-0x866, refresh
 * the dwell timer A5-0x868 when it runs out, and when the section's scroll
 * step at A5-0x9E7A (A5-0x6104 x 8 + A5-0x85C, table 0x0B9A9C) beats the
 * threshold at A5-0x9F2A (A5-0x60D6) ask 0x0B9C36 to spawn one background
 * object near the camera; finally advance the 0x708-frame scroll step.
 *
 *   0B9A22  6100 00E8   bsr.w   $b9b0c      (PC + 2 + 0xE8)
 *   0B9A26  600A        bra.b   $b9a32      (PC + 2 + 0x0A) - shared tail */
#include "ea_auto.h"

int Ea_0B9A22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0B9A26u);                    /* 0x0B9A22 bsr.w $b9b0c */
    (void)Ea_0B9B0C(m, r);
    /* 0x0B9A26 bra.b 0B9A32 */

    wr32(m, a5 - 0x0866u, r->a[0]);                /* 0x0B9A32 move.l a0,-$866(a5) */
    wr16(m, a5 - 0x0868u,
         (uint16_t)(rd16(m, a5 - 0x0868u) - 1u));  /* 0x0B9A36 subq.w #$1,-$868(a5) */
    if ((int16_t)rd16(m, a5 - 0x0868u) >= 0)       /* 0x0B9A3A bge.b $b9a7e */
        goto tail;

    push_long(m, r, 0x0B9A42u);                    /* 0x0B9A3C jsr $1338.l */
    (void)Ea_001338(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x003Fu)); /* 0x0B9A42 andi.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));      /* 0x0B9A46 neg.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00F0u)); /* 0x0B9A48 addi.w */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x086Au)); /* 0x0B9A4C move.w -$86a(a5),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 8)); /* 0x0B9A50 lsr.w #$8 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 3)); /* 0x0B9A52 lsr.w #$3 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] +
               rd16(m, 0x000B9AFCu +
                    (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 2u))); /* 0x0B9A54 */
    wr16(m, a5 - 0x0868u, (uint16_t)r->d[0]);      /* 0x0B9A5C move.w d0,-$868(a5) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x6104u)); /* 0x0B9A60 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] << 3)); /* 0x0B9A64 lsl.w #$3 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x085Cu)); /* 0x0B9A66 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] +
                                           (uint16_t)r->d[1])); /* 0x0B9A6A add.w */
    r->d[0] = set_word(r->d[0], rd16(m, 0x000B9A9Cu +
               (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u)); /* 0x0B9A6C */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a5 - 0x60D6u)) { /* 0x0B9A74 ble */
        push_long(m, r, 0x0B9A7Eu);                /* 0x0B9A7A bsr.w $b9c36 */
        (void)Ea_0B9C36(m, r);
    }

tail:
    if ((int16_t)rd16(m, a5 - 0x085Cu) < (int16_t)0x0006) { /* 0x0B9A7E cmpi.w #$6 ; bge */
        wr16(m, a5 - 0x086Au,
             (uint16_t)(rd16(m, a5 - 0x086Au) + 1u)); /* 0x0B9A86 addq.w #$1 */
        if ((int16_t)rd16(m, a5 - 0x086Au) >= (int16_t)0x0708) { /* 0x0B9A8A blt */
            wr16(m, a5 - 0x086Au, 0u);             /* 0x0B9A92 clr.w -$86a(a5) */
            wr16(m, a5 - 0x085Cu,
                 (uint16_t)(rd16(m, a5 - 0x085Cu) + 1u)); /* 0x0B9A96 addq.w #$1 */
        }
    }
    r->a[7] = sp + 4u;                             /* 0x0B9A9A rts */
    return 0;
}
