/* ROM 0x0202F0: point the transient cursor A2 at A5-0x7F1C and enter the
 * shared camera/scroll body at 0x201D6 (inside 0x0020000): integrate the
 * camera offset, project it into A4+0x28, then either step the scroll strip
 * or queue a palette copy and update the lock-on projection via 0x0012B24. */
#include "gl_auto.h"

int Gl_0202F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a2 = a5 - 0x7F1Cu;                     /* 0x0202F0 lea -$7f1c(a5),a2 */
    uint32_t d0, d7;

    r->a[2] = a2;
    /* 0x0202F4 bra.w $201d6 */

L201D6:
    d0 = rd32(m, a4 + 0x10u);                       /* 0x0201D6 move.l $10(a4),d0 */
    d0 -= rd32(m, a5 - 0x2950u);                    /* 0x0201DA sub.l -$2950(a5),d0 */
    wr32(m, a4 + 0x10u, d0);                        /* 0x0201DE move.l d0,$10(a4) */
    d0 = (uint32_t)((int32_t)d0 >> 8);              /* 0x0201E2 asr.l #$8,d0 */
    {
        uint16_t w = (uint16_t)((uint16_t)d0 + 0x0100u); /* 0x0201E4 addi.w #$100,d0 */
        d0 = (d0 & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x28u, w);                     /* 0x0201E8 move.w d0,$28(a4) */
    }
    d7 = rd32(m, a4 + 0x10u);                       /* 0x0201EC move.l $10(a4),d7 */
    r->d[7] = d7;
    /* 0x0201F0 cmpi.l #$ffff4000,d7 ; 0x0201F6 bgt.b $20248 */
    if ((int32_t)d7 > (int32_t)0xFFFF4000u) {
        goto L20248;
    }

    /* 0x0201F8 tst.b -$5d1c(a5) ; 0x0201FC bpl.b $20206 ;
     * 0x0201FE tst.w -$5ce4(a5) ; 0x020202 bmi.w $202a6 */
    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0 &&
        (int16_t)rd16(m, a5 - 0x5CE4u) < 0) {
        /* 0x0202A6 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x020206: slide the strip and re-enter the body (no capture reaches
     * this loop yet, not counted) */

    {
        uint32_t a0;
        uint16_t cnt;

        {
            uint32_t v = rd32(m, a4 + 0x10u) + 0x00040000u; /* 0x020206 addi.l #$40000,$10(a4) */
            wr32(m, a4 + 0x10u, v);
        }
        r->d[1] = 0x0000001Eu;                      /* 0x02020E moveq #$1e,d1 */
        a0 = 0x000136CEu;                           /* 0x020210 lea $136ce.l,a0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x020216 move.w $48(a4),d0 */
        r->d[0] = d0;
        r->a[0] = a0;
        push_long(m, r, 0x020220u);                 /* 0x02021A jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x4Au, 0x00C0u);               /* 0x020220 move.w #$c0,$4a(a4) */
        a0 = a2;                                    /* 0x020226 lea (a2),a0 */
        d0 = 4u;                                    /* 0x020228 moveq #$4,d0 */
        cnt = 3u;                                   /* 0x02022A moveq #$3,d1 */
        for (;;) {                                  /* 0x02022C andi.w #$fff0,(a0) */
            wr16(m, a0, (uint16_t)(rd16(m, a0) & 0xFFF0u));
            wr16(m, a0, (uint16_t)(rd16(m, a0) | (uint16_t)d0)); /* 0x020230 or.w d0,(a0) */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 2u); /* 0x020232 addq.w #$2,d0 */
            a0 += 2u;                               /* 0x020234 addq.l #$2,a0 */
            if (a0 > 0x004000E8u)                   /* 0x020236 cmpa.l #$4000e8,a0 ; 0x02023C bls.b */
                a0 = a5 - 0x7F1Eu;                  /* 0x02023E lea -$7f1e(a5),a0 */
            cnt = (uint16_t)(cnt - 1u);             /* 0x020242 dbra d1,$2022c */
            if (cnt == 0xFFFFu)
                break;
        }
        r->d[0] = d0;
        /* 0x020246 bra.b $201d6 */
        goto L201D6;
    }

L20248:
    /* 0x020248 cmpi.l #$30000,d7 ; 0x02024E ble.b $20258 */
    if ((int32_t)d7 > 0x00030000) {
        wr16(m, a2, (uint16_t)(rd16(m, a2) & 0xDFFFu)); /* 0x020250 andi.w #$dfff,(a2) */
        goto L2029E;                                /* 0x020254 bra.w $2029e */
    }

    /* 0x020258 ori.w #$2000,(a2) */
    wr16(m, a2, (uint16_t)(rd16(m, a2) | 0x2000u));
    d0 = rd16(m, a4 + 4u) & 0x0001u;                /* 0x02025C move.w $4(a4),d0 ; 0x020260 andi.w #$1,d0 */
    /* 0x020264 cmp.w -$7f62(a5),d0 ; 0x020268 bne.b $2029e */
    if (d0 != rd16(m, a5 - 0x7F62u)) {
        goto L2029E;
    }

    {
        uint16_t s0, s1, d2w;

        s0 = (uint16_t)rd16(m, a4 + 0x11u);         /* 0x02026A move.w $11(a4),d0 */
        s0 = (uint16_t)((int16_t)s0 >> 2);          /* 0x02026E asr.w #$2,d0 */
        s1 = (uint16_t)((int16_t)s0 >> 3);          /* 0x020270 move.w d0,d1 ; 0x020272 asr.w #$3,d1 */
        s0 = (uint16_t)(s0 - s1);                   /* 0x020274 sub.w d1,d0 */
        if ((int16_t)s0 < 0)                        /* 0x020276 bpl.b $2027a */
            s0 = 0u;                                /* 0x020278 moveq #$0,d0 */
        d2w = (uint16_t)(rd16(m, a4 + 0x4Au) - 0x0010u); /* 0x02027A move.w $4a(a4),d2 ; 0x02027E move.w #$10,d1 ; 0x020282 sub.w d1,d2 */
        if ((int16_t)d2w < (int16_t)s0)             /* 0x020284 cmp.w d0,d2 ; 0x020286 bge.b $2028a */
            d2w = s0;                               /* 0x020288 move.w d0,d2 */
        wr16(m, a4 + 0x4Au, d2w);                   /* 0x02028A move.w d2,$4a(a4) */
        r->d[1] = 0x0000001Eu;                      /* 0x02028E moveq #$1e,d1 */
        r->a[0] = 0x0001BFEAu;                      /* 0x020290 lea $1bfea(pc),a0 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x48u); /* 0x020294 move.w $48(a4),d0 */
        r->d[0] = d0;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        /* PROBE */
        push_long(m, r, 0x02029Cu);                 /* 0x020298 jsr $2d74.l */
        if (Gl_002D74(m, r) < 0)
            return -1;
    }

L2029E:
    push_long(m, r, 0x0202A4u);                     /* 0x02029E jsr $12b24.l */
    if (Gl_012B24(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                  /* 0x0202A4 rts */
    return 0;
}
