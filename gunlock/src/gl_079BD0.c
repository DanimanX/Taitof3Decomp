/* ROM 0x079BD0: per-frame tick of the A4 object in its "hovering" phase: bump
 * $60(A4), damage the hit points $36(A4) when $75(A4) is set (0x307F4), compute
 * the depth scale $44(A4) = 0x100 - 0x14000/($11(A4)+0x100), project through
 * 0x29F3A and then either the three A5-0x4724/0x4524/0x4124 sub-blocks
 * (0x079C8E, sign of $40(A4)) or 0x2B97C, cull outside the 0x1E0/0x240 window
 * and finally hand the lock-on slot to 0x3058A. */
#include "gl_auto.h"

static int sGl_079C8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x079C8E lea.l -$4724(a5),a1 ; 0x079C92 tst.b $30(a1) ; 0x079C96 beq.b $79ca2 */
    r->a[1] = a5 - 0x4724u;
    if (rd8(m, r->a[1] + 0x30u) != 0u) {
        /* 0x079C98 jsr $79ccc(pc) ; 0x079C9C jsr $2b394.l */
        push_long(m, r, 0x00079C9Cu);
        Gl_079CCC(m, r);
        push_long(m, r, 0x00079CA2u);
        Gl_02B394(m, r);
    }

    /* 0x079CA2 lea.l -$4524(a5),a1 ; 0x079CA6 tst.b $30(a1) ; 0x079CAA beq.b $79cb6 */
    r->a[1] = a5 - 0x4524u;
    if (rd8(m, r->a[1] + 0x30u) != 0u) {
        /* 0x079CAC jsr $79ccc(pc) ; 0x079CB0 jsr $2b58c.l */
        push_long(m, r, 0x00079CB0u);
        Gl_079CCC(m, r);
        push_long(m, r, 0x00079CB6u);
        Gl_02B58C(m, r);
    }

    /* 0x079CB6 lea.l -$4124(a5),a1 ; 0x079CBA tst.b $30(a1) ; 0x079CBE beq.b $79cca */
    r->a[1] = a5 - 0x4124u;
    if (rd8(m, r->a[1] + 0x30u) != 0u) {
        /* 0x079CC0 jsr $79ccc(pc) ; 0x079CC4 jmp $2b97c.l */
        push_long(m, r, 0x00079CC4u);
        Gl_079CCC(m, r);
        return Gl_02B97C(m, r);
    }

    r->a[7] = sp + 4u;                                 /* 0x079CCA rts */
    return 0;
}

int Gl_079BD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d4, d1;
    uint16_t w;
    int64_t num, den, q, rem;

    /* 0x079BD0 addq.w #$1,$60(a4) */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));

    /* 0x079BD4 tst.b $75(a4) ; 0x079BD8 bpl.b $79c02 */
    if ((int8_t)rd8(m, a4 + 0x75u) < 0) {
        /* 0x079BDA jsr $307f4.l : that entry is the 0x0307F8 body preceded by
         * "lea.l $3c(a4),a0", so A0 is set here and 0x0307F8 is called.
         * 0x079BE0 beq.b $79c02 (on the D1 word left by 0x03087C tst.w d1) */
        r->a[0] = a4 + 0x3Cu;
        push_long(m, r, 0x00079BE0u);
        if (Gl_0307F8(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[1] == 0u)
            goto tail_79C02;
        /* 0x079BE2 move.w d1,d0 ; 0x079BE4 andi.w #$3fff,d0 ;
         * 0x079BE8 sub.w d0,$36(a4) ; 0x079BEC bmi.w $79cf6 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[1] & 0x3FFFu);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u)
            return -1;   /* 0x079CF6 needs 0x30880/0xB562A/0x3A3B8/0x3A606/0x3CDCE (no capture reaches it yet, not counted) */
        /* 0x079BF0 tst.w -$7f62(a5) ; 0x079BF4 beq.b $79c02 */
        if (rd16(m, r->a[5] - 0x7F62u) == 0u)
            goto tail_79C02;
        /* 0x079BF6 move.w $46(a4),d3 ; 0x079BFA andi.w #$c0,d3 ;
         * 0x079BFE addq.w #$2,d3 ; 0x079C00 bra.b $79c06 */
        r->d[3] = (r->d[3] & 0xFFFF0000u)
                | (uint16_t)((rd16(m, a4 + 0x46u) & 0x00C0u) + 2u);
        goto blk_79C06;
    }

tail_79C02:
    /* 0x079C02 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);

blk_79C06:

    /* 0x079C06 move.l #$14000,d4 ; 0x079C0C move.w $11(a4),d1 ; 0x079C10 addi.w #$100,d1 ;
     * 0x079C14 divs.w d1,d4 ; 0x079C16 neg.w d4 ; 0x079C18 addi.w #$100,d4 ;
     * 0x079C1C bpl.b $79c20 ; 0x079C1E moveq #$0,d4 */
    d4 = 0x00014000u;
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x11u);
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 0x0100u);
    r->d[1] = d1;
    num = (int32_t)d4;
    den = (int16_t)(uint16_t)d1;
    if (den != 0) {
        q = num / den;
        if (q <= 32767 && q >= -32768) {
            rem = num - q * den;
            d4 = ((uint32_t)(uint16_t)(uint32_t)rem << 16) | ((uint32_t)q & 0xFFFFu);
        }
    }
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(0 - (int)(uint16_t)(d4 & 0xFFFFu));
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d4 & 0xFFFFu) + 0x0100u);
    if ((d4 & 0x00008000u) != 0u)
        d4 = 0u;
    r->d[4] = d4;
    wr16(m, a4 + 0x44u, (uint16_t)d4);                 /* 0x079C20 move.w d4,$44(a4) */

    /* 0x079C24 movem.l $8(a4),d0-d2 ; 0x079C2A lea.l $c2762.l,a0 ; 0x079C30 jsr $29f3a.l */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->a[0] = 0x000C2762u;
    push_long(m, r, 0x00079C36u);
    Gl_029F3A(m, r);

    /* 0x079C36 movem.w d0-d1,$24(a4) ; 0x079C3C tst.b $40(a4) ; 0x079C40 bpl.b $79c48 */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    if ((int8_t)rd8(m, a4 + 0x40u) < 0) {
        /* 0x079C42 jsr $79c8e(pc) ; 0x079C46 bra.b $79c58 */
        push_long(m, r, 0x00079C46u);
        sGl_079C8E(m, r);
    } else {
        /* 0x079C48 move.w #$60,d4 ; 0x079C4C movem.l $8(a4),d0-d2 ; 0x079C52 jsr $2b97c.l */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0060u;
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        push_long(m, r, 0x00079C58u);
        Gl_02B97C(m, r);
    }

    /* 0x079C58 move.w $24(a4),d0 ; 0x079C5C addi.w #$f0,d0 ; 0x079C60 cmpi.w #$1e0,d0 ;
     * 0x079C64 bhi.w $79fdc */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x00F0u);
    if ((uint16_t)r->d[0] > 0x01E0u)
        return -1;   /* 0x079FDC cull path (no capture reaches it yet, not counted) */

    /* 0x079C68 move.w $26(a4),d0 ; 0x079C6C addi.w #$120,d0 ; 0x079C70 cmpi.w #$240,d0 ;
     * 0x079C74 bhi.w $79fdc */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x0120u);
    if ((uint16_t)r->d[0] > 0x0240u)
        return -1;

    /* 0x079C78 tst.b $75(a4) ; 0x079C7C bmi.b $79c80 ; 0x079C7E rts */
    if ((int8_t)rd8(m, a4 + 0x75u) >= 0) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x079C80 move.w $44(a4),d4 ; 0x079C84 move.w #$5,d2 ; 0x079C88 jmp $3058a.l */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0005u;
    return Gl_03058A(m, r);
}
