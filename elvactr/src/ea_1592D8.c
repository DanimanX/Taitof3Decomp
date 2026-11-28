/* ROM 0x1592D8: emit the next tile of the A1 tile-run record into the A0
 * destination record, unless it would sit at or past the A4+0xC0 limit:
 *
 *   1592D8  a0 = long[A1+0x5AA]              (write cursor)
 *   1592DC  d0 = w[A1+0x5A8]                 (index into the offset table)
 *   1592E0  a2 = 0x1595DC (lea, PC+0x02FA)
 *   1592E6  d0 = w[a2 + d0.w*2]              (0x20,0x40,..,0xA0, -1 = done)
 *   1592EA  if d0 == -1 -> rts
 *   1592F2  if w[A4+0xC0] != 0x7FEF and w[A4+0x46] + d0 >= w[A4+0xC0]
 *           -> w[A1+0x5A8] = 5 ; rts          (0x159344)
 *   15930A  fill the 0x24-byte record at A0 and advance the cursor
 */
#include "ea_auto.h"

int Ea_1592D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a4 = r->a[4];
    uint32_t a0, d0;

    /* 0x1592D8 movea.l $5aa(a1),a0 */
    a0 = rd32(m, a1 + 0x5AAu);
    r->a[0] = a0;
    /* 0x1592DC move.w $5a8(a1),d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a1 + 0x5A8u);
    r->d[0] = d0;
    /* 0x1592E0 lea $1595dc(pc),a2 ; 0x1592E4 nop ; 0x1592E6 move.w (a2,d0.w*2),d0 */
    r->a[2] = 0x001595DCu;
    d0 = (d0 & 0xFFFF0000u) |
         (uint32_t)rd16(m, 0x001595DCu + (uint32_t)((int16_t)(uint16_t)d0 * 2));
    r->d[0] = d0;

    /* 0x1592EA cmpi.w #$ffff,d0 ; 0x1592EE beq.w $15934a */
    if ((uint16_t)d0 != 0xFFFFu) {
        /* 0x1592F2 cmpi.w #$7fef,$c0(a4) ; 0x1592F8 beq.w $15930a */
        if (rd16(m, a4 + 0xC0u) != 0x7FEFu) {
            /* 0x1592FC d1 = w[$46] ; 0x159300 add.w d0,d1 ;
             * 0x159302 cmp.w $c0(a4),d1 ; 0x159306 bge.w $159344 */
            uint32_t d1 = (uint32_t)(uint16_t)(rd16(m, a4 + 0x46u) + (uint16_t)d0);

            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            if ((int16_t)(uint16_t)d1 >= (int16_t)rd16(m, a4 + 0xC0u)) {
                wr16(m, a1 + 0x5A8u, 5u);      /* 0x159344 */
                r->a[7] += 4u;
                return 0;
            }
        }

        /* 0x15930A move.w d0,$2(a0) ; 0x15930E move.w #0,$6(a0) ;
         * 0x159314 move.w #$ffff,(a0) ; 0x159318 move.w #0,$12(a0) */
        wr16(m, a0 + 0x02u, (uint16_t)d0);
        wr16(m, a0 + 0x06u, 0u);
        wr16(m, a0, 0xFFFFu);
        wr16(m, a0 + 0x12u, 0u);

        /* 0x15931E a2 = long[A1+0x5A2] ; 0x159322 long[A0+0xE] = long[a2+2] ;
         * 0x159328 w[A0+0x16] = w[a2] */
        r->a[2] = rd32(m, a1 + 0x5A2u);
        wr32(m, a0 + 0x0Eu, rd32(m, r->a[2] + 0x02u));
        wr16(m, a0 + 0x16u, rd16(m, r->a[2]));

        /* 0x15932C addi.l #$24,$5aa(a1) ; 0x159334 addq.w #1,$5ae(a1) ;
         * 0x159338 addq.w #1,$5a8(a1) ; 0x15933C addi.w #$20,$76(a4) */
        wr32(m, a1 + 0x5AAu, rd32(m, a1 + 0x5AAu) + 0x24u);
        wr16(m, a1 + 0x5AEu, (uint16_t)(rd16(m, a1 + 0x5AEu) + 1u));
        wr16(m, a1 + 0x5A8u, (uint16_t)(rd16(m, a1 + 0x5A8u) + 1u));
        wr16(m, a4 + 0x76u, (uint16_t)(rd16(m, a4 + 0x76u) + 0x20u));
    }

    r->a[7] += 4u;                             /* 0x159342 / 0x15934A rts */
    return 0;
}
