/* ROM 0x047F9C: integrate an object's position by the per-frame delta at
 * A5-0x294C, convert the distance to the target (A4+0x3C) into a 16.16 speed
 * with 0x04BE18, project it along the heading with 0x048290, then derive the
 * two sprite rotation words A4+0x6E / A4+0x70 from the angle table at 0x48118
 * and the phase table at 0x48140.  Ends with a tail call into 0x02941E with
 * A0 = the continuation at 0x048018. */
#include "gl_auto.h"

int Gl_047F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t q, rem;
    uint16_t div;

    /* 0x047F9C move.l -$294c(a5), d0 ; 0x047FA0 add.l d0, $c(a4) */
    d0 = rd32(m, r->a[5] - 0x294Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);

    /* 0x047FA4 movea.l $3c(a4), a0 ; 0x047FA8 movem.l (a0), d0-d1 */
    r->a[0] = rd32(m, a4 + 0x3Cu);
    d0 = rd32(m, r->a[0] + 0u);
    d1 = rd32(m, r->a[0] + 4u);
    /* 0x047FAC movem.l $8(a4), d2-d3 ; 0x047FB2 sub.l d2, d0 ; 0x047FB4 sub.l d3, d1 */
    r->d[2] = rd32(m, a4 + 0x08u);
    r->d[3] = rd32(m, a4 + 0x0Cu);
    d0 -= r->d[2];
    d1 -= r->d[3];

    push_long(m, r, 0x047FBCu);                 /* 0x047FB6 jsr $4be18.l */
    r->d[0] = d0;
    r->d[1] = d1;
    Gl_04BE18(m, r);

    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[0]);     /* 0x047FBC move.w d0, $6c(a4) */
    wr32(m, a4 + 0x74u, r->d[1]);               /* 0x047FC0 move.l d1, $74(a4) */

    /* 0x047FC4 move.l $74(a4), d0 ; 0x047FC8 move.l $68(a4), d1 */
    r->d[0] = rd32(m, a4 + 0x74u);
    r->d[1] = rd32(m, a4 + 0x68u);
    push_long(m, r, 0x047FD0u);                 /* 0x047FCC jsr $48290(pc) */
    Gl_048290(m, r);

    d0 = r->d[0];
    d1 = r->d[1];

    /* 0x047FD2 mulu.w $62(a4), d0 */
    d0 = (uint32_t)(uint16_t)d0 * (uint32_t)rd16(m, a4 + 0x62u);
    d0 <<= 1;                                   /* 0x047FD6 lsl.l #1, d0 */
    d0 = (d0 << 16) | (d0 >> 16);               /* 0x047FD8 swap d0 */
    wr16(m, a4 + 0x6Eu, (uint16_t)d0);          /* 0x047FDA move.w d0, $6e(a4) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d0); /* 0x047FDE add.w d0, d0 */
    d0 = (uint32_t)(int32_t)(int16_t)d0;        /* 0x047FE0 ext.l d0 */

    /* 0x047FE2 move.l $64(a4), d1 ; 0x047FE6 sub.l d0, d1 */
    d1 = rd32(m, a4 + 0x64u) - d0;

    /* 0x047FE8 move.w $40(a4), d0 ; 0x047FEC subq.w #1, d0 ; 0x047FEE divu.w d0, d1 */
    div = (uint16_t)(rd16(m, a4 + 0x40u) - 1u);
    if (div != 0u) {
        q = d1 / div;
        rem = d1 % div;
        if (q <= 0xFFFFu) {
            d1 = (rem << 16) | q;
        }
    }

    /* 0x047FF0 subi.w #$2000, d1 ; 0x047FF4 andi.w #$3fff, d1 ; 0x047FF8 move.w d1, $70(a4) */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(((uint16_t)d1 - 0x2000u) & 0x3FFFu);
    wr16(m, a4 + 0x70u, (uint16_t)d1);

    /* 0x047FFC tst.w $42(a4) ; 0x048000 beq */
    if (rd16(m, a4 + 0x42u) != 0u) {
        wr16(m, a4 + 0x6Eu, (uint16_t)(0u - rd16(m, a4 + 0x6Eu))); /* 0x048002 neg.w */
        wr16(m, a4 + 0x70u, (uint16_t)(0u - rd16(m, a4 + 0x70u))); /* 0x048006 neg.w */
    }

    /* 0x04800A move.w $60(a4), d0 ; 0x04800E lea $48018(pc), a0 ; 0x048012 jmp $2941e.l */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x60u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = 0x00048018u;
    Gl_02941E(m, r);
    return 0;
}
