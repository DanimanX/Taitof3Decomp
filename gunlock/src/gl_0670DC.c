/* ROM 0x0670DC: spawn object type 0x49 from A4+0xA0 (when A4+0x42 == 1) or fall through to 067100 (when A4+0x42 == 2). */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a free 0x180-byte object slot in 0x414208..0x418A07 and initialize type D3, coords D0-D2, param D4. */
static void gl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w;
    uint8_t tog;

    /* 0x03A3B8 move.l d7, -(a7) */
    push_long(m, r, r->d[7]);

    /* 0x03A3BA not.b $6209(a5) ; 0x03A3BE bmi.b $3a3de */
    tog = (uint8_t)(~rd8(m, a5 + 0x6209u));
    wr8(m, a5 + 0x6209u, tog);

    if ((int8_t)tog >= 0) {
        /* 0x03A3C0 lea.l $414208.l, a1 ; 0x03A3C6 move.w #$2f, d7 */
        a1 = 0x414208u;
        d7w = 0x2Fu;
        while (1) {
            /* 0x03A3CA tst.w (a1) ; 0x03A3CC beq.b $3a3fc */
            if (rd16(m, a1) == 0u) break;
            /* 0x03A3CE lea.l $180(a1), a1 ; 0x03A3D2 dbra d7, $3a3ca */
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3D6 move.l (a7)+, d7 ; 0x03A3D8 suba.l a1, a1 ; 0x03A3DC rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return;
            }
        }
    } else {
        /* 0x03A3DE lea.l $418a08.l, a1 ; 0x03A3E4 move.w #$2f, d7 */
        a1 = 0x418A08u;
        d7w = 0x2Fu;
        while (1) {
            /* 0x03A3E8 lea.l -$180(a1), a1 ; 0x03A3EC tst.w (a1) ; 0x03A3EE beq.b $3a3fc */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) break;
            /* 0x03A3F0 dbra d7, $3a3e8 */
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A3F4 move.l (a7)+, d7 ; 0x03A3F6 suba.l a1, a1 ; 0x03A3FA rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return;
            }
        }
    }

    /* 0x03A3FC move.w d3, (a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A3FE move.l $ec4c(pc, d3.w * 4), $4(a1) (PC full: base=0x03904C + d3.w*4) */
    wr32(m, a1 + 4u, rd32(m, 0x03904Cu + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0xCu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    /* 0x03A410..0x03A422 clr/init fields */
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);

    /* 0x03A428 move.l (a7)+, d7 ; 0x03A42A tst.l a1 ; 0x03A42C rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;
}

int Gl_0670DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t mode = rd8(m, a4 + 0x42u);

    /* 0x0670DC cmpi.b #$1, $42(a4) ; 0x0670E2 bne.b $67100 */
    if (mode == 1u) {
        /* 0x0670E4 movem.l $a0(a4), d0-d2 */
        uint32_t d0 = rd32(m, a4 + 0xA0u);
        uint32_t d1 = rd32(m, a4 + 0xA4u);
        uint32_t d2 = rd32(m, a4 + 0xA8u);
        /* 0x0670EA sub.l -$2964(a5), d1 */
        d1 -= rd32(m, a5 - 0x2964u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        /* 0x0670EE cmpi.l #$1000, d1 ; 0x0670F4 ble.b $67156 */
        if ((int32_t)d1 <= 0x1000) {
            r->a[7] += 4u;
            return 0;
        }
        /* 0x0670F6 moveq #$49, d3 ; 0x0670F8 move.l #$10000, d4 ; 0x0670FE bra.b $6714a */
        r->d[3] = 0x49u;
        r->d[4] = 0x10000u;
    } else if (mode == 2u) {
        /* 0x067100 cmpi.b #$2, $42(a4) ; 0x067106 bne.b $67156 */
        /* 0x067108 move.b -$7f0a(a5), d0 ; extb.l d0 ; asl.l #$6, d0 ; addi.l #$2000, d0 */
        uint8_t b0 = rd8(m, a5 - 0x7F0Au);
        int32_t d0 = ((int32_t)(int8_t)b0 << 6) + 0x2000;
        /* 0x067116 btst.b #$0, -$7f0a(a5) ; 0x06711C bne.b $67120 ; 0x06711E neg.l d0 */
        if ((b0 & 1u) == 0u) d0 = -d0;

        /* 0x067120 move.b -$7f09(a5), d1 ; extb.l d1 ; asl.l #$6, d1 */
        int32_t d1 = (int32_t)(int8_t)rd8(m, a5 - 0x7F09u) << 6;
        /* 0x067128 moveq #0, d2 ; move.w -$5cf0(a5), d2 ; neg.w d2 ; swap d2 ; asr.l #$7, d2 */
        uint16_t w = (uint16_t)(-(int16_t)rd16(m, a5 - 0x5CF0u));
        int32_t d2 = ((int32_t)w << 16) >> 7;
        /* 0x067134 add.l d2, d1 ; 0x067136 addi.l #$5800, d1 */
        d1 += d2 + 0x5800;

        r->d[0] = (uint32_t)d0;
        r->d[1] = (uint32_t)d1;
        /* 0x06713C move.l #$20000, d2 ; 0x067142 moveq #$49, d3 ; 0x067144 move.l #$40200, d4 */
        r->d[2] = 0x20000u;
        r->d[3] = 0x49u;
        r->d[4] = 0x40200u;
    } else {
        /* 0x067156 rts */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x06714A tst.w -$5ce2(a5) ; 0x06714E bne.b $67156 */
    if (rd16(m, a5 - 0x5CE2u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x067150 jmp $3a3b8.l */
    gl_03A3B8(m, r);
    return 0;
}
