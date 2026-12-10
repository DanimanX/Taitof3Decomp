/* ROM 0x099DBA: derive the object's two scroll offsets from A3 and issue its two tile-layer draw calls, optionally allocating a 0x3A606 slot first. */
#include "gl_auto.h"

static int sGl_03A606(const f3mem_t *m, f3regs_t *r);

int Gl_099DBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* ---- first offset pair, layer descriptor $C3102 ---- */
    /* 099DBA move.w $6(a3),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[3] + 0x0006u);
    /* 099DBE lsr.w #$4,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0xFFFFu) >> 4);
    /* 099DC0 andi.w #$3ff,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 0x03FFu);
    /* 099DC4 move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    /* 099DC6 jsr $a454.l */
    push_long(m, r, 0x00099DCCu);
    Gl_00A454(m, r);
    /* 099DCC asr.l #$2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    /* 099DCE move.l d0,d2 */
    r->d[2] = r->d[0];
    /* 099DD0 asr.l #$1,d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 1);
    /* 099DD2 add.l d2,d0 */
    r->d[0] += r->d[2];
    /* 099DD4 asr.l #$3,d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 3);
    /* 099DD6 add.l d0,d2 */
    r->d[2] += r->d[0];
    /* 099DD8 neg.l d2 */
    r->d[2] = (uint32_t)(0u - r->d[2]);
    /* 099DDA clr.b d2 */
    r->d[2] &= 0xFFFFFF00u;
    /* 099DDC move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    /* 099DDE jsr $a3f6.l */
    push_long(m, r, 0x00099DE4u);
    Gl_00A3F6(m, r);
    /* 099DE4 asr.l #$2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    /* 099DE6 move.l d0,d3 */
    r->d[3] = r->d[0];
    /* 099DE8 asr.l #$1,d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 1);
    /* 099DEA add.l d3,d0 */
    r->d[0] += r->d[3];
    /* 099DEC asr.l #$3,d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 3);
    /* 099DEE add.l d0,d3 */
    r->d[3] += r->d[0];
    /* 099DF0 neg.l d3 */
    r->d[3] = (uint32_t)(0u - r->d[3]);
    /* 099DF2 clr.b d3 */
    r->d[3] &= 0xFFFFFF00u;
    /* 099DF4 add.l $18(a3),d2 */
    r->d[2] += rd32(m, r->a[3] + 0x0018u);
    /* 099DF8 add.l $1c(a3),d3 */
    r->d[3] += rd32(m, r->a[3] + 0x001Cu);
    /* 099DFC move.l d2,d0 */
    r->d[0] = r->d[2];
    /* 099DFE move.l d3,d1 */
    r->d[1] = r->d[3];
    /* 099E00 move.l $20(a3),d2 */
    r->d[2] = rd32(m, r->a[3] + 0x0020u);
    /* 099E04 subi.l #$100,d2 */
    r->d[2] -= 0x0100u;
    /* 099E0A move.w $6(a3),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[3] + 0x0006u);
    /* 099E0E lsr.w #$4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) >> 4);
    /* 099E10 addi.w #$10,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] + 0x0010u) & 0xFFFFu);
    /* 099E14 andi.w #$3ff,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x03FFu);
    /* 099E18 lsr.w #$5,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) >> 5);
    /* 099E1A lea.l $c3102.l,a0 */
    r->a[0] = 0x000C3102u;
    /* 099E20 movem.l d0-d2,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    /* 099E24 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[4] + 0x0046u);
    /* 099E28 jsr $2b28c.l */
    push_long(m, r, 0x00099E2Eu);
    Gl_02B28C(m, r);
    /* 099E2E movem.l (a7),d0-d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    /* 099E32 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[4] + 0x0046u);
    /* 099E36 jsr $29b76.l */
    push_long(m, r, 0x00099E3Cu);
    Gl_029B76(m, r);
    /* 099E3C movem.l (a7)+,d0-d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    /* 099E40 tst.w $94(a4) ; 099E44 beq.b $99e78 */
    if (rd16(m, r->a[4] + 0x0094u) == 0u)
        goto l_99E78;
    /* 099E46 move.b $1(a3),d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint32_t)rd8(m, r->a[3] + 0x0001u);
    /* 099E4A andi.b #$3,d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (r->d[3] & 0x00000003u);
    /* 099E4E cmpi.b #$3,d3 ; 099E52 bne.b $99e78 */
    if ((r->d[3] & 0xFFu) != 3u)
        goto l_99E78;
    /* 099E54 addi.l #$200,d2 */
    r->d[2] += 0x0200u;
    /* 099E5A move.w #$42,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0042u;
    /* 099E5E moveq #$0,d4 */
    r->d[4] = 0u;
    /* 099E60 jsr $3a606.l */
    push_long(m, r, 0x00099E66u);
    sGl_03A606(m, r);
    /* 099E66 beq.b $99e78 -- Z comes from the helper's final tst.l a1 */
    if (r->a[1] == 0u)
        goto l_99E78;
    /* 099E68 clr.l $18(a1) */
    wr32(m, r->a[1] + 0x0018u, 0u);
    /* 099E6C move.l -$294c(a5),$1c(a1) */
    wr32(m, r->a[1] + 0x001Cu, rd32(m, r->a[5] - 0x294Cu));
    /* 099E72 move.l $30(a3),$20(a1) */
    wr32(m, r->a[1] + 0x0020u, rd32(m, r->a[3] + 0x0030u));

l_99E78:
    /* 099E78 tst.b $e(a3) ; 099E7C bne.w $99efe */
    if (rd8(m, r->a[3] + 0x000Eu) != 0u)
        goto l_99EFE;

    /* ---- mirror offset pair, layer descriptor $C3244 ---- */
    /* 099E80 move.w $6(a3),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[3] + 0x0006u);
    /* 099E84 lsr.w #$4,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0xFFFFu) >> 4);
    /* 099E86 andi.w #$3ff,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 0x03FFu);
    /* 099E8A move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    /* 099E8C jsr $a454.l */
    push_long(m, r, 0x00099E92u);
    Gl_00A454(m, r);
    /* 099E92 asr.l #$2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    /* 099E94 move.l d0,d2 */
    r->d[2] = r->d[0];
    /* 099E96 asr.l #$3,d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 3);
    /* 099E98 add.l d2,d0 */
    r->d[0] += r->d[2];
    /* 099E9A asr.l #$1,d2 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 1);
    /* 099E9C add.l d0,d2 */
    r->d[2] += r->d[0];
    /* 099E9E clr.b d2 */
    r->d[2] &= 0xFFFFFF00u;
    /* 099EA0 move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    /* 099EA2 jsr $a3f6.l */
    push_long(m, r, 0x00099EA8u);
    Gl_00A3F6(m, r);
    /* 099EA8 asr.l #$2,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    /* 099EAA move.l d0,d3 */
    r->d[3] = r->d[0];
    /* 099EAC asr.l #$3,d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 3);
    /* 099EAE add.l d3,d0 */
    r->d[0] += r->d[3];
    /* 099EB0 asr.l #$1,d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 1);
    /* 099EB2 add.l d0,d3 */
    r->d[3] += r->d[0];
    /* 099EB4 clr.b d3 */
    r->d[3] &= 0xFFFFFF00u;
    /* 099EB6 add.l $18(a3),d2 */
    r->d[2] += rd32(m, r->a[3] + 0x0018u);
    /* 099EBA add.l $1c(a3),d3 */
    r->d[3] += rd32(m, r->a[3] + 0x001Cu);
    /* 099EBE move.l d2,d0 */
    r->d[0] = r->d[2];
    /* 099EC0 move.l d3,d1 */
    r->d[1] = r->d[3];
    /* 099EC2 move.l $20(a3),d2 */
    r->d[2] = rd32(m, r->a[3] + 0x0020u);
    /* 099EC6 subi.l #$100,d2 */
    r->d[2] -= 0x0100u;
    /* 099ECC move.w $8(a3),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[3] + 0x0008u);
    /* 099ED0 lsr.w #$4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) >> 4);
    /* 099ED2 addi.w #$10,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] + 0x0010u) & 0xFFFFu);
    /* 099ED6 andi.w #$3ff,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x03FFu);
    /* 099EDA lsr.w #$5,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) >> 5);
    /* 099EDC lea.l $c3244.l,a0 */
    r->a[0] = 0x000C3244u;
    /* 099EE2 movem.l d0-d2,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    /* 099EE6 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[4] + 0x0046u);
    /* 099EEA jsr $2b310.l */
    push_long(m, r, 0x00099EF0u);
    Gl_02B310(m, r);
    /* 099EF0 movem.l (a7)+,d0-d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 099EF4 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[4] + 0x0046u);
    /* 099EF8 jsr $29bd8.l */
    push_long(m, r, 0x00099EFEu);
    Gl_029BD8(m, r);

l_99EFE:
    /* 099EFE move.l $18(a3),d0 */
    r->d[0] = rd32(m, r->a[3] + 0x0018u);
    /* 099F02 move.l $1c(a3),d1 */
    r->d[1] = rd32(m, r->a[3] + 0x001Cu);
    /* 099F06 move.l $20(a3),d2 */
    r->d[2] = rd32(m, r->a[3] + 0x0020u);
    /* 099F0A move.w $6(a3),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[3] + 0x0006u);
    /* 099F0E lsr.w #$4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) >> 4);
    /* 099F10 addi.w #$10,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] + 0x0010u) & 0xFFFFu);
    /* 099F14 andi.w #$3ff,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x03FFu);
    /* 099F18 lsr.w #$5,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) >> 5);
    /* 099F1A lea.l $c3184.l,a0 */
    r->a[0] = 0x000C3184u;
    /* 099F20 movem.l d0-d2,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    /* 099F24 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[4] + 0x0046u);
    /* 099F28 jsr $2b310.l */
    push_long(m, r, 0x00099F2Eu);
    Gl_02B310(m, r);
    /* 099F2E movem.l (a7)+,d0-d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 099F32 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[4] + 0x0046u);
    /* 099F36 jsr $29bd8.l */
    push_long(m, r, 0x00099F3Cu);
    Gl_029BD8(m, r);

    /* 099F3C rts */
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x03A606: allocate one of the 48 x 0x80-byte slots of the 0x41C608..0x41DE08
 * ring (scan direction picked by the toggle byte at A5+0x620D) and initialise it;
 * A1 gets the slot, or 0 when the ring is full. */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3];
    uint32_t d7 = r->d[7];
    uint8_t nb;
    int i;

    /* 03A606 move.l d7,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], d7);

    /* 03A608 not.b $620d(a5) */
    nb = (uint8_t)~rd8(m, r->a[5] + 0x620Du);
    wr8(m, r->a[5] + 0x620Du, nb);

    if (nb & 0x80u) {
        /* 03A60C bmi.b $3a62c */
        /* 03A62C lea.l $41de08.l,a1 ; 03A632 move.w #$2f,d7 */
        r->a[1] = 0x0041DE08u;
        r->d[7] = 0x002Fu;
        for (i = 0; i < 48; i++) {
            r->a[1] -= 0x80u;                     /* 03A636 lea.l -$80(a1),a1 */
            if (rd16(m, r->a[1]) == 0u)           /* 03A63A tst.w (a1) */
                goto l_alloc;                     /* 03A63C beq.b $3a64a */
        }
    } else {
        /* 03A60E lea.l $41c608.l,a1 ; 03A614 move.w #$2f,d7 */
        r->a[1] = 0x0041C608u;
        r->d[7] = 0x002Fu;
        for (i = 0; i < 48; i++) {
            if (rd16(m, r->a[1]) == 0u)           /* 03A618 tst.w (a1) */
                goto l_alloc;                     /* 03A61A beq.b $3a64a */
            r->a[1] += 0x80u;                     /* 03A61C lea.l $80(a1),a1 */
        }
    }

    /* 03A624 move.l (a7)+,d7 ; 03A626 suba.l a1,a1 ; 03A628 tst.l a1 ; rts */
    r->d[7] = d7;
    r->a[7] = sp + 4u;
    r->a[1] = 0u;
    return 0;

l_alloc:
    /* 03A64A move.w d3,(a1) */
    wr16(m, r->a[1], (uint16_t)d3);
    /* 03A64C move.l $ee66(a16,d3.w*4),$4(a1) */
    wr32(m, r->a[1] + 0x04u,
         rd32(m, r->a[6] + 0xEE66u + ((uint32_t)(int32_t)(int16_t)d3 * 4u)));
    /* 03A654 movem.l d0-d2,$8(a1) */
    wr32(m, r->a[1] + 0x08u, r->d[0]);
    wr32(m, r->a[1] + 0x0Cu, r->d[1]);
    wr32(m, r->a[1] + 0x10u, r->d[2]);
    /* 03A65A move.l d4,$40(a1) */
    wr32(m, r->a[1] + 0x40u, r->d[4]);
    /* 03A65E clr.l $3c(a1) */
    wr32(m, r->a[1] + 0x3Cu, 0u);
    /* 03A662 clr.w $34(a1) */
    wr16(m, r->a[1] + 0x34u, 0u);
    /* 03A666 clr.w $3a(a1) */
    wr16(m, r->a[1] + 0x3Au, 0u);
    /* 03A66A move.w #$7ff,$24(a1) */
    wr16(m, r->a[1] + 0x24u, 0x07FFu);
    /* 03A670 move.w #$7ff,$26(a1) */
    wr16(m, r->a[1] + 0x26u, 0x07FFu);
    /* 03A676 move.l (a7)+,d7 ; 03A678 tst.l a1 ; rts */
    r->d[7] = d7;
    r->a[7] = sp + 4u;
    return 0;
}
