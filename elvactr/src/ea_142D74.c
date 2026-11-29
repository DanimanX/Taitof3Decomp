/* ROM 0x142D74: append one sprite record to the 8-slot ring A5+0x1D00.
 * A1 is the sprite template (A1+8 is its "live" selector, +0xA a frame index,
 * +0xE/+0x12 the x/y offsets), A0 the object whose +0x4E mode selects the
 * record table at 0x142DFE and the delay word at 0x14340A. The chosen delay
 * slot A5+0x1CF0+index*2 counts down first; when it fires, the record is built
 * at the front of the A5+0x1D00+index*4 list and the list head is re-pointed. */
#include "ea_auto.h"

/* Low word of a data register: .w operations leave the upper half alone. */
static uint16_t w_of(uint32_t v)
{
    return (uint16_t)v;
}

int Ea_142D74(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a1 = r->a[1], a4 = r->a[4], a5 = r->a[5];
    uint32_t a2, d3, d7;
    uint16_t d0, d1;

    if (rd16(m, a1 + 0x08u) == 0u)                     /* 0x142D74 tst.w $8(a1) ; beq.w */
        goto out;

    /* 0x142D7C move.w $4e(a0),d0 ; 0x142D80 movea.l $142dfe(pc,d0.w*4),a2 */
    d0 = rd16(m, r->a[0] + 0x004Eu);
    a2 = rd32(m, 0x00142DFEu + 4u * (uint32_t)(int32_t)(int16_t)d0);
    /* 0x142D88 move.w $80(pc,d0.w*2),d7: full-format PC-relative EA, so the
     * base is the first extension word 0x142D8A plus the word displacement 0x80. */
    d7 = (r->d[7] & 0xFFFF0000u)
         | (uint32_t)rd16(m, 0x00142E0Au + 2u * (uint32_t)(int32_t)(int16_t)d0);
    r->d[7] = d7;
    d3 = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, a1 + 0x0Au); /* 0x142D90 */
    r->d[3] = d3;
    d0 = rd16(m, a1 + 0x0Eu);                          /* 0x142D94 move.w $e(a1),d0 */
    d1 = rd16(m, a1 + 0x12u);                          /* 0x142D98 move.w $12(a1),d1 */

    if (rd16(m, a1 + 0x08u) == 1u) {                   /* 0x142D9C cmpi.w #$1 ; bne */
        d0 = (uint16_t)(d0 + rd16(m, a4 + 0x001Eu));   /* 0x142DA6 */
        d1 = (uint16_t)(d1 + rd16(m, a4 + 0x0022u));   /* 0x142DAA */
        d0 = (uint16_t)(d0 - 0x0008u);                 /* 0x142DAE subi.w #$8 */
        d1 = (uint16_t)(d1 - 0xFFC9u);                 /* 0x142DB2 subi.w #$ffc9 */
    }

    /* 0x142DB6 lea.l (a2,d3.w*8),a2 ; 0x142DBA move.l (a2)+,d3 */
    a2 += 8u * (uint32_t)(int32_t)(int16_t)w_of(d3);
    d3 = rd32(m, a2);
    a2 += 4u;
    d0 = (uint16_t)(d0 + rd16(m, a2));                 /* 0x142DBC add.w (a2)+,d0 */
    a2 += 2u;
    d1 = (uint16_t)(d1 + rd16(m, a2));                 /* 0x142DBE add.w (a2)+,d1 */
    a2 += 2u;
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));       /* 0x142DC0 */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));       /* 0x142DC4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[3] = d3;

    d7 = w_of(d7) & 0x0007u;                           /* 0x142DC8 andi.w #$7,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    a2 = a5 + 0x1CF0u;                                 /* 0x142DCC lea.l $1cf0(a5),a2 */
    a2 += 2u * (uint32_t)(int16_t)d7;                  /* 0x142DD0 lea.l (a2,d7.w*2),a2 */
    if (rd16(m, a2) == 0u) {                           /* 0x142DD4 tst.w ; beq */
        r->a[2] = a2;
        goto out;
    }
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));         /* 0x142DD8 subq.w #$1,(a2) */

    a2 = a5 + 0x1D00u;                                 /* 0x142DDA lea.l $1d00(a5),a2 */
    a2 += 4u * (uint32_t)(int16_t)d7;                  /* 0x142DDE lea.l (a2,d7.w*4),a2 */
    d7 = a2;                                           /* 0x142DE2 move.l a2,d7 */
    a2 = rd32(m, a2);                                  /* 0x142DE4 movea.l (a2),a2 */
    a2 -= 2u;                                          /* 0x142DE6 clr.w -(a2) */
    wr16(m, a2, 0u);
    a2 -= 2u;                                          /* 0x142DE8 move.w #$0,-(a2) */
    wr16(m, a2, 0u);
    a2 -= 2u;                                          /* 0x142DEC move.w d2,-(a2) */
    wr16(m, a2, w_of(r->d[2]));
    a2 -= 2u;                                          /* 0x142DEE move.w d1,-(a2) */
    wr16(m, a2, d1);
    a2 -= 2u;                                          /* 0x142DF0 move.w d0,-(a2) */
    wr16(m, a2, d0);
    a2 -= 2u;                                          /* 0x142DF2 clr.w -(a2) */
    wr16(m, a2, 0u);
    a2 -= 2u;                                          /* 0x142DF4 clr.w -(a2) */
    wr16(m, a2, 0u);
    a2 -= 4u;                                          /* 0x142DF6 move.l d3,-(a2) */
    wr32(m, a2, d3);
    wr32(m, d7, a2);                                   /* 0x142DF8 move.l a2,(d7.l) */
    r->a[2] = a2;
    r->d[7] = d7;

out:
    r->a[7] += 4u;                                     /* 0x142DFC rts */
    return 0;
}
