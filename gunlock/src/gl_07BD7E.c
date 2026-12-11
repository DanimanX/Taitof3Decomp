/* ROM 0x07BD7E: initialize diving bomber object, steer toward stored target (A4+0x64/68), descend when within range 0x60, draw body/shadow/jet sprites, and register hit/collision. */
#include "gl_auto.h"

#define W16(reg, v) (((reg) & 0xFFFF0000u) | (uint16_t)(v))
#define B8(reg, v)  (((reg) & 0xFFFFFF00u) | (uint8_t)(v))

/* 0x009E4E (no capture reaches it yet, not counted) */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* 0x009E5E (no capture reaches it yet, not counted) */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x047DEA: initialize animation record at A3 from tables 0x47ECC (D1.w) and 0x47EEC (D0.w). */
static int sGl_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a0;

    wr16(m, a3, 0xFFFFu);                                       /* 0x047DEA move.w #$ffff, (a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x0047ECCu + (uint32_t)(int32_t)(int16_t)r->d[1] * 4u)); /* 0x047DEE */
    a0 = rd32(m, 0x0047EECu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x047DF6 */
    r->a[0] = a0;
    wr32(m, a3 + 8u, rd32(m, a0));                              /* 0x047DFC move.l (a0)+, $8(a3) */
    a0 += 4u;
    wr16(m, a3 + 2u, rd16(m, a0));                              /* 0x047E00 move.w (a0)+, $2(a3) */
    a0 += 2u;
    wr32(m, a3 + 4u, a0);                                       /* 0x047E04 move.l a0, $4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x047E08 rts */
    return 0;
}

/* 0x047E0A (no capture reaches it yet, not counted) */
static int sGl_047E0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a3 = r->a[3], a0;
    uint32_t tgt;
    uint16_t w;

    push_long(m, r, 0x00047E10u);                               /* 0x047E0A jsr $4b65c.l */
    if (Gl_04B65C(m, r) < 0)
        return -1;

    r->d[0] += rd32(m, a4 + 8u);                                /* 0x047E10 add.l $8(a4), d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                             /* 0x047E14 add.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                              /* 0x047E18 move.l $10(a4), d2 */
    r->d[3] = W16(r->d[3], rd16(m, a4 + 0x46u));                /* 0x047E1C move.w $46(a4), d3 */

    r->d[2] += 0x00000100u;                                     /* 0x047E32 addi.l #$100, d2 */
    a0 = rd32(m, a3 + 4u);                                      /* 0x047E38 movea.l $4(a3), a0 */
    r->a[0] = a0;
    w = (uint16_t)(rd16(m, a3) + 1u);                           /* 0x047E3C addq.w #$1, (a3) */
    wr16(m, a3, w);
    r->d[6] = W16(r->d[6], w);                                  /* 0x047E3E move.w (a3), d6 */
    w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)w * 2u);       /* 0x047E40 move.w (a0, d6.w * 2), d6 */
    r->d[6] = W16(r->d[6], w);
    if ((int16_t)w < 0) {                                       /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                           /* 0x047E46 moveq #$0, d6 */
        wr16(m, a3, 0u);                                        /* 0x047E48 clr.w (a3) */
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                /* 0x047E4A swap d3 */
    r->d[3] = W16(r->d[3], rd16(m, a3 + 2u));                   /* 0x047E4C move.w $2(a3), d3 */
    tgt = rd32(m, 0x00047E56u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u); /* 0x047E50 */

    switch (tgt) {
    case 0x00047E6Au:                                           /* 0x047E6A */
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] << 5);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] + 4u);
        r->d[5] = W16(r->d[5], r->d[5] & 0x00FFu);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] >> 3);
        break;
    case 0x00047E76u:                                           /* 0x047E76 (no capture reaches it yet, not counted) */
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] << 4);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] + 8u);
        r->d[5] = W16(r->d[5], r->d[5] & 0x00FFu);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] >> 4);
        break;
    case 0x00047E82u:                                           /* 0x047E82 (no capture reaches it yet, not counted) */
        w = (uint16_t)r->d[6];
        r->d[3] = W16(r->d[3], w);
        r->d[6] = W16(r->d[6], ((uint16_t)r->d[6] << 3) - w);
        break;
    case 0x00047E8Au:                                           /* 0x047E8A (no capture reaches it yet, not counted) */
        w = (uint16_t)r->d[6];
        r->d[3] = W16(r->d[3], w);
        r->d[6] = W16(r->d[6], ((uint16_t)r->d[6] << 3) - w);
        w = (uint16_t)r->d[5];
        r->d[3] = W16(r->d[3], (w >> 8) & 0x00F0u);
        r->d[5] = W16(r->d[5], w & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[3]);
        r->d[3] = W16(r->d[3], (uint16_t)r->d[3] >> 3);
        r->d[5] = W16(r->d[5], (uint16_t)r->d[5] - (uint16_t)r->d[3]);
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] + (uint16_t)r->d[5]);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    case 0x00047EAAu:                                           /* 0x047EAA (no capture reaches it yet, not counted) */
        {
            uint32_t t = r->d[5];
            r->d[5] = r->d[6];
            r->d[6] = t;
        }
        r->d[6] = W16(r->d[6], (uint16_t)r->d[6] + (uint16_t)r->d[6]);
        break;
    default:
        return -1;
    }

    w = (uint16_t)r->d[6];                                      /* 0x047EAE..0x047EB4 */
    r->d[3] = W16(r->d[3], (uint16_t)(w << 1));
    r->d[6] = W16(r->d[6], (uint16_t)((w << 2) + (w << 1)));
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                /* 0x047EB6 swap d3 */
    r->d[3] = W16(r->d[3], ((uint16_t)r->d[3] & 0x00C0u) + 0x12u); /* 0x047EB8..0x047EBC */
    a0 = rd32(m, a3 + 8u) + (uint32_t)(int32_t)(int16_t)r->d[6]; /* 0x047EC0..0x047EC4 */
    r->a[0] = a0;
    r->a[3] = rd32(m, a3 + 0x0Cu);                              /* 0x047EC6 */
    if (r->a[3] == 0x00029BD8u)                                 /* 0x047ECA (no capture reaches it yet, not counted) */
        return Gl_029BD8(m, r);
    if (r->a[3] == 0x0002A04Eu)                                 /* 0x047ECA jmp (a3) */
        return Gl_02A04E(m, r);
    return -1;
}

int Gl_07BD7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3;
    int32_t x, y, z;
    uint16_t w;

    r->d[0] = 2u;                                               /* 0x07BD7E moveq #$2, d0 */
    r->d[1] = 7u;                                               /* 0x07BD80 moveq #$7, d1 */
    r->a[3] = a4 + 0xC0u;                                       /* 0x07BD82 lea.l $c0(a4), a3 */
    push_long(m, r, 0x0007BD8Cu);                               /* 0x07BD86 jsr $47dea.l */
    sGl_047DEA(m, r);

    wr8(m, a4 + 0x62u, 0u);                                     /* 0x07BD8C sf.b $62(a4) */
    d2 = rd32(m, a4 + 8u);                                      /* 0x07BD90 movem.l $8(a4), d2-d3 */
    d3 = rd32(m, a4 + 0xCu);
    wr32(m, a4 + 0x64u, d2);                                    /* 0x07BD96 movem.l d2-d3, $64(a4) */
    wr32(m, a4 + 0x68u, d3);
    d2 = 0u - d2;                                               /* 0x07BD9C neg.l d2 */
    d0 = (uint32_t)((int32_t)(int16_t)rd16(m, a4 + 0x42u) << 8); /* 0x07BD9E..0x07BDA4 */
    wr32(m, a4 + 8u, d0);                                       /* 0x07BDA6 move.l d0, $8(a4) */
    d0 += d2;                                                   /* 0x07BDAA add.l d2, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);                          /* 0x07BDAC asr.l #$8, d0 */
    wr16(m, a4 + 0x42u, (uint16_t)d0);                          /* 0x07BDAE move.w d0, $42(a4) */

    {
        int16_t s1 = (int16_t)(rd16(m, a4 + 0x11u) + 0x0100u);  /* 0x07BDB6..0x07BDBA */
        int16_t s0 = (int16_t)0xFF48;                           /* 0x07BDB2 move.w #$ff48, d0 */
        d1 = (uint32_t)(int32_t)s1;
        d0 = (uint32_t)((int32_t)s0 * (int32_t)s1);             /* 0x07BDBE muls.w d1, d0 */
        wr32(m, a4 + 0x0Cu, d0);                                /* 0x07BDC0 move.l d0, $c(a4) */
    }
    wr16(m, a4 + 0x60u, 0u);                                    /* 0x07BDC4 clr.w $60(a4) */
    d0 = rd8(m, a4 + 0x40u) == 0u ? 0x20u : 0x3Au;               /* 0x07BDC8..0x07BDD0 */
    wr16(m, a4 + 0x46u, (uint16_t)d0);                          /* 0x07BDD2 move.w d0, $46(a4) */

    z = (int32_t)rd32(m, a4 + 0x10u);                           /* 0x07BDD6 move.l $10(a4), d0 */
    if (z > (int32_t)rd32(m, a5 - 0x4714u))                     /* 0x07BDDA */
        d1 = W16(d1, 0x00C0u);                                  /* 0x07BDF0 */
    else if (z > (int32_t)rd32(m, a5 - 0x4514u))                /* 0x07BDE0 */
        d1 = W16(d1, 0x0080u);                                  /* 0x07BDF6 */
    else if (z > (int32_t)rd32(m, a5 - 0x4114u))                /* 0x07BDE6 */
        d1 = 0x00000040u;                                       /* 0x07BDFC */
    else
        d1 = 0u;                                                /* 0x07BDEC */
    wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + (uint16_t)d1)); /* 0x07BDFE */

    wr16(m, a4 + 0x36u, 0x0037u);                               /* 0x07BE02 */
    wr32(m, a4 + 0x28u, 0x00000D00u);                           /* 0x07BE08 */
    wr32(m, a4 + 0x2Cu, 0x00000D00u);                           /* 0x07BE10 */
    d2 = W16(d2, 0x4080u);                                      /* 0x07BE18 */
    wr16(m, a4 + 0x38u, 0x4080u);                               /* 0x07BE1C */
    wr32(m, a4 + 0x18u, 0u);                                    /* 0x07BE20 */
    wr32(m, a4 + 0x1Cu, 0x00000600u);                           /* 0x07BE24 */
    wr32(m, a4 + 0x20u, 0u);                                    /* 0x07BE2C */
    wr8(m, a4 + 0x81u, 0u);                                     /* 0x07BE30 */
    wr32(m, a4 + 4u, 0x0007BE3Cu);                              /* 0x07BE34 */

    /* 0x07BE3C: scroll depth and steer toward stored target */
    d0 = 0u - rd32(m, a5 - 0x2950u);                            /* 0x07BE3C..0x07BE40 */
    wr32(m, a4 + 0x20u, d0);                                    /* 0x07BE42 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d0);              /* 0x07BE46 */

    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x07BE4A movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x64u);                              /* 0x07BE50 movem.l $64(a4), d2-d3 */
    r->d[3] = rd32(m, a4 + 0x68u);
    push_long(m, r, 0x0007BE5Cu);                               /* 0x07BE56 jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;

    if ((uint16_t)r->d[1] <= 0x0060u) {                         /* 0x07BE5C..0x07BE60 (no capture reaches it yet, not counted) */
        wr8(m, a4 + 0x62u, 0xFFu);                              /* 0x07BEEC */
        wr32(m, a4 + 4u, 0x0007BEF8u);                          /* 0x07BEF0 */
        z = (int32_t)rd32(m, a4 + 0x10u);
        if (z <= 0x6000) {
            d1 = (uint32_t)(0 - z) >> 4;
            d1 = (uint32_t)((int32_t)(-z) >> 4);
            d0 = rd32(m, a4 + 0x20u);
            if ((int32_t)d1 > (int32_t)d0) {
                d0 = d1;
                if ((int32_t)d0 > (int32_t)0xFFFFFF00u)
                    d0 = 0xFFFFFF00u;
                goto set_dz;
            }
        }
        d0 = rd32(m, a4 + 0x20u) - 0x20u;
        if ((int32_t)d0 < (int32_t)0xFFFFFA00u)
            d0 = 0xFFFFFA00u;
    set_dz:
        wr32(m, a4 + 0x20u, d0);
        z = (int32_t)(rd32(m, a4 + 0x10u) + d0);
        wr32(m, a4 + 0x10u, (uint32_t)z);
        if (z < 0x100)
            return -1;                                          /* 0x07BFCA */
        x = ((int32_t)(rd32(m, a4 + 0x64u) - rd32(m, a4 + 8u))) >> 4;
        d1 = rd32(m, a4 + 0x18u);
        d1 = (uint32_t)((int32_t)d1 + (((int32_t)(x - (int32_t)d1)) >> 3));
        wr32(m, a4 + 0x18u, d1);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d1);
        y = ((int32_t)(rd32(m, a4 + 0x68u) - rd32(m, a4 + 0x0Cu))) >> 4;
        d1 = rd32(m, a4 + 0x1Cu);
        d1 = (uint32_t)((int32_t)d1 + (((int32_t)(y - (int32_t)d1)) >> 3));
        wr32(m, a4 + 0x1Cu, d1);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);
        w = rd16(m, a4 + 0x38u);
        if ((int16_t)rd16(m, a4 + 0x42u) >= 0) {
            w = (uint16_t)(w + 0x0400u);
            if ((uint16_t)(w - 0xD000u + 0x0400u) <= 0x0800u)
                w = 0xD000u;
        } else {
            w = (uint16_t)(w - 0x0400u);
            if ((uint16_t)(w - 0xB000u + 0x0400u) <= 0x0800u)
                w = 0xB000u;
        }
        r->d[2] = W16(r->d[2], w);
        wr16(m, a4 + 0x38u, w);
        goto tail_7c208;
    }

    wr8(m, a4 + 0x80u, (uint8_t)r->d[0]);                       /* 0x07BE64 move.b d0, $80(a4) */
    if ((int8_t)rd8(m, a4 + 0x81u) >= 0) {                      /* 0x07BE68 tst.b $81(a4) ; bmi.b $7be92 */
        uint8_t diff = (uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x38u) + 0x14u); /* 0x07BE6E..0x07BE76 */
        r->d[0] = B8(r->d[0], diff);
        if (diff <= 0x28u) {                                    /* 0x07BE7A cmpi.b #$28, d0 ; bls.b $7be86 */
            d0 = rd32(m, a4 + 0x1Cu);                           /* 0x07BE86 move.l $1c(a4), d0 */
            r->d[0] = d0;
            wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);      /* 0x07BE8A add.l d0, $c(a4) */
            goto tail_7c208;
        }
        wr8(m, a4 + 0x81u, 0xFFu);                              /* 0x07BE80 st.b $81(a4) */
    }

    /* 0x07BE92 (no capture reaches it yet, not counted): turn toward A4+0x80 and accelerate along A4+0x38 */
    r->d[2] = B8(r->d[2], rd8(m, a4 + 0x80u));                  /* 0x07BE92 move.b $80(a4), d2 */
    r->d[1] = W16(r->d[1], 0x0200u);                            /* 0x07BE96 move.w #$200, d1 */
    push_long(m, r, 0x0007BEA0u);                               /* 0x07BE9A jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0)
        return -1;

    r->d[0] = B8(r->d[0], rd8(m, a4 + 0x38u));                  /* 0x07BEA0 move.b $38(a4), d0 */
    push_long(m, r, 0x0007BEAAu);                               /* 0x07BEA4 jsr $9e5e.l */
    sGl_009E5E(m, r);
    x = (int32_t)r->d[0] >> 4;                                  /* 0x07BEAA asr.l #$4, d0 */
    x += x >> 1;                                                /* 0x07BEAC..0x07BEB0 */
    d1 = rd32(m, a4 + 0x18u);                                   /* 0x07BEB2 */
    d0 = (uint32_t)((x - (int32_t)d1) >> 4);                    /* 0x07BEB6..0x07BEB8 */
    d1 += d0;                                                   /* 0x07BEBA */
    wr32(m, a4 + 0x18u, d1);                                    /* 0x07BEBC */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d1);                    /* 0x07BEC0 */

    r->d[0] = B8(d0, rd8(m, a4 + 0x38u));                       /* 0x07BEC4 move.b $38(a4), d0 */
    push_long(m, r, 0x0007BECEu);                               /* 0x07BEC8 jsr $9e4e.l */
    sGl_009E4E(m, r);
    y = (int32_t)r->d[0] >> 4;                                  /* 0x07BECE asr.l #$4, d0 */
    y += y >> 1;                                                /* 0x07BED0..0x07BED4 */
    d1 = rd32(m, a4 + 0x1Cu);                                   /* 0x07BED6 */
    d0 = (uint32_t)((y - (int32_t)d1) >> 4);                    /* 0x07BEDA..0x07BEDC */
    d1 += d0;                                                   /* 0x07BEDE */
    wr32(m, a4 + 0x1Cu, d1);                                    /* 0x07BEE0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);              /* 0x07BEE4 */

tail_7c208:
    /* 0x07C208: tick timer, collision check, project sprite, draw shadow/jet, tail-call 0x3058A */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));  /* 0x07C208 addq.w #$1, $60(a4) */
    push_long(m, r, 0x0007C212u);                               /* 0x07C20C jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                              /* 0x07C212 beq.b $7c232 (no capture reaches it yet, not counted) */
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0)
            return -1;                                          /* 0x07C218 bmi.w $7c364 */
        if ((int8_t)rd8(m, a4 + 0x3Au) == 0) {
            wr8(m, a4 + 0x3Au, 0xFFu);
            d3 = W16(r->d[3], (rd16(m, a4 + 0x46u) & 0x00C0u) + 2u);
            goto draw_body;
        }
    }
    wr8(m, a4 + 0x3Au, 0u);                                     /* 0x07C232 sf.b $3a(a4) */
    d3 = W16(r->d[3], rd16(m, a4 + 0x46u));                     /* 0x07C236 move.w $46(a4), d3 */

draw_body:
    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x07C23A movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = d3;
    r->d[5] = (uint32_t)(uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4; /* 0x07C240..0x07C248 */
    r->a[0] = 0x000C2484u;                                      /* 0x07C24A lea.l $c2484.l, a0 */
    push_long(m, r, 0x0007C256u);                               /* 0x07C250 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                     /* 0x07C256 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);                     /* 0x07C25C move.w d4, $44(a4) */

    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x07C260 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = W16(r->d[3], rd16(m, a4 + 0x46u));                /* 0x07C266 move.w $46(a4), d3 */
    push_long(m, r, 0x0007C270u);                               /* 0x07C26A jsr $2b310.l */
    if (Gl_02B310(m, r) < 0)
        return -1;

    if ((int8_t)rd8(m, a4 + 0x62u) < 0) {                       /* 0x07C270 tst.b $62(a4) ; bpl.b $7c2a4 (no capture reaches it yet, not counted) */
        int16_t s1 = (int16_t)(rd16(m, a4 + 0x11u) + 0x0100u);
        int32_t q = 0x0000E000 / (int32_t)s1;
        int32_t rem = 0x0000E000 % (int32_t)s1;
        if (s1 != 0 && q >= -32768 && q <= 32767)
            r->d[0] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
        else
            r->d[0] = 0x0000E000u;
        r->d[4] = W16(r->d[4], 0x0100u - (uint16_t)r->d[0]);
        r->d[5] = (uint32_t)rd8(m, a4 + 0x38u);
        r->d[0] = W16(r->d[5], (uint8_t)(r->d[5] + 0x80u));
        r->d[1] = 8u;
        r->a[3] = a4 + 0xC0u;
        push_long(m, r, 0x0007C2A4u);
        if (sGl_047E0A(m, r) < 0)
            return -1;
    }

    r->d[4] = W16(r->d[4], rd16(m, a4 + 0x44u));                /* 0x07C2A4 move.w $44(a4), d4 */
    r->d[2] = W16(r->d[2], 4u);                                 /* 0x07C2A8 move.w #$4, d2 */
    return Gl_03058A(m, r);                                     /* 0x07C2AC jmp $3058a.l */
}
