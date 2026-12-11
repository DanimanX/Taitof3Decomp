/* ROM 0x0AE60C: decompress ending/attract layer via Gl_013090, count down 0x4000CE to spawn object 0x70 via 0x03A3B8, update blend 0x4000D3/B4/B0 via 0x0AFD94, and clear *(A4) when *(*(A4+0x14)+0x68) > 0x1C50. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate an enemy/object slot in 0x414208..0x418A08 and initialize type D3 with position D0-D2. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_d7 = r->d[7];
    uint8_t tog = (uint8_t)~rd8(m, a5 + 0x6209u);      /* 0x03A3BA not.b $6209(a5) */
    uint32_t a1;
    uint16_t cnt = 0x002Fu;

    push_long(m, r, saved_d7);                          /* 0x03A3B8 move.l d7, -(a7) */
    wr8(m, a5 + 0x6209u, tog);
    if ((int8_t)tog >= 0) {                             /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;                               /* 0x03A3C0 */
        while (rd16(m, a1) != 0u) {                     /* 0x03A3CA..0x03A3CC */
            a1 += 0x0180u;                              /* 0x03A3CE */
            cnt = (uint16_t)(cnt - 1u);                 /* 0x03A3D2 */
            if (cnt == 0xFFFFu) {                       /* 0x03A3D6..0x03A3DC (no capture reaches it yet, not counted) */
                r->a[1] = 0u;
                r->d[7] = saved_d7;
                r->a[7] += 4u;
                r->a[7] += 4u;
                return 0;
            }
        }
    } else {
        a1 = 0x00418A08u;                               /* 0x03A3DE */
        for (;;) {
            a1 -= 0x0180u;                              /* 0x03A3E8 */
            if (rd16(m, a1) == 0u) {                    /* 0x03A3EC..0x03A3EE */
                break;
            }
            cnt = (uint16_t)(cnt - 1u);                 /* 0x03A3F0 */
            if (cnt == 0xFFFFu) {                       /* 0x03A3F4..0x03A3FA (no capture reaches it yet, not counted) */
                r->a[1] = 0u;
                r->d[7] = saved_d7;
                r->a[7] += 4u;
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x03A3FC move.w d3, (a1) */
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int16_t)(uint16_t)r->d[3] * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 0x08u, r->d[0]);                       /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                       /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                            /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                            /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                            /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                       /* 0x03A41C */
    wr16(m, a1 + 0x26u, 0x07FFu);                       /* 0x03A422 */
    r->a[1] = a1;
    r->d[7] = saved_d7;                                 /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A42C rts */
    return 0;
}

/* ROM 0x0AFD94: compute scroll/scale registers 0x4000B4 and 0x4000B0 from 0x4000CE and sign flag A5-0x5D51. */
static int sGl_0AFD94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t ce = rd8(m, 0x004000CEu);
    uint16_t d1w = (uint16_t)(0x00FEu & (uint32_t)ce);
    int32_t d0s, d1s;

    if (rd8(m, a5 - 0x5D51u) == 0u) {                   /* 0x0AFD98..0x0AFD9C */
        d1s = (int32_t)(int16_t)d1w * 0x0071;           /* 0x0AFDAC */
        d0s = (int32_t)(int16_t)(uint16_t)((0u & 0xFF00u) | ce) * 0x00B3; /* 0x0AFDB0..0x0AFDB6 */
    } else {                                            /* 0x0AFDC0 (no capture reaches it yet, not counted) */
        d1s = (int32_t)(int16_t)d1w * (int32_t)(int16_t)0xFF8Fu;
        d0s = (int32_t)(int16_t)(uint16_t)((0u & 0xFF00u) | ce) * (int32_t)(int16_t)0xFF4Du;
    }
    d0s = (int32_t)((uint32_t)d0s << 8);                /* 0x0AFDDA lsl.l #$8, d0 */
    d1s = (int32_t)((uint32_t)d1s << 8);                /* 0x0AFDDC lsl.l #$8, d1 */
    r->d[0] = (uint32_t)d0s;
    r->d[1] = (uint32_t)d1s;
    wr32(m, 0x004000B4u, (uint32_t)d0s);                /* 0x0AFDDE */
    wr32(m, 0x004000B0u, (uint32_t)d1s);                /* 0x0AFDE4 */
    r->a[7] += 4u;                                      /* 0x0AFDEA rts */
    return 0;
}

int Gl_0AE60C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d0b;

    wr32(m, a4 + 4u, 0x000AE626u);                      /* 0x0AE60C move.l #$ae626, $4(a4) */
    r->a[2] = 0x000B100Au;                              /* 0x0AE614 lea.l $b100a.l, a2 */
    r->a[3] = 0x00612000u;                              /* 0x0AE61A lea.l $612000.l, a3 */
    push_long(m, r, 0x000AE626u);                       /* 0x0AE620 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    d0b = rd8(m, 0x004000CEu);                          /* 0x0AE626 move.b $4000ce.l, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                    /* 0x0AE62C beq.b $ae668 */
        d0b = (uint8_t)(d0b - 1u);                      /* 0x0AE62E subq.b #$1, $4000ce.l */
        wr8(m, 0x004000CEu, d0b);
        if (d0b == 0u) {                                /* 0x0AE634 bne.b $ae650 */
            r->d[0] = 0x00000015u;                      /* 0x0AE636 moveq #$15, d0 */
            r->d[3] = set_word(r->d[3], 0x0070u);       /* 0x0AE638 move.w #$70, d3 */
            push_long(m, r, 0x000AE642u);               /* 0x0AE63C jsr $3a3b8.l */
            sGl_03A3B8(m, r);
            wr32(m, r->a[1] + 0x14u, rd32(m, a4 + 0x14u)); /* 0x0AE642 move.l $14(a4), $14(a1) */
            wr32(m, a4 + 4u, 0x000AE668u);              /* 0x0AE648 move.l #$ae668, $4(a4) */
        }
        {
            uint8_t half = (uint8_t)(rd8(m, 0x004000CEu) >> 1); /* 0x0AE650..0x0AE656 */
            uint8_t d1b = (uint8_t)(0x80u - half);      /* 0x0AE658..0x0AE65C */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | half;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            wr8(m, 0x004000D3u, d1b);                   /* 0x0AE65E move.b d1, $4000d3.l */
            push_long(m, r, 0x000AE668u);               /* 0x0AE664 jsr $afd94(pc) */
            sGl_0AFD94(m, r);
        }
    }

    if (rd32(m, rd32(m, a4 + 0x14u) + 0x68u) > 0x00001C50u) { /* 0x0AE668..0x0AE674 cmpi.l #$1c50, ([$14, a4], $68) ; bhi */
        wr16(m, a4, 0u);                                /* 0x0AE678 clr.w (a4) */
    }
    r->a[7] += 4u;                                      /* 0x0AE676/0x0AE67A rts */
    return 0;
}
