/* ROM 0x08E2B6: spawn effect 0 via 0x03BBAA/0x03BBC8 depending on A4+0x21A, clear lock-ons at A4+0x128 via 0x030884, and set A4+0x1F4=5. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180-byte object slot in 0x414208..0x418888 for type D3. */
static int sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t toggle;

    push_long(m, r, r->d[7]);                   /* 0x03A3B8 move.l d7, -(a7) */
    toggle = (uint8_t)(~rd8(m, a5 + 0x6209u));  /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, toggle);
    if ((toggle & 0x80u) == 0u) {               /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00414208u;                       /* 0x03A3C0 lea.l $414208.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A3C6 move.w #$2f, d7 */
        while (rd16(m, a1) != 0u) {             /* 0x03A3CA..0x03A3D2 */
            a1 += 0x180u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu) {
                /* 0x03A3D6..0x03A3DC / 0x03A3F4..0x03A3FA (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 8u;
                r->a[1] = 0u;
                return 0;
            }
        }
    } else {
        a1 = 0x00418A08u;                       /* 0x03A3DE lea.l $418a08.l, a1 */
        d7 = 0x002Fu;                           /* 0x03A3E4 move.w #$2f, d7 */
        for (;;) {
            a1 -= 0x180u;                       /* 0x03A3E8 lea.l -$180(a1), a1 */
            if (rd16(m, a1) == 0u)              /* 0x03A3EC..0x03A3EE */
                break;
            d7 = (uint16_t)(d7 - 1u);           /* 0x03A3F0 dbra d7, $3a3e8 */
            if (d7 == 0xFFFFu) {
                /* 0x03A3D6..0x03A3DC / 0x03A3F4..0x03A3FA (no capture reaches it yet, not counted) */
                r->d[7] = rd32(m, r->a[7]);
                r->a[7] += 8u;
                r->a[1] = 0u;
                return 0;
            }
        }
    }

    wr16(m, a1, (uint16_t)r->d[3]);             /* 0x03A3FC move.w d3, (a1) */
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 8u, r->d[0]);                  /* 0x03A406 movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);               /* 0x03A40C move.l d4, $40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                    /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                    /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                    /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);               /* 0x03A41C move.w #$7ff, $24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);               /* 0x03A422 move.w #$7ff, $26(a1) */
    r->d[7] = rd32(m, r->a[7]);                 /* 0x03A428 move.l (a7)+, d7 */
    r->a[7] += 8u;                              /* pop d7 + rts */
    r->a[1] = a1;                               /* 0x03A42A tst.l a1 */
    return 0;
}

/* ROM 0x03BBAA: spawn object type 0xB with callback data A0 and parent position A4+8. */
static int sGl_03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d4 = (rd32(m, a4 + 0x46u) & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);

    r->d[4] = d4;
    r->d[3] = 0x0000000Bu;
    push_long(m, r, 0x0003BBB8u);
    sGl_03A3B8(m, r);
    if (r->a[1] != 0u) {
        wr32(m, r->a[1] + 0x64u, r->a[0]);
        r->a[0] = a4 + 8u;
        wr32(m, r->a[1] + 0x60u, r->a[0]);
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x03BBC8: spawn object type 0xB with callback data A0 and position pointer A2. */
static int sGl_03BBC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d4 = (rd32(m, a4 + 0x46u) & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);

    r->d[4] = d4;
    r->d[3] = 0x0000000Bu;
    push_long(m, r, 0x0003BBD6u);
    sGl_03A3B8(m, r);
    if (r->a[1] != 0u) {
        wr32(m, r->a[1] + 0x64u, r->a[0]);
        wr32(m, r->a[1] + 0x60u, r->a[2]);
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_08E2B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = set_word(r->d[0], 0u);            /* 0x08E2B6 move.w #$0, d0 */
    r->a[0] = 0x00090FCAu;                      /* 0x08E2BA lea.l $90fca(pc), a0 */
    if ((int16_t)rd16(m, a4 + 0x21Au) < 0) {    /* 0x08E2BE..0x08E2C2 tst.w $21a(a4) ; bpl.b $8e2cc */
        push_long(m, r, 0x0008E2CAu);           /* 0x08E2C4 jsr $3bbaa.l */
        sGl_03BBAA(m, r);
    } else {
        r->a[2] = a4 + 0x90u;                   /* 0x08E2CC lea.l $90(a4), a2 */
        push_long(m, r, 0x0008E2D6u);           /* 0x08E2D0 jsr $3bbc8.l */
        sGl_03BBC8(m, r);
    }
    r->a[0] = a4 + 0x128u;                      /* 0x08E2D6 lea.l $128(a4), a0 */
    push_long(m, r, 0x0008E2E0u);               /* 0x08E2DA jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x1F4u, 5u);                    /* 0x08E2E0 move.b #$5, $1f4(a4) */
    r->a[7] += 4u;                              /* 0x08E2E6 rts */
    return 0;
}
