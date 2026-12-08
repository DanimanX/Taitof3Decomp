/* ROM 0x074458: sub-state 1 of the 22-piece object at A4 (see 0x074334): decay
 * the A4+0x46 delay; when it runs out (or the target angle is outside the
 * ±0x30 window) chase A4+0x38 toward A4+0x42 through 0x04B70C, clamp the
 * distance A4+0x4A and re-project it through 0x04B638; otherwise walk the
 * angle back with +0x4A per frame up to the cap 3*(A5-0x5CF0)<<3 + 0x660.
 * Then integrate A4+0x60/0x64 into the position, copy it into the 22 pieces at
 * A4+0x70 (emitting them through 0x0258D8) and end with the 0x0100 command of
 * 0x02947A with A0 = 0x074580 (its own re-arm address). */
#include "gl_auto.h"

/* 0x04B638 leaves D2.b = D0.b and D3.w = D1.w (byte/word moves that keep the
 * upper bits). The accepted gl_04B638.c zeroes those upper bits, so the call is
 * wrapped here to restore the ROM's move.b / move.w semantics. */
static int s04B638(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t d2 = r->d[2], d3 = r->d[3];

    push_long(m, r, ret);
    if (Gl_04B638(m, r) < 0)
        return -1;
    r->d[2] = (d2 & 0xFFFFFF00u) | (r->d[2] & 0x000000FFu);
    r->d[3] = (d3 & 0xFFFF0000u) | (r->d[3] & 0x0000FFFFu);
    return 0;
}

int Gl_074458(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t sd0, sd1;
    uint16_t d7;

    /* 0x074458 subq.b #$1,$46(a4) ; 0x07445C bpl.w $74504 */
    wr8(m, a4 + 0x0046u, (uint8_t)(rd8(m, a4 + 0x0046u) - 1u));
    if ((rd8(m, a4 + 0x0046u) & 0x80u) == 0u)
        goto L74504;
    /* 0x074460 move.w #$2,$48(a4) */
    wr16(m, a4 + 0x0048u, 0x0002u);

    /* interior entry 0x074466 (state 2) falls through here */
    /* 0x074466 move.b $42(a4),d2 ; 0x07446A move.b d2,d0 ;
     * 0x07446C sub.b $38(a4),d0 ; 0x074470 addi.b #$18,d0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0042u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[2] - rd8(m, a4 + 0x0038u) + 0x18u);
    /* 0x074474 cmpi.b #$30,d0 ; 0x074478 bls.b $744b2 */
    if ((uint8_t)r->d[0] <= 0x30u)
        goto L744B2;

    /* 0x07447A move.b $38(a4),d0 ; 0x07447E move.b $41(a4),d1 ; jsr $4b70c */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x0041u);
    push_long(m, r, 0x074488u);
    if (Gl_04B70C(m, r) < 0)
        return -1;
    /* 0x074488 move.b d0,$38(a4) */
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);
    /* 0x07448C subi.w #$48,$4a(a4) ; 0x074492 cmpi.w #$1e0 ; 0x074498 bcc */
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) - 0x0048u));
    if (rd16(m, a4 + 0x004Au) < 0x01E0u)
        wr16(m, a4 + 0x004Au, 0x01E0u);            /* 0x07449A */
    /* 0x0744A0 move.w $4a(a4),d1 ; 0x0744A4 jsr $4b638 ; 0x0744AA movem.l d0-d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    if (s04B638(m, r, 0x0744AAu) < 0)
        return -1;
    wr32(m, a4 + 0x0060u, r->d[0]);
    wr32(m, a4 + 0x0064u, r->d[1]);
    goto L74504;                                   /* 0x0744B0 bra.b $74504 */

L744B2:
    /* 0x0744B2 move.w #$3,$48(a4) */
    wr16(m, a4 + 0x0048u, 0x0003u);

    /* interior entry 0x0744B8 (state 3) falls through here */
    /* 0x0744B8 move.b $38(a4),d0 ; 0x0744BC moveq #$1,d1 ; 0x0744BE move.b $42(a4),d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = 1u;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0042u);
    /* 0x0744C2 jsr $4b70c ; 0x0744C8 move.b d0,$38(a4) */
    push_long(m, r, 0x0744C8u);
    if (Gl_04B70C(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);

    /* interior entry 0x0744CC (A4+0x43 path) falls through here */
    /* 0x0744CC addi.w #$4a,$4a(a4) */
    wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + 0x004Au));
    /* 0x0744D2 move.w -$5cf0(a5),d1 ; 0x0744D6 add.w d1,$4a(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x5CF0u);
    wr16(m, a4 + 0x004Au,
         (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)r->d[1]));
    /* 0x0744DA lsl.w #$3,d1 ; 0x0744DC move.l d1,d2 ; 0x0744DE add.l d1,d1 ;
     * 0x0744E0 add.l d2,d1 ; 0x0744E2 addi.w #$660,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] << 3);
    r->d[2] = r->d[1];
    r->d[1] = r->d[1] + r->d[1];
    r->d[1] = r->d[1] + r->d[2];
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x0660u);
    /* 0x0744E6 cmp.w $4a(a4),d1 ; 0x0744EA bcc.b $744f0 ; 0x0744EC move.w d1,$4a(a4) */
    if ((uint16_t)r->d[1] < rd16(m, a4 + 0x004Au))
        wr16(m, a4 + 0x004Au, (uint16_t)r->d[1]);
    /* 0x0744F0 move.b $38(a4),d0 ; 0x0744F4 move.w $4a(a4),d1 ; jsr $4b638 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au);
    if (s04B638(m, r, 0x0744FEu) < 0)
        return -1;
    /* 0x0744FE movem.l d0-d1,$60(a4) */
    wr32(m, a4 + 0x0060u, r->d[0]);
    wr32(m, a4 + 0x0064u, r->d[1]);

L74504:
    /* 0x074504 movem.l $60(a4),d0-d1 ; 0x07450A add.l d0,$8(a4) ; 0x07450E add.l d1,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x0060u);
    r->d[1] = rd32(m, a4 + 0x0064u);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[1]);

    /* 0x074512 movem.l $8(a4),d0-d1 ; 0x074518 move.b $38(a4),d2 ;
     * 0x07451C movem.l d0-d2,$18(a4) */
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u);
    wr32(m, a4 + 0x0018u, r->d[0]);
    wr32(m, a4 + 0x001Cu, r->d[1]);
    wr32(m, a4 + 0x0020u, r->d[2]);

    d7 = (uint16_t)r->d[7];                        /* the count comes from entry */
    for (;;) {                                     /* 0x074522 */
        if (rd16(m, a3) == 0u) {
            /* 0x074526 tst.b $36(a4) ; 0x07452A bne.w $7456a */
            if (rd8(m, a4 + 0x0036u) != 0u)
                goto L7456A;
            /* 0x07452E st.b $36(a4) ; 0x074532 move.w #$ffff,(a3) */
            wr8(m, a4 + 0x0036u, 0xFFu);
            wr16(m, a3, 0xFFFFu);
        }
        /* 0x074536 movem.l $4(a3),d0-d1 ; 0x07453C move.b $2(a3),d2 */
        sd0 = rd32(m, a3 + 4u);
        sd1 = rd32(m, a3 + 8u);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a3 + 2u);
        /* 0x074540 move.l $18(a4),$4(a3) ; 0x074546 move.l $1c(a4),$8(a3) ;
         * 0x07454C move.b $23(a4),$2(a3) ; 0x074552 movem.l d0-d2,$18(a4) */
        wr32(m, a3 + 4u, rd32(m, a4 + 0x0018u));
        wr32(m, a3 + 8u, rd32(m, a4 + 0x001Cu));
        wr8(m, a3 + 2u, rd8(m, a4 + 0x0023u));
        wr32(m, a4 + 0x0018u, sd0);
        wr32(m, a4 + 0x001Cu, sd1);
        wr32(m, a4 + 0x0020u, r->d[2]);
        /* 0x074558 cmpi.w #$3,d7 ; 0x07455C bls.b $7456a */
        if (d7 > 0x0003u) {
            /* 0x07455E movem.l $4(a3),d0-d1 ; 0x074564 jsr $258d8 */
            r->d[0] = rd32(m, a3 + 4u);
            r->d[1] = rd32(m, a3 + 8u);
            push_long(m, r, 0x07456Au);
            if (Gl_0258D8(m, r) < 0)
                return -1;
        }
L7456A:
        /* 0x07456A lea.l $c(a3),a3 ; 0x07456E dbra d7,$74522 */
        a3 += 0x0Cu;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }

    /* 0x074572 move.w #$100,d0 ; 0x074576 lea.l $74580(pc),a0 ; 0x07457A jmp $2947a */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0100u;
    r->a[0] = 0x00074580u;
    r->a[3] = a3;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    return Gl_02947A(m, r);
}
