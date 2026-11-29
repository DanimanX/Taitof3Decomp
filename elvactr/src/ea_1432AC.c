/* ROM 0x1432AC: gravity step for the A4 object. The A4+0x1A velocity loses
 * 0x1000 per frame and is clamped at -0x40000; the whole velocity is added to
 * the A4+0x12 height. The A4+0x8 phase word counts down and, when it expires,
 * it reloads with 4 and spawns one particle through 0x143580 at
 * x = w(A4+0xA) + w(A4+0x12) + 0x40, y = 0.
 *
 *   1432AC  D0 = long(A4+0x1A) ; long(A4+0x1A) -= 0x1000 ;
 *           clamp at -0x40000 ; long(A4+0x12) += D0 (the pre-decrement value)
 *   1432D0  w(A4+0x8) -= 1 ; still positive -> rts
 *   1432D8  w(A4+0x8) = 4 ; push 0 and the x word ; bsr 0x143580
 */
#include "ea_auto.h"

/* ROM 0x143580: claim the first free 0x0A-byte slot of the A4+0x60 table and
 * fill it (state 1, type 4, y = w(A5+0x1C9E)-0x20, x = the pushed word). */
static void s_143580(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0, d0;
    uint16_t n;

    /* 0x143580 link.w a6,#$0 ; 0x143584 movem.l d0/a0,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 0u, r->d[0]);

    /* 0x143588 lea.l $60(a4),a0 ; 0x14358C move.w #$f,d0 */
    a0 = a4 + 0x60u;
    d0 = (r->d[0] & 0xFFFF0000u) | 0x000Fu;

    for (;;) {
        /* 0x143590 tst.w (a0) ; 0x143592 bne.w $1435bc ;
         * 0x1435BC lea.l $a(a0),a0 ; 0x1435C0 dbra d0,$143590 */
        if (rd16(m, a0) != 0u) {
            a0 += 0x0Au;
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
            if ((int16_t)(uint16_t)d0 >= 0)
                continue;
            break;
        }
        /* 0x143596 move.w #$1,(a0) ; 0x14359A move.w #$4,$2(a0) ;
         * 0x1435A0 move.w $8(a6),$4(a0) ; 0x1435B2 move.w $a(a6),$8(a0) */
        wr16(m, a0 + 0x00u, 1u);
        wr16(m, a0 + 0x02u, 4u);
        wr16(m, a0 + 0x04u, rd16(m, r->a[6] + 0x08u));
        wr16(m, a0 + 0x08u, rd16(m, r->a[6] + 0x0Au));
        /* 0x1435A6 move.w $1c9e(a5),d0 ; 0x1435AA addi.w #$ffe0,d0 ;
         * 0x1435AE move.w d0,$6(a0) */
        n = (uint16_t)(rd16(m, a5 + 0x1C9Eu) + 0xFFE0u);
        d0 = (d0 & 0xFFFF0000u) | n;
        wr16(m, a0 + 0x06u, n);
        break;
    }

    /* 0x1435C4 movem.l (a7)+,d0/a0 ; 0x1435C8 unlk a6 ; 0x1435CA rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[6] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;
}

int Ea_1432AC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0;
    uint16_t w;

    /* 0x1432AC move.l $1a(a4),d0 ; 0x1432B0 addi.l #$fffff000,$1a(a4) ;
     * 0x1432B8 cmpi.l #$fffc0000,$1a(a4) ; 0x1432C0 bge.w $1432cc ;
     * 0x1432C4 move.l #$fffc0000,$1a(a4) */
    d0 = rd32(m, a4 + 0x1Au);
    r->d[0] = d0;
    wr32(m, a4 + 0x1Au, d0 - 0x1000u);
    if ((int32_t)rd32(m, a4 + 0x1Au) < (int32_t)0xFFFC0000u)
        wr32(m, a4 + 0x1Au, 0xFFFC0000u);

    /* 0x1432CC add.l d0,$12(a4) ; 0x1432D0 subq.w #$1,$8(a4) ;
     * 0x1432D4 bgt.w $1432f6 */
    wr32(m, a4 + 0x12u, rd32(m, a4 + 0x12u) + d0);
    w = (uint16_t)(rd16(m, a4 + 0x08u) - 1u);
    wr16(m, a4 + 0x08u, w);
    if ((int16_t)w > 0) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x1432D8 move.w #$4,$8(a4) ; 0x1432DE move.w $a(a4),d0 ;
     * 0x1432E2 add.w $12(a4),d0 ; 0x1432E6 addi.w #$40,d0 ;
     * 0x1432EA move.w #$0,-(a7) ; 0x1432EE move.w d0,-(a7) ;
     * 0x1432F0 bsr.w $143580 ; 0x1432F4 addq.w #$4,a7 */
    wr16(m, a4 + 0x08u, 4u);
    w = (uint16_t)(rd16(m, a4 + 0x0Au) + rd16(m, a4 + 0x12u));
    w = (uint16_t)(w + 0x0040u);
    d0 = (d0 & 0xFFFF0000u) | w;
    r->d[0] = d0;
    push_word(m, r, 0u);
    push_word(m, r, w);
    push_long(m, r, 0x001432F4u);
    s_143580(m, r);

    /* 0x1432F6 rts */
    r->a[7] = sp + 4u;
    return 0;
}
