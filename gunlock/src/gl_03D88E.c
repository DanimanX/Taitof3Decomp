/* ROM 0x03D88E: draw the fixed-width text field described by the 0x80-byte
 * record at A4+0x60 into the sprite list downward from A0. Each of the D7+1
 * slots has its own counters at A4+0x80; a slot whose word goes negative is
 * skipped. Live slots emit one 8-byte sprite taken from the per-column tables
 * at 0x3D860/0x3D861 (shape/offset by the slot counter, clamped to 6) and
 * 0x3D86E (per-column X), with the character of A3 mapped to a tile code.
 * A0 <= A1 (the pool limit from A5+0x6204) stops the walk. */
#include "gl_auto.h"

int Gl_03D88E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1, a2, a3;
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2 = r->d[2], d5 = r->d[5];
    uint16_t d6 = 0u, d7, w;
    int space;

    /* 0x03D88E move.l a6,-(a7) */
    sp -= 4u;
    wr32(m, sp, r->a[6]);

    /* 0x03D890 movea.l $6204(a5),a1 ; 0x03D894 lea.l $20(a1),a1 */
    a1 = rd32(m, a5 + 0x6204u) + 0x20u;
    /* 0x03D898 movea.l $60(a4),a3 ; 0x03D89C lea.l $80(a4),a2 */
    a3 = rd32(m, a4 + 0x60u);
    a2 = a4 + 0x80u;
    /* 0x03D8A0 move.w $68(a4),d7 ; 0x03D8A4 subq.w #$1,d7 */
    d7 = (uint16_t)(rd16(m, a4 + 0x68u) - 1u);
    /* 0x03D8A6 move.w $66(a4),d5 ; 0x03D8AA moveq #$0,d6 */
    d5 = (d5 & 0xFFFF0000u) | rd16(m, a4 + 0x66u);
    d6 = 0u;

    for (;;) {
        /* 0x03D8AC cmpa.l a1,a0 ; 0x03D8AE bls.w $3d9ac */
        if (a0 <= a1)
            goto end;

        /* 0x03D8B2 addq.w #$1,(a2)+ */
        w = (uint16_t)(rd16(m, a2) + 1u);
        wr16(m, a2, w);
        a2 += 2u;
        /* 0x03D8B4 bmi.w $3d946 */
        if (!(w & 0x8000u)) {
            /* 0x03D8B8 move.w -$2(a2),d2 ; 0x03D8BC cmpi.w #$6,d2 ; 0x03D8C0 bls.b $3d8c6 */
            d2 = (d2 & 0xFFFF0000u) | rd16(m, a2 - 2u);
            if ((uint16_t)d2 > 6u)
                d2 = (d2 & 0xFFFF0000u) | 6u;       /* 0x03D8C2 move.w #$6,d2 */
            /* 0x03D8C6 move.b $3d861(pc,d2.w*2),d1 ; 0x03D8CA ext.w d1 */
            d1 = (d1 & 0xFFFF0000u)
                 | (uint16_t)(int16_t)(int8_t)rd8(m, 0x0003D861u + (uint32_t)(uint16_t)d2 * 2u);
            /* 0x03D8CC move.b $3d860(pc,d2.w*2),d2 ; 0x03D8D0 andi.w #$ff,d2 */
            d2 = (d2 & 0xFFFF0000u)
                 | (uint16_t)rd8(m, 0x0003D860u + (uint32_t)(uint16_t)d2 * 2u);

            /* 0x03D8D4 subq.l #$8,a0 ; 0x03D8D6 move.w $46(a4),(a0) */
            a0 -= 8u;
            wr16(m, a0, rd16(m, a4 + 0x46u));
            /* 0x03D8DA move.w d5,d0 ; subq.w #$8,d0 ; andi.w #$fff,d0 ; move.w d0,-(a0) */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)d5;
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 8u);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d0);

            /* 0x03D8E4 move.w -$2(a2),d0 ; 0x03D8E8 cmpi.w #$d,d0 ; 0x03D8EC bls.b $3d8f6 */
            d0 = (d0 & 0xFFFF0000u) | rd16(m, a2 - 2u);
            if ((uint16_t)d0 > 0x0Du) {
                d0 = (d0 & 0xFFFF0000u) | 0x0Du;    /* 0x03D8EE move.w #$d,d0 */
                wr16(m, a2 - 2u, (uint16_t)d0);     /* 0x03D8F2 move.w d0,-$2(a2) */
            }
            /* 0x03D8F6 move.b $ff76(a16,d0.w),d0 ; 0x03D8FC ext.w d0 */
            d0 = (d0 & 0xFFFF0000u)
                 | (uint16_t)(int16_t)(int8_t)rd8(m, 0x0003D86Eu + (uint32_t)(uint16_t)d0);
            /* 0x03D8FE add.w $26(a4),d0 ; 0x03D902 add.w d1,d0 ; 0x03D904 andi.w #$fff,d0 */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x26u));
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + (uint16_t)d1);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
            /* 0x03D908 move.w d0,-(a0) ; 0x03D90A move.w d2,-(a0) */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d0);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d2);

            /* 0x03D90C moveq #$0,d0 ; 0x03D90E move.b (a3)+,d0 */
            d0 = (uint32_t)rd8(m, a3);
            a3 += 1u;
            space = 0;
            /* 0x03D910 cmpi.b #$41,d0 ; 0x03D914 bcs.b $3d920 */
            if ((uint8_t)d0 >= 0x41u) {
                /* 0x03D916 subi.b #$41,d0 ; 0x03D91A addi.w #$d9,d0 */
                d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x41u);
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x00D9u);
            } else if ((uint8_t)d0 == 0x20u) {
                d0 = 0u;                            /* 0x03D930 moveq #$0,d0 */
                space = 1;
            } else {
                /* 0x03D926 subi.b #$30,d0 ; 0x03D92A addi.w #$cf,d0 */
                d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x30u);
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x00CFu);
            }
            /* 0x03D934 tst.b $40(a4) ; 0x03D938 bne.b $3d93e ; 0x03D93A subi.w #$25,d0 */
            if (!space && rd8(m, a4 + 0x40u) == 0u)
                d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x25u);
            /* 0x03D93E move.w d0,-(a0) */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d0);

            /* 0x03D940 add.w $6a(a4),d5 ; 0x03D944 addq.w #$1,d6 */
            d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 + rd16(m, a4 + 0x6Au));
            d6 = (uint16_t)(d6 + 1u);
        }

        /* 0x03D946 dbra d7,$3d8ac */
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }

    /* 0x03D94A cmp.w $68(a4),d6 ; 0x03D94E bne.b $3d968 */
    if (d6 == rd16(m, a4 + 0x68u)) {
        /* 0x03D950 tst.b $40(a4) ; 0x03D954 bne.b $3d95e */
        if (rd8(m, a4 + 0x40u) == 0u) {
            /* 0x03D956 cmpi.w #$3c,$64(a4) ; 0x03D95C bcc.b $3d9ac */
            if (rd16(m, a4 + 0x64u) >= 0x3Cu)
                goto end;
        }
        /* 0x03D95E move.w $64(a4),d0 ; 0x03D962 andi.w #$8,d0 ; 0x03D966 beq.b $3d9ac */
        if ((rd16(m, a4 + 0x64u) & 8u) == 0u)
            goto end;
    }

    /* 0x03D968 subq.l #$8,a0 ; 0x03D96A move.w $46(a4),(a0) */
    a0 -= 8u;
    wr16(m, a0, rd16(m, a4 + 0x46u));
    /* 0x03D96E cmp.w $68(a4),d6 ; 0x03D972 beq.b $3d984 */
    if (d6 != rd16(m, a4 + 0x68u)) {
        /* 0x03D974 btst.b #$0,$65(a4) ; 0x03D97A bne.b $3d984 */
        if ((rd8(m, a4 + 0x65u) & 1u) == 0u) {
            /* 0x03D97C move.w $6a(a4),d0 ; 0x03D980 lsr.w #$1,d0 ; 0x03D982 sub.w d0,d5 */
            d5 = (d5 & 0xFFFF0000u)
                 | (uint16_t)((uint16_t)d5 - (uint16_t)(rd16(m, a4 + 0x6Au) >> 1));
        }
    }
    /* 0x03D984 move.w d5,d0 ; subq.w #$8,d0 ; andi.w #$fff,d0 ; move.w d0,-(a0) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 - 8u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d0);
    /* 0x03D98E move.w $26(a4),d0 ; subq.w #$8,d0 ; andi.w #$fff,d0 ; move.w d0,-(a0) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x26u) - 8u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x0FFFu);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)d0);
    /* 0x03D99A clr.w -(a0) */
    a0 -= 2u;
    wr16(m, a0, 0u);
    /* 0x03D99C tst.b $40(a4) ; bne.b $3d9a8 ; 0x03D9A2 move.w #$ce,-(a0) */
    a0 -= 2u;
    if (rd8(m, a4 + 0x40u) == 0u)
        wr16(m, a0, 0x00CEu);
    else
        wr16(m, a0, 0x00F5u);                       /* 0x03D9A8 move.w #$f5,-(a0) */

end:
    /* 0x03D9AC addq.w #$1,$64(a4) */
    wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) + 1u));
    /* 0x03D9B0 movea.l (a7)+,a6 ; 0x03D9B2 rts */
    r->a[6] = rd32(m, sp);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[5] = d5;
    r->d[6] = (uint32_t)d6;                      /* moveq #0 set the whole long */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] = sp + 8u;
    return 0;
}
