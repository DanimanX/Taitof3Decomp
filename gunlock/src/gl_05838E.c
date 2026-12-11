/* ROM 0x05838E: award 5 bonus count and 0x5000 BCD score, spawn effect via 0x03BBAA, clear timers, and switch callback to 0x056E6A when A4+0x122 is 0. */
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
                /* 0x03A3D6..0x03A3DC (no capture reaches it yet, not counted) */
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
                /* 0x03A3D6..0x03A3DC (no capture reaches it yet, not counted) */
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
    uint32_t d4 = (rd32(m, a4 + 0x46u) & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x03BBAA..0x03BBAE */

    r->d[4] = d4;
    r->d[3] = 0x0000000Bu;                      /* 0x03BBB0 moveq #$b, d3 */
    push_long(m, r, 0x0003BBB8u);               /* 0x03BBB2 jsr $3a3b8.l */
    sGl_03A3B8(m, r);
    if (r->a[1] != 0u) {                        /* 0x03BBB8 beq.b $3bbc6 */
        wr32(m, r->a[1] + 0x64u, r->a[0]);      /* 0x03BBBA move.l a0, $64(a1) */
        r->a[0] = a4 + 8u;                      /* 0x03BBBE lea.l $8(a4), a0 */
        wr32(m, r->a[1] + 0x60u, r->a[0]);      /* 0x03BBC2 move.l a0, $60(a1) */
    } /* else: 0x03BBC6 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                              /* 0x03BBC6 rts */
    return 0;
}

int Gl_05838E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u)); /* 0x05838E addq.w #5, -$4732(a5) */
    r->d[0] = 0x00005000u;                      /* 0x058392 move.l #$5000, d0 */
    push_long(m, r, 0x0005839Eu);               /* 0x058398 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]); /* 0x05839E move.w d5, d0 */
    r->a[0] = 0x000583F6u;                      /* 0x0583A0 lea.l $583f6(pc), a0 */
    push_long(m, r, 0x000583AAu);               /* 0x0583A4 jsr $3bbaa.l */
    sGl_03BBAA(m, r);
    wr16(m, a4 + 0x2B4u, 0u);                   /* 0x0583AA clr.w $2b4(a4) */
    wr8(m, a4 + 0x2B6u, 0u);                    /* 0x0583AE sf.b $2b6(a4) */
    if (rd8(m, a4 + 0x122u) == 0u) {            /* 0x0583B2..0x0583B6 tst.b $122(a4) ; bne.b $583c0 */
        wr32(m, a4 + 4u, 0x00056E6Au);          /* 0x0583B8 move.l #$56e6a, $4(a4) */
    }
    r->a[7] += 4u;                              /* 0x0583C0 rts */
    return 0;
}
