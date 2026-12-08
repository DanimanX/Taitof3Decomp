/* ROM 0x073F24: per-frame step of the falling/shooting object at A3: decay the
 * A3+0x1C timer by 0x10 (floor 0), integrate the velocity, and every fourth
 * frame (byte A4+0x73 & 3 == 0) try to spawn a projectile at
 * (A3+8 + scrollX<<5, A3+0xC - scrollY<<5, A3+0x10) through 0x03A606; when the
 * spawn succeeds its velocity/position slots A1+0x18/0x1C/0x20 are cleared.
 * Finally tail-jumps to 0x029BD8 with A0 = 0x0C3972. */
#include "gl_auto.h"

/* 0x03A606: allocate one of the 0x30 0x80-byte spawn records, walking
 * 0x41C608 upward or 0x41DE08 downward depending on the toggled byte at
 * A5+0x620D; fills the record from D0-D4 and D3's table entry. Returns with
 * A1 = the record (Z clear) or A1 = 0 (Z set). D7 is preserved. */
static int s03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);                     /* 0x03A606 move.l d7,-(a7) */
    /* 0x03A608 not.b $620d(a5) ; 0x03A60C bmi.b $3a62c (N of the new byte) */
    nb = (uint8_t)~rd8(m, a5 + 0x620Du);
    wr8(m, a5 + 0x620Du, nb);
    if ((nb & 0x80u) != 0u) {
        /* 0x03A62C lea.l $41de08.l,a1 ; 0x03A632 move.w #$2f,d7 */
        r->a[1] = 0x0041DE08u;
        d7 = 0x002Fu;
        for (;;) {
            r->a[1] -= 0x80u;                     /* 0x03A636 lea.l -$80(a1),a1 */
            if (rd16(m, r->a[1]) == 0u)           /* 0x03A63A tst.w (a1) ; beq */
                goto found;
            d7 = (uint16_t)(d7 - 1u);             /* 0x03A63E dbra d7,$3a636 */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        /* 0x03A60E lea.l $41c608.l,a1 ; 0x03A614 move.w #$2f,d7 */
        r->a[1] = 0x0041C608u;
        d7 = 0x002Fu;
        for (;;) {
            if (rd16(m, r->a[1]) == 0u)           /* 0x03A618 tst.w (a1) ; beq */
                goto found;
            r->a[1] += 0x80u;                     /* 0x03A61C lea.l $80(a1),a1 */
            d7 = (uint16_t)(d7 - 1u);             /* 0x03A620 dbra d7,$3a618 */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    /* 0x03A624 / 0x03A642 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;                                /* rts */
    return 0;                                     /* Z set: no record */

found:
    /* 0x03A64A move.w d3,(a1) */
    wr16(m, r->a[1], (uint16_t)r->d[3]);
    /* 0x03A64C move.l $ee66(a16,d3.w*4),$4(a1)  (long table at 0x0394B4) */
    wr32(m, r->a[1] + 4u,
         rd32(m, 0x0394B4u + (uint32_t)(uint16_t)r->d[3] * 4u));
    /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, r->a[1] + 0x08u, r->d[0]);
    wr32(m, r->a[1] + 0x0Cu, r->d[1]);
    wr32(m, r->a[1] + 0x10u, r->d[2]);
    /* 0x03A65A move.l d4,$40(a1) ; 0x03A65E clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 0x03A662 clr.w $34(a1) ; 0x03A666 clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 0x03A66A move.w #$7ff,$24(a1) ; 0x03A670 move.w #$7ff,$26(a1) */
    wr16(m, r->a[1] + 0x24u, 0x07FFu);
    wr16(m, r->a[1] + 0x26u, 0x07FFu);
    /* 0x03A676 move.l (a7)+,d7 ; 0x03A678 tst.l a1 ; 0x03A67A rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    (void)sp;
    return 1;                                     /* Z clear: record at A1 */
}

int Gl_073F24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, d2;

    /* 0x073F24 subi.l #$10,$1c(a3) ; 0x073F2C bpl.b $73f32 ; 0x073F2E clr.l */
    d0 = rd32(m, a3 + 0x001Cu) - 0x00000010u;
    wr32(m, a3 + 0x001Cu, d0);
    if ((d0 & 0x80000000u) != 0u)
        wr32(m, a3 + 0x001Cu, 0u);

    /* 0x073F32 movem.l $14(a3),d0-d2 ; 0x073F38..0x073F40 add.l dn,$n(a3) */
    d0 = rd32(m, a3 + 0x0014u);
    d1 = rd32(m, a3 + 0x0018u);
    d2 = rd32(m, a3 + 0x001Cu);
    wr32(m, a3 + 0x0008u, rd32(m, a3 + 0x0008u) + d0);
    wr32(m, a3 + 0x000Cu, rd32(m, a3 + 0x000Cu) + d1);
    wr32(m, a3 + 0x0010u, rd32(m, a3 + 0x0010u) + d2);

    /* 0x073F44 move.b $73(a4),d0 ; 0x073F48 andi.w #$3,d0 ; 0x073F4C bne */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0073u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x0003u);
    if ((r->d[0] & 0xFFFFu) != 0u)
        goto L73F84;

    /* 0x073F4E moveq #$0,d0 ; 0x073F50 move.b -$7f0a(a5),d0 ; 0x073F54 lsl.w #5 */
    r->d[0] = (uint16_t)rd8(m, a5 - 0x7F0Au) << 5;
    /* 0x073F56 moveq #$0,d1 ; 0x073F58 move.b -$7f09(a5),d1 ; 0x073F5C lsl.w #5 */
    /* 0x073F5E neg.l d1 */
    d1 = (uint32_t)(-(int32_t)((uint16_t)rd8(m, a5 - 0x7F09u) << 5));
    r->d[1] = d1;
    /* 0x073F60 add.l $8(a3),d0 ; 0x073F64 add.l $c(a3),d1 ; 0x073F68 move.l $10(a3),d2 */
    r->d[0] = r->d[0] + rd32(m, a3 + 0x0008u);
    r->d[1] = r->d[1] + rd32(m, a3 + 0x000Cu);
    r->d[2] = rd32(m, a3 + 0x0010u);
    /* 0x073F6C moveq #$1e,d3 ; 0x073F6E moveq #$0,d4 */
    r->d[3] = 0x0000001Eu;
    r->d[4] = 0u;
    /* 0x073F70 jsr $3a606.l ; 0x073F76 beq.b $73f84 */
    push_long(m, r, 0x073F76u);
    if (s03A606(m, r) == 0)
        goto L73F84;
    /* 0x073F78 clr.l $18(a1) ; 0x073F7C clr.l $1c(a1) ; 0x073F80 clr.l $20(a1) */
    {
        uint32_t a1 = r->a[1];
        wr32(m, a1 + 0x18u, 0u);
        wr32(m, a1 + 0x1Cu, 0u);
        wr32(m, a1 + 0x20u, 0u);
    }

L73F84:
    /* 0x073F84 lea.l $c3972.l,a0 ; 0x073F8A movem.l $8(a3),d0-d2 */
    r->a[0] = 0x000C3972u;
    r->d[0] = rd32(m, a3 + 0x0008u);
    r->d[1] = rd32(m, a3 + 0x000Cu);
    r->d[2] = rd32(m, a3 + 0x0010u);
    /* 0x073F90 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    /* 0x073F94 moveq #$0,d5 ; 0x073F96 move.b $2(a3),d5 */
    r->d[5] = rd8(m, a3 + 0x0002u);
    /* 0x073F9A jmp $29bd8.l */
    (void)sp;
    return Gl_029BD8(m, r);
}
