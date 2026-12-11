/* ROM 0x045498: spawn and attach the right-wing sub-object at A4+0x260, then run 0x0454D0. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180 object slot from the 0x414208 / 0x418A08
 * ring, seed it from D0-D2/D4 and the D3 entry-point table at 0x03904C.
 * Returns A1 = slot (0 when full); Z follows tst.l a1. */
static void alloc_obj_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0u;
    uint8_t b;
    uint16_t n;
    int found = 0;

    push_long(m, r, r->d[7]);                       /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);             /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                        /* 0x03A3BE bmi 0x03A3DE */
        a1 = 0x00418A08u;                           /* 0x03A3DE lea.l $418a08.l,a1 */
        n = 0x2Fu;                                  /* 0x03A3E4 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x180u;                           /* 0x03A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3EC tst.w (a1) ; beq */
            if (n == 0u) break;                     /* 0x03A3F0 dbra d7 */
            n--;
        }
    } else {
        a1 = 0x00414208u;                           /* 0x03A3C0 lea.l $414208.l,a1 */
        n = 0x2Fu;                                  /* 0x03A3C6 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u) { found = 1; break; } /* 0x03A3CA tst.w (a1) ; beq */
            if (n == 0u) break;                     /* 0x03A3D2 dbra d7 */
            n--;
            a1 += 0x180u;                           /* 0x03A3CE lea.l $180(a1),a1 */
        }
    }
    r->d[7] = rd32(m, r->a[7]);                     /* 0x03A3D6 / 0x03A3F4 move.l (a7)+,d7 */
    r->a[7] += 4u;
    if (!found) {
        a1 = 0u;                                    /* 0x03A3D8 / 0x03A3F6 suba.l a1,a1 */
    } else {
        wr16(m, a1, (uint16_t)r->d[3]);             /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
        wr32(m, a1 + 8u, r->d[0]);                  /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);               /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                    /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                    /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                    /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);               /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);               /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x03A3DC / 0x03A3FA / 0x03A42C rts */
}

int Gl_045498(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u) + 0x0000C200u;    /* 0x045498..0x04549E */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x0000D000u;    /* 0x045498..0x0454A4 */
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = 0x0000001Eu;                          /* 0x0454AA moveq #$1e,d3 */
    r->d[4] = 0x000C0000u;                          /* 0x0454AC move.l #$c0000,d4 */
    push_long(m, r, 0x000454B8u);                   /* 0x0454B2 jsr $3a3b8.l */
    alloc_obj_03A3B8(m, r);
    if (r->a[1] == 0u) {                            /* 0x0454B8 beq.w $455e4 */
        wr16(m, a4 + 0x260u, 0u);                   /* 0x0455E4 clr.w $260(a4) */
        r->a[7] += 4u;                              /* 0x0455E8 rts */
        return 0;
    }
    wr32(m, a4 + 0x264u, r->a[1]);                  /* 0x0454BC move.l a1,$264(a4) */
    r->a[0] = a4 + 0x26Cu;                          /* 0x0454C0 lea.l $26c(a4),a0 */
    wr32(m, r->a[1] + 0x3Cu, r->a[0]);              /* 0x0454C4 move.l a0,$3c(a1) */
    wr32(m, a4 + 0x268u, 0x000454D0u);              /* 0x0454C8 move.l #$454d0,$268(a4) */
    return Gl_0454D0(m, r);                         /* falls into 0x0454D0 */
}
