/* ROM 0x05B3B4: spawn the object's "shadow" twin: zoom word $46 = 0xE2,
 * $36 = 0x48, $28/$2c = 0x1000, state $62 = 0, $64 = 0; unless $41(a4) is
 * set, allocate an object with 0x3A3B8 (type 0x3F), point it back at A4
 * ($3C) and clear its 0x24-byte tile list via 0x5C238, then store it in
 * $8c(a4) and reset the $76 interpolation countdown. The next routine comes
 * from the word table 0x5B408 indexed by $41(a4) (0 -> 0x5B410). */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a 0x180-byte object slot of type D3 from the
 * 0x414208 table (or the 0x418A08 one, alternating on A5+0x6209 bit 7),
 * fill it in and return it in A1 (0 when the table is full). D7 is saved on
 * the stack and restored. */
static void sGl_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d7;
    uint8_t b;
    int sign;

    push_long(m, r, r->d[7]);                              /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, 0x408000u + 0x6209u);             /* 0x03A3BA not.b $6209(a5) */
    wr8(m, 0x408000u + 0x6209u, b);
    sign = (b & 0x80u) != 0u;                              /* 0x03A3BE bmi.b $3a3de */

    if (!sign) {
        a1 = 0x00414208u;                                  /* 0x03A3C0 lea.l $414208.l,a1 */
        d7 = 0x002Fu;                                      /* 0x03A3C6 move.w #$2f,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        for (;;) {
            if (rd16(m, a1) == 0u) goto found;             /* 0x03A3CA tst.w (a1) ; 0x03A3CC beq */
            a1 += 0x0180u;                                 /* 0x03A3CE lea.l $180(a1),a1 */
            d7 = (uint16_t)(d7 - 1u);                      /* 0x03A3D2 dbra d7,$3a3ca */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
            if (d7 != 0xFFFFu) continue;
            break;
        }
    } else {
        a1 = 0x00418A08u;                                  /* 0x03A3DE lea.l $418a08.l,a1 */
        d7 = 0x002Fu;                                      /* 0x03A3E4 move.w #$2f,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        for (;;) {
            a1 -= 0x0180u;                                 /* 0x03A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u) goto found;             /* 0x03A3EC tst.w (a1) ; 0x03A3EE beq */
            d7 = (uint16_t)(d7 - 1u);                      /* 0x03A3F0 dbra d7,$3a3e8 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
            if (d7 != 0xFFFFu) continue;
            break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);                            /* 0x03A3D6/0x03A3F4 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = 0u;                                          /* 0x03A3D8/0x03A3F6 suba.l a1,a1 */
    r->a[7] += 4u;                                         /* 0x03A3DC/0x03A3FA rts (Z = A1 == 0) */
    return;

  found:
    r->a[1] = a1;
    wr16(m, a1, (uint16_t)r->d[3]);                        /* 0x03A3FC move.w d3,(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x03904Cu           /* 0x03A3FE move.l $ec4c(pc,d3.w*4),$4(a1) */
            + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4)));
    wr32(m, a1 + 0x08u, r->d[0]);                          /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                          /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                               /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                               /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                               /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);                          /* 0x03A41C move.w #$7ff,$24(a1) */
    wr16(m, a1 + 0x26u, 0x07FFu);                          /* 0x03A422 move.w #$7ff,$26(a1) */
    r->d[7] = rd32(m, r->a[7]);                            /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                         /* 0x03A42C rts (Z = A1 != 0) */
}

/* ROM 0x05C238: allocate a type-0x3F object, point it back at A4, zero its
 * 0x24 8-byte tile slots and return it in A1. */
static int sGl_05C238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t d1;

    r->d[3] = 0x0000003Fu;                                 /* 0x05C238 moveq #$3f,d3 */
    push_long(m, r, 0x05C240u);                            /* 0x05C23A jsr $3a3b8.l */
    sGl_03A3B8(m, r);
    if (r->a[1] == 0u) {                                   /* 0x05C240 beq.b $5c25e */
        r->a[7] += 4u;                                     /* 0x05C25E rts */
        return 0;
    }
    wr16(m, r->a[1] + 0x34u, rd16(m, r->a[4]));            /* 0x05C242 move.w (a4),$34(a1) */
    wr32(m, r->a[1] + 0x3Cu, r->a[4]);                     /* 0x05C246 move.l a4,$3c(a1) */
    a0 = r->a[1] + 0x60u;                                  /* 0x05C24A lea.l $60(a1),a0 */
    r->a[0] = a0;
    r->d[1] = 0x00000023u;                                 /* 0x05C24E moveq #$23,d1 */
    r->d[0] = 0u;                                          /* 0x05C250 moveq #$0,d0 */
    d1 = 0x0023u;
    for (;;) {
        wr8(m, a0, 0u);                                    /* 0x05C252 move.b d0,(a0) */
        a0 += 8u;                                          /* 0x05C254 lea.l $8(a0),a0 */
        r->a[0] = a0;
        d1 = (uint16_t)(d1 - 1u);                          /* 0x05C258 dbra d1,$5c252 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 != 0xFFFFu) continue;
        break;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;                /* 0x05C25C tst.w d1 */
    r->a[7] += 4u;                                         /* 0x05C25E rts */
    return 0;
}

int Gl_05B3B4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x46u, 0x00E2u);                          /* 0x05B3B4 move.w #$e2,$46(a4) */
    wr16(m, a4 + 0x36u, 0x0048u);                          /* 0x05B3BA move.w #$48,$36(a4) */
    r->d[0] = 0x00001000u;                                 /* 0x05B3C0 move.l #$1000,d0 */
    wr32(m, a4 + 0x28u, r->d[0]);                          /* 0x05B3C6 move.l d0,$28(a4) */
    wr32(m, a4 + 0x2Cu, r->d[0]);                          /* 0x05B3CA move.l d0,$2c(a4) */
    wr16(m, a4 + 0x62u, 0u);                               /* 0x05B3CE clr.w $62(a4) */
    wr8(m, a4 + 0x64u, 0u);                                /* 0x05B3D2 sf.b $64(a4) */
    if (rd8(m, a4 + 0x41u) == 0u) {                        /* 0x05B3D6 tst.b $41(a4) ; 0x05B3DA bne */
        r->d[0] = 0x00000003u;                             /* 0x05B3DC moveq #$3,d0 */
        r->d[1] = 0x00000007u;                             /* 0x05B3DE moveq #$7,d1 */
        r->a[3] = a4 + 0x90u;                              /* 0x05B3E0 lea.l $90(a4),a3 */
        push_long(m, r, 0x05B3EAu);                        /* 0x05B3E4 jsr $47dea.l */
        wr16(m, r->a[3], 0xFFFFu);                         /* 0x047DEA move.w #$ffff,(a3) */
        wr32(m, r->a[3] + 0x0Cu, rd32(m, 0x047ECCu       /* 0x047DEE move.l $dc(pc,d1.w*4),$c(a3) */
                + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[1] * 4)));
        r->a[0] = rd32(m, 0x047EECu                        /* 0x047DF6 movea.l $f4(pc,d0.w*4),a0 */
                + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));
        wr32(m, r->a[3] + 8u, rd32(m, r->a[0]));           /* 0x047DFC move.l (a0)+,$8(a3) */
        r->a[0] += 4u;
        wr16(m, r->a[3] + 2u, rd16(m, r->a[0]));           /* 0x047E00 move.w (a0)+,$2(a3) */
        r->a[0] += 2u;
        wr32(m, r->a[3] + 4u, r->a[0]);                    /* 0x047E04 move.l a0,$4(a3) */
        r->a[7] += 4u;                                     /* 0x047E08 rts */
        push_long(m, r, 0x05B3F0u);                        /* 0x05B3EA jsr $5c238.l */
        if (sGl_05C238(m, r) < 0) return -1;
        wr32(m, a4 + 0x8Cu, r->a[1]);                      /* 0x05B3F0 move.l a1,$8c(a4) */
        wr16(m, a4 + 0x76u, 0u);                           /* 0x05B3F4 clr.w $76(a4) */
    }
    r->d[0] = 0u;                                          /* 0x05B3F8 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x05B3FA move.b $41(a4),d0 */
    wr32(m, a4 + 4u, rd32(m, 0x05B408u                  /* 0x05B3FE move.l $5b408(pc,d0.w*4),$4(a4) */
            + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)));
    r->a[7] += 4u;                                         /* 0x05B406 rts */
    return 0;
}
