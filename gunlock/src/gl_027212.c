/* ROM 0x027212: spawn player death explosion/debris objects via 0x03A342 */
#include "gl_auto.h"

/* ROM 0x03A342: allocate object slot in 0x413C08/0x418A08 pool and initialize fields */
static int sGl_03A342(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    /* 0x03A342 move.l d7,-(a7) */
    push_long(m, r, r->d[7]);
    /* 0x03A344 not.b $6209(a5) ; bmi.b $3a368 */
    tog = (uint8_t)(~rd8(m, r->a[5] + 0x6209u));
    wr8(m, r->a[5] + 0x6209u, tog);
    d7w = 0x33u;
    if ((tog & 0x80u) == 0u) {
        /* 0x03A34A lea.l $413c08.l,a1 ; move.w #$33,d7 */
        a1 = 0x00413C08u;
        for (;;) {
            /* 0x03A354 tst.w (a1) ; beq.b $3a386 */
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A358 lea.l $180(a1),a1 ; dbra d7,$3a354 */
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A360 move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        /* 0x03A368 lea.l $418a08.l,a1 ; move.w #$33,d7 */
        a1 = 0x00418A08u;
        for (;;) {
            /* 0x03A372 lea.l -$180(a1),a1 ; tst.w (a1) ; beq.b $3a386 */
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                break;
            }
            /* 0x03A37A dbra d7,$3a372 */
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                /* 0x03A37E move.l (a7)+,d7 ; suba.l a1,a1 ; tst.l a1 ; rts */
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    /* 0x03A386 move.w d3,(a1) ; move.l $3904c(pc,d3.w*4),$4(a1) */
    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    /* 0x03A390 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A396 move.l d4,$40(a1) ; clr.l $3c(a1) ; clr.w $34(a1) ; clr.w $3a(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A3A6 move.w #$7ff,$24(a1) ; move.w #$7ff,$26(a1) */
    wr16(m, a1 + 0x24u, 0x7FFu);
    wr16(m, a1 + 0x26u, 0x7FFu);
    /* 0x03A3B2 move.l (a7)+,d7 ; tst.l a1 ; rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = a1;
    r->a[7] += 8u;
    return 0;
}

int Gl_027212(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4, d0;
    uint8_t b;

    /* 0x027212 tst.w (a4) ; bne.b $2721e */
    if (rd16(m, r->a[4]) == 0u) {
        /* 0x027216 move.l #$40000,d4 */
        d4 = 0x00040000u;
    } else {
        /* 0x02721E move.l #$60000,d4 */
        d4 = 0x00060000u;
    }
    /* 0x027224 movem.l $8(a4),d0-d1 */
    r->d[0] = rd32(m, r->a[4] + 0x08u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    /* 0x02722A moveq #$0,d2 ; moveq #$a,d3 */
    r->d[2] = 0u;
    r->d[3] = 0xAu;
    /* 0x02722E cmpi.w #$3,-$5cee(a5) ; bcs.b $27238 ; moveq #$f,d3 */
    if (rd16(m, r->a[5] - 0x5CEEu) >= 3u) {
        r->d[3] = 0xFu;
    }
    /* 0x027238 move.b -$7f07(a5),d4 ; andi.b #$3,d4 */
    b = rd8(m, r->a[5] - 0x7F07u) & 3u;
    d4 = (d4 & 0xFFFFFF00u) | b;
    r->d[4] = d4;
    /* 0x027240 jsr $3a342.l */
    push_long(m, r, 0x00027246u);
    sGl_03A342(m, r);
    /* 0x027246 beq.b $2725c */
    if (r->a[1] != 0u) {
        /* 0x027248 move.l #$272b0,$28(a1) ; clr.l $20(a1) ; clr.l $18(a1) ; clr.l $1c(a1) */
        wr32(m, r->a[1] + 0x28u, 0x000272B0u);
        wr32(m, r->a[1] + 0x20u, 0u);
        wr32(m, r->a[1] + 0x18u, 0u);
        wr32(m, r->a[1] + 0x1Cu, 0u);
    }

    /* 0x02725C movem.l $8(a4),d0-d1 ; moveq #$0,d2 ; moveq #$d,d3 */
    r->d[0] = rd32(m, r->a[4] + 0x08u);
    r->d[1] = rd32(m, r->a[4] + 0x0Cu);
    r->d[2] = 0u;
    r->d[3] = 0xDu;
    /* 0x027266 move.b -$7f0a(a5),d4 ; andi.l #$1,d4 */
    r->d[4] = (uint32_t)(rd8(m, r->a[5] - 0x7F0Au) & 1u);
    /* 0x027270 jsr $3a342.l */
    push_long(m, r, 0x00027276u);
    sGl_03A342(m, r);
    /* 0x027276 beq.b $27298 */
    if (r->a[1] != 0u) {
        /* 0x027278 move.l #$2729a,$28(a1) */
        wr32(m, r->a[1] + 0x28u, 0x0002729Au);
        /* 0x027280 move.l -$2954(a5),d0 ; cmpi.l #$200,d0 ; ble.b $27292 ; move.l #$200,d0 */
        d0 = rd32(m, r->a[5] - 0x2954u);
        if ((int32_t)d0 > 0x200) {
            d0 = 0x200u;
        }
        /* 0x027292 neg.l d0 ; move.l d0,$1c(a1) */
        d0 = (uint32_t)(-(int32_t)d0);
        r->d[0] = d0;
        wr32(m, r->a[1] + 0x1Cu, d0);
    }

    /* 0x027298 rts */
    r->a[7] += 4u;
    return 0;
}
