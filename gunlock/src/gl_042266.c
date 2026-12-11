/* ROM 0x042266: allocate an object slot (type 0x2B) via 0x03A3B8 when A5-0x34EF bits 0..1 are non-zero, attach A4 and relative (D0,D1)>>8 offsets, and restore D0-D4/A1. */
#include "gl_auto.h"

/* ROM 0x03A3B8: alternate-scan 48 object slots from 0x414208 (+) or 0x418A08 (-) via A5+0x6209 and initialize the first free slot with D3/D0-D2/D4. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7_save = r->d[7];
    uint8_t tog;
    uint32_t a1;
    uint16_t cnt;

    push_long(m, r, d7_save);                      /* 0x03A3B8 move.l d7, -(a7) */
    tog = (uint8_t)~rd8(m, a5 + 0x6209u);          /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, tog);

    if ((int8_t)tog >= 0) {                        /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;                          /* 0x03A3C0 lea.l $414208.l, a1 */
        cnt = 0x002Fu;                             /* 0x03A3C6 move.w #$2f, d7 */
        while (rd16(m, a1) != 0u) {                /* 0x03A3CA..0x03A3CC tst.w (a1) ; beq $3a3fc */
            a1 += 0x0180u;                         /* 0x03A3CE lea.l $180(a1), a1 */
            if (cnt-- == 0u) {                     /* 0x03A3D2 dbra d7, $3a3ca */
                /* 0x03A3D6..0x03A3DC (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
        }
    } else {
        a1 = 0x00418A08u;                          /* 0x03A3DE lea.l $418a08.l, a1 */
        cnt = 0x002Fu;                             /* 0x03A3E4 move.w #$2f, d7 */
        for (;;) {
            a1 -= 0x0180u;                         /* 0x03A3E8 lea.l -$180(a1), a1 */
            if (rd16(m, a1) == 0u)                 /* 0x03A3EC..0x03A3EE tst.w (a1) ; beq $3a3fc */
                break;
            if (cnt-- == 0u) {                     /* 0x03A3F0 dbra d7, $3a3e8 */
                /* 0x03A3F4..0x03A3FA (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                r->a[1] = 0u;
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    /* 0x03A3FC */
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x03A3FC move.w d3, (a1) */
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4))); /* 0x03A3FE */
    wr32(m, a1 + 8u, r->d[0]);                     /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                  /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                       /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                       /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                       /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                  /* 0x03A41C move.w #$7ff, $24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                  /* 0x03A422 move.w #$7ff, $26(a1) */

    r->d[7] = rd32(m, r->a[7]);                    /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->a[1] = a1;                                  /* 0x03A42A tst.l a1 */
    r->a[7] += 4u;                                 /* 0x03A42C rts */
    return 0;
}

int Gl_042266(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t flags;

    r->a[7] = sp - 24u;                            /* 0x042266 movem.l d0-d4/a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[1]);

    flags = rd8(m, a5 - 0x34EFu) & 3u;             /* 0x04226A..0x04226E move.b -$34ef(a5), d2 ; andi.b #$3, d2 */
    if (flags != 0u) {                             /* 0x042272 beq.b $422a8 */
        r->d[2] = 0u;                              /* 0x042274 clr.l d2 */
        r->d[3] = set_word(r->d[3], 0x002Bu);      /* 0x042276 move.w #$2b, d3 */
        r->d[4] = (r->d[4] & 0x00FFFFFFu) + 0x02000000u; /* 0x04227A..0x042280 */

        push_long(m, r, 0x0004228Cu);              /* 0x042286 jsr $3a3b8.l */
        sGl_03A3B8(m, r);

        if (r->a[1] != 0u) {                       /* 0x04228C beq.b $422a8 */
            uint32_t a1 = r->a[1];
            int32_t dx = (int32_t)(r->d[0] - rd32(m, a4 + 8u)) >> 8;  /* 0x042292, 0x04229A */
            int32_t dy = (int32_t)(r->d[1] - rd32(m, a4 + 12u)) >> 8; /* 0x042296, 0x04229C */

            wr32(m, a1 + 0x60u, a4);               /* 0x04228E move.l a4, $60(a1) */
            wr16(m, a1 + 0x64u, (uint16_t)dx);     /* 0x04229E move.w d0, $64(a1) */
            wr16(m, a1 + 0x66u, (uint16_t)dy);     /* 0x0422A2 move.w d1, $66(a1) */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x0422A8 movem.l (a7)+, d0-d4/a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                             /* 0x0422AC rts */
    return 0;
}
