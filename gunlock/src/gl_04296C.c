/* ROM 0x04296C: spawn a "target/lock" marker object (type 0x3D) that follows the
   owner object A4, at most one every 4th frame; returns D0=1 when allocated. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate an effect object slot (stride 0x180) from the
   0x414208/0x418A08 pools; A1 = slot or 0, D7 preserved. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                                   /* 0x03A3B8 move.l d7,-(a7) */
    tog = (uint8_t)(~rd8(m, r->a[5] + 0x6209u));                /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, tog);
    d7w = 0x2Fu;
    if ((tog & 0x80u) == 0u) {                                  /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;
        for (;;) {
            if (rd16(m, a1) == 0u) {                            /* 0x03A3CA tst.w (a1) */
                break;
            }
            a1 += 0x180u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);                     /* 0x03A3D6 move.l (a7)+,d7 */
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        a1 = 0x00418A08u;
        for (;;) {
            a1 -= 0x180u;                                       /* 0x03A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u) {
                break;
            }
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);                                           /* 0x03A3FC move.w d3,(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);                               /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                               /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                                    /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                                    /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                                    /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x7FFu);                                /* 0x03A41C move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x7FFu);                                /* 0x03A422 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                                 /* 0x03A428 move.l (a7)+,d7 */
    r->a[1] = a1;
    r->a[7] += 8u;                                              /* 0x03A42A tst.l a1 ; rts */
    return 0;
}

int Gl_04296C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04296C movem.l d0-d4,-(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    /* 0x042970 move.b -$34ef(a5),d2 ; 0x042974 andi.b #$3,d2 ; 0x042978 beq.b $429a2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x34EFu);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | ((uint8_t)r->d[2] & 0x3u);
    if ((uint8_t)r->d[2] == 0u) {
        goto done;
    }
    /* 0x04297A clr.l d2 ; 0x04297C move.w #$3d,d3 ; 0x042980 move.b #$1,d4 */
    r->d[2] = 0u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x003Du;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | 0x01u;
    /* 0x042984 jsr $3a3b8.l */
    push_long(m, r, 0x0004298Au);
    sGl_03A3B8(m, r);
    /* 0x04298A beq.b $429a2 */
    if (r->a[1] == 0u) {
        goto done;
    }
    /* 0x04298C move.l a4,$60(a1) */
    wr32(m, r->a[1] + 0x60u, a4);
    /* 0x042990 sub.l $8(a4),d0 ; 0x042994 sub.l $c(a4),d1 */
    r->d[0] -= rd32(m, a4 + 0x08u);
    r->d[1] -= rd32(m, a4 + 0x0Cu);
    /* 0x042998 move.l d0,$64(a1) ; 0x04299C move.l d1,$68(a1) */
    wr32(m, r->a[1] + 0x64u, r->d[0]);
    wr32(m, r->a[1] + 0x68u, r->d[1]);
    /* 0x0429A0 moveq #$1,d0 */
    r->d[0] = 1u;

done:
    /* 0x0429A2 movem.l (a7)+,d0-d4 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                              /* 0x0429A6 rts */
    return 0;
}
