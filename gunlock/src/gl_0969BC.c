/* ROM 0x0969BC: steering step of a homing object: on the first tick it points
 * itself at the object whose pointer sits at A4+0x64 (nearest player via
 * 0x03A8EA), clamps the resulting angle into 0x90..0xF0 and stores it at
 * A4+0x68; then it runs the 0x970DA deceleration ramp and integrates the
 * A4+0x18/0x1C velocity, scaled by the sin/cos of that angle, into the
 * A4+0x08/0x0C position. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff,d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff,d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x03A8EA: pick the player record to home on: A1 = A5-0x34EC (player 1)
 * or A5-0x33EC (player 2), the nearer one when A5-0x34EE says both are up.
 * D0/D1 = this object's x/y, D4.b = that flag byte. */
static int sub_3A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t f;

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    f = rd8(m, a5 - 0x34EEu);                                          /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | f;
    if (f == 0u) {                                                     /* 0x03A8F4 beq.b $3a92a */
        r->a[1] = a5 - 0x34ECu;                                        /* 0x03A92A lea.l -$34ec(a5),a1 */
        r->a[7] += 4u;                                                 /* 0x03A92E rts */
        return 0;
    }
    if ((f & 0x02u) == 0u) {                                           /* 0x03A8F6 btst.b #$1,d4 ; 0x03A8FA beq */
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((f & 0x01u) == 0u) {                                           /* 0x03A8FC btst.b #$0,d4 ; 0x03A900 beq */
        r->a[1] = a5 - 0x33ECu;                                        /* 0x03A930 lea.l -$33ec(a5),a1 */
        r->a[7] += 4u;                                                 /* 0x03A934 rts */
        return 0;
    }
    /* 0x03A902..0x03A928: two 0x00B7B6 distance calls and the nearer record;
     * no capture reaches it (0x4A0000-style pad state), not counted. */
    return -1;
}

/* ROM 0x0970DA: decelerate A4+0x76 towards zero through the A4+0xD4 step,
 * clamp it and publish the 8.8 speed at A4+0xA4; A4+0xC8 = 1 while stopped,
 * 4 while moving. D0 = A4+0x76 >> 8. */
static void sub_970DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t w = (int16_t)rd16(m, a4 + 0x76u);                          /* 0x0970DA move.w $76(a4),d0 */
    uint32_t d0;
    uint16_t t;

    if (w > 0) {                                                       /* 0x0970DE cmpi.w #$0,d0 ; 0x0970E2 ble */
        wr16(m, a4 + 0xC8u, 0x0004u);                                  /* 0x0970E4 move.w #$4,$c8(a4) */
        d0 = rd32(m, a4 + 0xD0u);                                      /* 0x0970EA move.l $d0(a4),d0 */
        wr32(m, a4 + 0xD4u, rd32(m, a4 + 0xD4u) - d0);                 /* 0x0970EE sub.l d0,$d4(a4) */
        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0xD4u) >> 8);            /* 0x0970F2 move.l $d4(a4),d0 ; 0x0970F6 asr.l #$8,d0 */
        t = (uint16_t)((uint16_t)rd16(m, a4 + 0x76u) - (uint16_t)d0);  /* 0x0970F8 sub.w d0,$76(a4) */
        wr16(m, a4 + 0x76u, t);
        if ((int16_t)t >= 0) {                                         /* 0x0970FC bmi.b $97108 */
            wr32(m, a4 + 0xD0u, rd32(m, a4 + 0xD0u) + 0x00000075u);    /* 0x0970FE addi.l #$75,$d0(a4) */
            goto done;                                                 /* 0x097106 bra.b $9711e */
        }
    }
    /* 0x097108: stopped */
    wr16(m, a4 + 0xC8u, 0x0001u);                                      /* 0x097108 move.w #$1,$c8(a4) */
    wr32(m, a4 + 0xD0u, 0x00000000u);                                  /* 0x09710E clr.l $d0(a4) */
    wr32(m, a4 + 0xD4u, 0x00020000u);                                  /* 0x097112 move.l #$20000,$d4(a4) */
    wr16(m, a4 + 0x76u, 0x0000u);                                      /* 0x09711A clr.w $76(a4) */
done:
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)rd16(m, a4 + 0x76u) >> 8);          /* 0x09711E move.w $76(a4),d0 ; 0x097122 lsr.w #$8,d0 */
    wr16(m, a4 + 0xA4u, (uint16_t)r->d[0]);                            /* 0x097124 move.w d0,$a4(a4) */
    r->a[7] += 4u;                                                     /* 0x097128 rts */
}

int Gl_0969BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t p;
    uint8_t b;

    if (rd16(m, a4 + 0x6Au) == 0u) {                                   /* 0x0969BC tst.w $6a(a4) ; 0x0969C0 bne.b $96a16 */
        push_long(m, r, 0x000969C8u);                                  /* 0x0969C2 jsr $3a8ea.l */
        if (sub_3A8EA(m, r) < 0)
            return -1;
        wr32(m, a4 + 0x64u, r->a[1]);                                  /* 0x0969C8 move.l a1,$64(a4) */
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x0969CC movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        p = rd32(m, a4 + 0x64u);                                       /* 0x0969D2 movem.l ([$64,a4],$8),d2-d3 */
        r->d[2] = rd32(m, p + 0x08u);
        r->d[3] = rd32(m, p + 0x0Cu);
        push_long(m, r, 0x000969E2u);                                  /* 0x0969DC jsr $a6c2.l */
        if (Gl_00A6C2(m, r) < 0)
            return -1;
        b = (uint8_t)r->d[0];
        if (b < 0x90u) {                                               /* 0x0969E2 cmpi.b #$90,d0 ; 0x0969E6 bcs */
            goto clamp;                                                /* -> 0x0969EE */
        }
        if (b <= 0xF0u)                                                /* 0x0969E8 cmpi.b #$f0,d0 ; 0x0969EC bls */
            goto store;
        /* 0x0969EE */
    clamp:
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;                         /* 0x0969EE move.b d0,d1 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00F0u;                   /* 0x0969F0 move.b #$f0,d0 */
        if ((uint8_t)r->d[1] > 0x40u)                                  /* 0x0969F4 cmpi.b #$40,d1 ; 0x0969F8 bls */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x0090u;               /* 0x0969FA move.b #$90,d0 */
    store:
        wr8(m, a4 + 0x68u, (uint8_t)r->d[0]);                          /* 0x0969FE move.b d0,$68(a4) */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6000u;                   /* 0x096A02 move.w #$6000,d1 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u);        /* 0x096A06 move.b $68(a4),d2 */
        push_long(m, r, 0x00096A10u);                                  /* 0x096A0A jsr $3a9ae.l */
        if (Gl_03A9AE(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x6Au, 0x0001u);                                  /* 0x096A10 move.w #$1,$6a(a4) */
    }

    if (rd16(m, a4 + 0xC8u) != 1u) {                                   /* 0x096A16 cmpi.w #$1,$c8(a4) ; 0x096A1C beq */
        push_long(m, r, 0x00096A22u);                                  /* 0x096A1E jsr $970da(pc) */
        sub_970DA(m, r);
    }

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u);            /* 0x096A22 move.b $68(a4),d4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);             /* 0x096A26 move.b d4,d0 */
    push_long(m, r, 0x00096A2Eu);                                      /* 0x096A28 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x096A2E asr.l #$4,d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x096A30 sub.l $18(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                       /* 0x096A34 asr.l #$5,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x096A36 add.l d0,$18(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);             /* 0x096A3A move.b d4,d0 */
    push_long(m, r, 0x00096A42u);                                      /* 0x096A3C jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x096A42 asr.l #$4,d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                                    /* 0x096A44 sub.l $1c(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                       /* 0x096A48 asr.l #$5,d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);                /* 0x096A4A add.l d0,$1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x096A4E move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x096A52 add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                     /* 0x096A56 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x096A5A add.l d0,$c(a4) */

    r->a[7] += 4u;                                                     /* 0x096A5E rts */
    return 0;
}
