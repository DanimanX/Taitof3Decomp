/* ROM 0x07CD90: initialize turret/launcher enemy, project ground/screen anchor via 0x02A0D4, update aim/fire timers, draw sprite via 0x02A514/0x02A454, and register collision via 0x03058A. */
#include "gl_auto.h"

#define W16(reg, v) (((reg) & 0xFFFF0000u) | (uint16_t)(v))
#define B8(reg, v)  (((reg) & 0xFFFFFF00u) | (uint8_t)(v))

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, r;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    r = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)r << 16) | (uint16_t)q;
}

/* ROM 0x02A0D4: D0 = D0 / *(A5-0x40FC), D1 = (D1 - *(A5-0x4100)) / *(A5-0x40FC). */
static int sGl_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = rd16(m, r->a[5] - 0x40FCu);                   /* 0x02A0D4 move.w -$40fc(a5), d2 */

    r->d[2] = W16(r->d[2], d2);
    r->d[0] = divs_w(r->d[0], d2);                              /* 0x02A0D8 divs.w d2, d0 */
    r->d[1] = r->d[1] - rd32(m, r->a[5] - 0x4100u);             /* 0x02A0DA sub.l -$4100(a5), d1 */
    r->d[1] = divs_w(r->d[1], d2);                              /* 0x02A0DE divs.w d2, d1 */
    r->a[7] += 4u;                                              /* 0x02A0E0 rts */
    return 0;
}

/* 0x0308A4 (no capture reaches it yet, not counted) */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0u;
    uint16_t d2 = (uint16_t)r->d[2];

    for (;;) {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)
            wr8(m, a1, 0xFFu);
        a1 += 0x1C0u;
        d1 = (uint16_t)(d1 + 1u);
        if (d1 >= d2)
            break;
    }
    r->a[1] = a1;
    r->d[1] = W16(r->d[1], d1);
    r->a[7] += 4u;
}

/* 0x030880 (no capture reaches it yet, not counted) */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t d0;

    r->a[0] = a0;
    r->d[2] = 8u;
    d0 = rd8(m, a0);
    r->d[0] = B8(r->d[0], d0);
    if (d0 != 0u) {
        r->a[1] = a5 + 0x464Au;
        push_long(m, r, 0x00030892u);
        sGl_0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);
    r->d[0] = B8(r->d[0], d0);
    if (d0 != 0u) {
        r->a[1] = a5 + 0x544Au;
        push_long(m, r, 0x000308A0u);
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);
    r->a[7] += 4u;
    return 0;
}

int Gl_07CD90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d3;
    int16_t s0, s1;

    wr16(m, a4 + 0x46u, 0x001Au);                               /* 0x07CD90 move.w #$1a, $46(a4) */
    wr16(m, a4 + 0x36u, 0x00DFu);                               /* 0x07CD96 move.w #$df, $36(a4) */
    d1 = rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2964u);           /* 0x07CD9C..0x07CDA0 */
    wr32(m, a4 + 0x14u, d1);                                    /* 0x07CDA4 move.l d1, $14(a4) */

    r->d[0] = rd32(m, a4 + 8u);                                 /* 0x07CDA8 move.l $8(a4), d0 */
    r->d[1] = d1;
    push_long(m, r, 0x0007CDB2u);                               /* 0x07CDAC jsr $2a0d4.l */
    sGl_02A0D4(m, r);
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);                     /* 0x07CDB2 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);

    d0 = W16(r->d[0], 0xC000u);                                 /* 0x07CDB8 move.w #$c000, d0 */
    wr16(m, a4 + 0x66u, 0xC000u);                               /* 0x07CDBC */
    wr16(m, a4 + 0x68u, 0xC000u);                               /* 0x07CDC0 */
    wr16(m, a4 + 0x6Au, 0xC000u);                               /* 0x07CDC4 */
    wr16(m, a4 + 0x6Cu, 0xC000u);                               /* 0x07CDC8 */
    wr16(m, a4 + 0x60u, 0u);                                    /* 0x07CDCC clr.w $60(a4) */

    {
        uint16_t w = rd16(m, a5 - 0x5CF0u) >> 1;                /* 0x07CDD0..0x07CDD4 */
        w = (uint16_t)((0u - w) + 0x0018u);                     /* 0x07CDD6..0x07CDD8 */
        d0 = W16(d0, w);
        wr16(m, a4 + 0x62u, w);                                 /* 0x07CDDC move.w d0, $62(a4) */
    }
    r->d[0] = d0;
    wr32(m, a4 + 4u, 0x0007CDE8u);                              /* 0x07CDE0 move.l #$7cde8, $4(a4) */

    if (rd16(m, a4 + 0x34u) == 0u) {                            /* 0x07CDE8 tst.w $34(a4) ; bne.w $7cf2e */
        int16_t t = (int16_t)rd16(m, a4 + 0x62u);               /* 0x07CDF0 tst.w $62(a4) */
        if (t >= 0) {                                           /* 0x07CDF4 bmi.b $7cdfe */
            t = (int16_t)(t - 1);                               /* 0x07CDF6 subq.w #$1, $62(a4) */
            wr16(m, a4 + 0x62u, (uint16_t)t);
            if (t >= 0)                                         /* 0x07CDFA bpl.w $7cf2e */
                goto draw_7cf2e;
        }
        /* 0x07CDFE..0x07CF2C (no capture reaches it yet, not counted) */
        return -1;
    }

draw_7cf2e:
    push_long(m, r, 0x0007CF34u);                               /* 0x07CF2E jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    d1 = (uint16_t)r->d[1];
    wr16(m, a4 + 0x34u, (uint16_t)d1);                          /* 0x07CF34 move.w d1, $34(a4) */
    if ((uint16_t)d1 != 0u) {                                   /* 0x07CF38 beq.b $7cf4e (no capture reaches it yet, not counted) */
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - (uint16_t)d1);
        wr16(m, a4 + 0x36u, (uint16_t)hp);
        if (hp < 0)
            return -1;                                          /* 0x07CF3E bmi.w $7cfc8 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);           /* 0x07CF4E..0x07CF52 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, d0);                                    /* 0x07CF56 move.l d0, $c(a4) */

    d3 = 0x0000001Au;                                           /* 0x07CF5A moveq #$1a, d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                    /* 0x07CF5C tst.w $3a(a4) ; bmi.b $7cf70 */
        int16_t fl = (int16_t)(rd16(m, a4 + 0x3Au) - 1);        /* 0x07CF62 subq.w #$1, $3a(a4) */
        wr16(m, a4 + 0x3Au, (uint16_t)fl);
        if (fl >= 0)                                            /* 0x07CF66 bmi.b $7cf70 (no capture reaches it yet, not counted) */
            d3 = (d3 & 0xC0u) + 2u;                             /* 0x07CF68..0x07CF6C */
    }
    r->d[3] = d3;

    s0 = (int16_t)rd16(m, a4 + 0x48u);                          /* 0x07CF70 movem.w $48(a4), d0-d1 */
    s1 = (int16_t)rd16(m, a4 + 0x4Au);
    r->d[0] = (uint32_t)(int32_t)s0;
    r->d[1] = (uint32_t)(int32_t)s1;
    r->d[5] = (uint32_t)rd8(m, a4 + 0x66u) >> 4;                /* 0x07CF76..0x07CF7C */
    r->a[0] = 0x000C3F16u;                                      /* 0x07CF7E lea.l $c3f16.l, a0 */
    push_long(m, r, 0x0007CF8Au);                               /* 0x07CF84 jsr $2a514.l */
    if (Gl_02A514(m, r) < 0)
        return -1;

    s0 = (int16_t)rd16(m, a4 + 0x48u);                          /* 0x07CF8A movem.w $48(a4), d0-d1 */
    s1 = (int16_t)rd16(m, a4 + 0x4Au);
    r->d[0] = (uint32_t)(int32_t)s0;
    r->d[1] = (uint32_t)(int32_t)s1;
    r->a[0] = 0x000C3F10u;                                      /* 0x07CF90 lea.l $c3f10.l, a0 */
    push_long(m, r, 0x0007CF9Cu);                               /* 0x07CF96 jsr $2a454.l */
    if (Gl_02A454(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                     /* 0x07CF9C movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF40u) {      /* 0x07CFA2 cmpi.w #$ff40, $26(a4) ; bge.b $7cfb4 */
        /* 0x07CFAA (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0007CFB0u);
        sGl_030880(m, r);
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                     /* 0x07CFB4 tst.w $36(a4) ; bmi.b $7cfc6 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                          /* 0x07CFC6 rts */
        return 0;
    }
    r->d[4] = 0u;                                               /* 0x07CFBA moveq #$0, d4 */
    r->d[2] = W16(r->d[2], 3u);                                 /* 0x07CFBC move.w #$3, d2 */
    return Gl_03058A(m, r);                                     /* 0x07CFC0 jmp $3058a.l */
}
