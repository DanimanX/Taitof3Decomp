/* ROM 0x09073C: spawn child object (type 0x6C) via sGl_03A3B8 with D4=0, setting A1+0x60 = A4+0x60 and A4+0x150 = A1. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate slot from 0x414208/0x418A08 banks (0x180-byte step) and initialize from D3/D0-D2/D4 and ROM table 0x03904C. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7 = r->d[7];
    uint32_t a1;
    uint8_t b;
    int found = 0;
    unsigned i;

    push_long(m, r, d7);                        /* 0x03A3B8 move.l d7, -(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);         /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                    /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                       /* 0x03A3DE lea.l $418a08.l, a1 */
        for (i = 0u; i <= 0x2Fu; i++) {         /* 0x03A3E4 move.w #$2f, d7 */
            a1 -= 0x0180u;                      /* 0x03A3E8 lea.l -$180(a1), a1 */
            if (rd16(m, a1) == 0u) {            /* 0x03A3EC tst.w (a1) */
                found = 1;
                break;
            }
        }
    } else {                                    /* 0x03A3C0 (no capture reaches it yet, not counted) */
        a1 = 0x00414208u;
        for (i = 0u; i <= 0x2Fu; i++) {
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x0180u;
        }
    }

    if (found) {
        wr16(m, a1, (uint16_t)r->d[3]);         /* 0x03A3FC move.w d3, (a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 0x08u, r->d[0]);           /* 0x03A406 movem.l d0-d2, $8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C move.l d4, $40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C move.w #$7ff, $24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 move.w #$7ff, $26(a1) */
    } else {
        a1 = 0u;                                /* 0x03A3D8 (no capture reaches it yet, not counted) */
    }

    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                               /* 0x03A42A tst.l a1 */
    r->a[7] += 4u;                              /* 0x03A42C rts */
    return 0;
}

int Gl_09073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x150u, 0xFFFFFFFFu);          /* 0x09073C move.l #$ffffffff, $150(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x090744 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 0x006Cu);       /* 0x09074A move.w #$6c, d3 */
    r->d[4] = 0u;                               /* 0x09074E moveq #0, d4 */

    push_long(m, r, 0x00090756u);               /* 0x090750 jsr $3a3b8.l */
    sGl_03A3B8(m, r);

    if (r->a[1] != 0u) {                        /* 0x090756 beq.b $90764 */
        r->a[0] = a4 + 0x60u;                   /* 0x090758 lea.l $60(a4), a0 */
        wr32(m, r->a[1] + 0x60u, r->a[0]);      /* 0x09075C move.l a0, $60(a1) */
        wr32(m, a4 + 0x150u, r->a[1]);          /* 0x090760 move.l a1, $150(a4) */
    }
    r->a[7] += 4u;                              /* 0x090764 rts */
    return 0;
}
