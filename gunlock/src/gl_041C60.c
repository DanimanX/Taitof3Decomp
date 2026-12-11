/* ROM 0x041C60: initialize the multi-segment enemy (type 0x2B): cull if out of
 * bounds or player inactive (-0x34EF(A5)&3 == 0), set hitbox/angle/velocities
 * from sin/cos tables (0x009E3A/0x009E26), initialize 15 sub-slots (0x04210C)
 * and sprite ids (0x04216C), play sound 0x1E (or set +0x6214=0xFF if mode 2),
 * set state +0x04=0x041DB2, run tick body (0x041DF6/0x041EAA/0x041F5E/0x04200E),
 * and queue render callback 0x041F82 via 0x02947A. */
#include "gl_auto.h"

static uint32_t divs_w_41c60(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1))
        return dividend;
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return dividend;
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x009E26: D0 = ((int16)sin_table[D0 & 0xFF]) << 2, A0 = 0x9EF6. */
static int sGl_009E26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009EF6u;
    uint16_t idx = (uint16_t)r->d[0] & 0x00FFu;

    r->a[0] = a0;
    r->d[0] = (uint32_t)((int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u) << 2);
    r->a[7] += 4u;                                      /* 0x009E38 rts */
    return 0;
}

/* ROM 0x009E3A: D0 = ((int16)cos_table[D0 & 0xFF]) << 2, A0 = 0x9F76. */
static int sGl_009E3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009F76u;
    uint16_t idx = (uint16_t)r->d[0] & 0x00FFu;

    r->a[0] = a0;
    r->d[0] = (uint32_t)((int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u) << 2);
    r->a[7] += 4u;                                      /* 0x009E4C rts */
    return 0;
}

/* ROM 0x04210C: initialize the 15 sub-slots at A4+0x90. */
static int sGl_04210C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x90u;
    uint16_t d1w = 0u, d2w = 0u;
    uint16_t count = rd16(m, a4 + 0x6Au);

    r->d[0] = 0u;
    do {
        wr32(m, a3, 0u);
        if ((int16_t)d2w <= (int16_t)count)
            wr32(m, a3, 0x00020001u);
        a3 += 4u;
        wr32(m, a3, 0u); a3 += 4u;
        wr32(m, a3, 0u); a3 += 4u;
        wr32(m, a3, 0u); a3 += 4u;
        d2w = (uint16_t)(d2w + 1u);
        d1w = (uint16_t)(d1w + 1u);
    } while (d1w != 0x000Fu);

    a3 = a4 + 0x90u;
    wr16(m, a3 + 0x00u, 1u);
    wr16(m, a3 + 0x02u, 1u);
    wr32(m, a3 + 0x08u, rd32(m, a4 + 0x08u));
    wr32(m, a3 + 0x0Cu, rd32(m, a4 + 0x0Cu));

    a3 += 0xE0u;
    wr16(m, a3 + 0x00u, 3u);
    wr16(m, a3 + 0x02u, 1u);
    wr32(m, a3 + 0x08u, rd32(m, a4 + 0x08u));
    wr32(m, a3 + 0x0Cu, rd32(m, a4 + 0x0Cu));

    r->d[1] = d1w;
    r->d[2] = d2w;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x04216A rts */
    return 0;
}

/* ROM 0x04216C: load sprite ids +0x70/+0x72 from 0x04219A (or 0x0421DA if +0x40==2). */
static int sGl_04216C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = (rd8(m, a4 + 0x40u) == 2u) ? 0x000421DAu : 0x0004219Au;
    uint16_t d0w = rd16(m, a4 + 0x68u);

    wr16(m, a4 + 0x70u, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x042184 */
    d0w = (uint16_t)((d0w + 0x10u) & 0x1Fu);            /* 0x04218A..0x04218E */
    wr16(m, a4 + 0x72u, rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x042192 */

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                      /* 0x042198 rts */
    return 0;
}

/* ROM 0x0B562A: gate sound request (early return when sound gated/muted). */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {         /* 0x0B562A */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {         /* 0x0B563E (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    return -1;                                          /* 0x0B5644 (no capture reaches it yet, not counted) */
}

/* ROM 0x042098: linearly interpolate positions of sub-slots 1..+0x6A. */
static int sGl_042098(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = a4 + 0x90u;
    uint32_t a3 = a2 + 0xE0u;
    uint32_t d0 = rd32(m, a2 + 0x08u) - rd32(m, a3 + 0x08u);
    uint32_t d1 = rd32(m, a2 + 0x0Cu) - rd32(m, a3 + 0x0Cu);
    uint16_t d2w = rd16(m, a4 + 0x6Au);
    uint16_t count = d2w;
    uint32_t d2, d3, d4, d5;
    uint16_t d6w;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[2] = a2;
    r->a[3] = a3;

    if (d2w == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    d2w = (uint16_t)(d2w + 1u);
    d0 = divs_w_41c60(d0, (int16_t)d2w);
    d1 = divs_w_41c60(d1, (int16_t)d2w);
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;

    a2 = a4 + 0x90u + 0x10u;
    a3 = a4 + 0x90u + 0xE0u;
    d2 = rd32(m, a3 + 0x08u);
    d3 = rd32(m, a3 + 0x0Cu);
    d4 = 0u;
    d5 = 0u;
    d6w = 0u;

    do {
        d4 += d0;
        d5 += d1;
        push_long(m, r, d5);
        push_long(m, r, d4);
        d4 = (d4 & 0xFFFFFF00u) + d2;
        d5 = (d5 & 0xFFFFFF00u) + d3;
        wr32(m, a2 + 0x08u, d4);
        wr32(m, a2 + 0x0Cu, d5);
        d4 = rd32(m, r->a[7]); r->a[7] += 4u;
        d5 = rd32(m, r->a[7]); r->a[7] += 4u;
        a2 += 0x10u;
        d6w = (uint16_t)(d6w + 1u);
    } while (d6w != count);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6w;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x041DF6: advance endpoint sub-slots and interpolate intermediates via 0x042098. */
static int sGl_041DF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x90u;
    uint32_t d0, d1;

    r->a[3] = a3;
    if (rd16(m, a3) != 0u) {
        r->d[0] = rd32(m, a3 + 0x08u);
        r->d[1] = rd32(m, a3 + 0x0Cu);
        a3 += 0xE0u;
        r->a[3] = a3;
        r->d[2] = rd32(m, a3 + 0x08u);
        r->d[3] = rd32(m, a3 + 0x0Cu);
        push_long(m, r, 0x00041E16u);
        if (Gl_00B7B6(m, r) < 0)
            return -1;

        wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);
        r->d[0] = (uint32_t)rd8(m, a4 + 0x42u);
        if ((int16_t)(uint16_t)r->d[1] < (int16_t)(uint16_t)r->d[0]) {
            /* 0x041E26 */
            a3 = a4 + 0x90u;
            d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x78u) >> 14);
            d1 = (uint32_t)((int32_t)rd32(m, a4 + 0x7Cu) >> 14);
            wr32(m, a4 + 0x88u, rd32(m, a4 + 0x88u) + d0);
            wr32(m, a4 + 0x8Cu, rd32(m, a4 + 0x8Cu) + d1);
            if ((int8_t)rd8(m, a4 + 0x75u) < 0x3B) {
                wr32(m, a4 + 0x78u, rd32(m, a4 + 0x78u) + rd32(m, a4 + 0x80u));
                wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x7Cu) + rd32(m, a4 + 0x84u));
            }
            wr8(m, a4 + 0x75u, (uint8_t)(rd8(m, a4 + 0x75u) + 1u));
            a3 = a4 + 0x90u;
            r->a[2] = a3;
            a3 += 0xE0u;
            wr32(m, r->a[2] + 0x08u, (rd32(m, a4 + 0x88u) & 0xFFFFFF00u) + rd32(m, a3 + 0x08u));
            wr32(m, r->a[2] + 0x0Cu, (rd32(m, a4 + 0x8Cu) & 0xFFFFFF00u) + rd32(m, a3 + 0x0Cu));
        }
    }

    a3 = a4 + 0x90u;
    d0 = rd32(m, a4 + 0x18u);
    d1 = rd32(m, a4 + 0x1Cu);
    wr32(m, a3 + 0x08u, rd32(m, a3 + 0x08u) + d0);
    wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d1);
    a3 += 0xE0u;
    wr32(m, a3 + 0x08u, rd32(m, a3 + 0x08u) + d0);
    wr32(m, a3 + 0x0Cu, rd32(m, a3 + 0x0Cu) + d1);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[3] = a3;

    push_long(m, r, 0x00041EA8u);
    sGl_042098(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x041EAA: pick sprite tile words +0x6C/+0x6E from 0xC7A62 and bump +0x74. */
static int sGl_041EAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t bit0 = rd8(m, a4 + 0x74u) & 1u;
    uint16_t d0w = (bit0 != 0u) ? 0x0024u : 0x0000u;  /* 0x041EAA..0x041EB6 */
    uint16_t d1w = rd16(m, a4 + 0x68u);                 /* 0x041EBE move.w $68(a4), d1 */

    d0w = (uint16_t)(d0w + rd16(m, 0x00041EDEu + (uint32_t)(int32_t)(int16_t)d1w * 2u)); /* 0x041EC2 */
    r->a[0] = 0x000C7A62u;                              /* 0x041EC6 */
    wr16(m, a4 + 0x6Cu, rd16(m, 0x000C7A62u + (int32_t)(int16_t)d0w + 2));  /* 0x041ECC */
    wr16(m, a4 + 0x6Eu, rd16(m, 0x000C7A62u + (int32_t)(int16_t)d0w + 0x4A)); /* 0x041ED2 */
    wr8(m, a4 + 0x74u, (uint8_t)(rd8(m, a4 + 0x74u) + 1u)); /* 0x041ED8 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                      /* 0x041EDC rts */
    return 0;
}

/* ROM 0x041F5E: test each active sub-slot against player hitboxes via 0x0258D8. */
static int sGl_041F5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x90u;                           /* 0x041F5E lea.l $90(a4), a3 */
    uint16_t d2w = 0u;                                  /* 0x041F62 moveq #$0, d2 */

    r->d[2] = 0u;
    do {
        if (rd16(m, a3) != 0u) {                        /* 0x041F64 tst.w (a3) ; 0x041F66 beq.b $41f74 */
            r->d[0] = rd32(m, a3 + 0x08u);              /* 0x041F68 movem.l $8(a3), d0-d1 */
            r->d[1] = rd32(m, a3 + 0x0Cu);
            r->a[3] = a3;
            r->d[2] = d2w;
            push_long(m, r, 0x00041F74u);               /* 0x041F6E jsr $258d8.l */
            if (Gl_0258D8(m, r) < 0)
                return -1;
            a3 = r->a[3];
            d2w = (uint16_t)r->d[2];
        }
        a3 += 0x10u;                                    /* 0x041F74 adda.w #$10, a3 */
        d2w = (uint16_t)(d2w + 1u);                     /* 0x041F78 addq.w #$1, d2 */
    } while (d2w != 0x000Fu);                           /* 0x041F7A cmpi.w #$f, d2 ; 0x041F7E bne.b $41f64 */

    r->d[2] = d2w;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x041F80 rts */
    return 0;
}

/* ROM 0x04200E: queue a 0x02D184 effect sprite when +0x40 >= 0 and +0x60 >= 0. */
static int sGl_04200E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t mode = rd8(m, a4 + 0x40u);
    uint32_t p60;
    int32_t d0, d1;
    uint16_t d3w, d5w;
    uint8_t b74;

    if ((int8_t)mode < 0) {
        r->a[7] += 4u;
        return 0;
    }
    p60 = rd32(m, a4 + 0x60u);
    if ((int32_t)p60 < 0) {
        r->a[7] += 4u;
        return 0;
    }

    d0 = (int32_t)(int16_t)rd16(m, a4 + 0x64u) << 8;
    d1 = (int32_t)(int16_t)rd16(m, a4 + 0x66u) << 8;
    if (mode != 0u) {
        r->a[1] = p60;
        d0 += (int32_t)rd32(m, p60 + 0x08u);
        d1 += (int32_t)rd32(m, p60 + 0x0Cu);
    }

    d3w = (mode == 2u) ? 0x0032u : 0x000Cu;
    b74 = rd8(m, a4 + 0x74u);
    d5w = (uint16_t)(int16_t)(int8_t)(b74 - 1u);
    r->a[1] = 0x0004208Au;
    d5w = rd16(m, 0x0004208Au + (uint32_t)((int32_t)(int16_t)d5w * 2));

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = (mode == 2u) ? 0x000C05AEu : 0x000C0598u;

    push_long(m, r, 0x00042078u);
    if (Gl_02D184(m, r) < 0)
        return -1;

    if (rd8(m, a4 + 0x74u) == 7u)
        wr32(m, a4 + 0x60u, 0xFFFFFFFFu);
    r->a[7] += 4u;
    return 0;
}

int Gl_041C60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d4, d7;
    uint16_t w0;

    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x08u) >> 8); /* 0x041C60..0x041C64 */
    w0 = (uint16_t)((uint16_t)d0 + 0x00C8u);            /* 0x041C66 addi.w #$c8, d0 */
    d0 = set_word(d0, w0);
    if (w0 > 0x0190u) {                                 /* 0x041C6A cmpi.w #$190, d0 ; 0x041C6E bhi.b $41c8a */
        r->d[0] = d0;
        wr16(m, a4, 0u);                                /* 0x041C8A clr.w (a4) */
        r->a[7] += 4u;                                  /* 0x041C8C rts */
        return 0;
    }

    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x0Cu) >> 8); /* 0x041C70..0x041C74 */
    w0 = (uint16_t)((uint16_t)d0 + 0x00B0u);            /* 0x041C76 addi.w #$b0, d0 */
    d0 = set_word(d0, w0);
    if (w0 > 0x0160u) {                                 /* 0x041C7A cmpi.w #$160, d0 ; 0x041C7E bhi.b $41c8a */
        r->d[0] = d0;
        wr16(m, a4, 0u);                                /* 0x041C8A clr.w (a4) */
        r->a[7] += 4u;                                  /* 0x041C8C rts */
        return 0;
    }

    d0 = (d0 & 0xFFFFFF00u) | (rd8(m, a5 - 0x34EFu) & 3u); /* 0x041C80..0x041C84 */
    r->d[0] = d0;
    if ((uint8_t)d0 == 0u) {                            /* 0x041C88 (no capture reaches it yet, not counted) */
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    wr32(m, a4 + 0x10u, 0u);                            /* 0x041C8E clr.l $10(a4) */
    wr16(m, a4 + 0x46u, 0x000Cu);                       /* 0x041C92 move.w #$c, $46(a4) */
    wr32(m, a4 + 0x28u, 0x00000800u);                   /* 0x041C98..0x041CA2 */
    wr32(m, a4 + 0x2Cu, 0x00000800u);
    wr16(m, a4 + 0x36u, 0xFFFFu);                       /* 0x041CA6 move.w #$ffff, $36(a4) */
    wr16(m, a4 + 0x74u, 0u);                            /* 0x041CAC clr.w $74(a4) */
    wr8(m, a4 + 0x75u, 0u);                             /* 0x041CB0 clr.b $75(a4) */
    wr32(m, a4 + 0x88u, 0u);                            /* 0x041CB4 clr.l $88(a4) */
    wr32(m, a4 + 0x8Cu, 0u);                            /* 0x041CB8 clr.l $8c(a4) */

    if (rd8(m, a4 + 0x40u) == 0u) {                     /* 0x041CBC tst.b $40(a4) ; 0x041CC0 bne.b $41cde */
        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x08u) >> 8); /* 0x041CC2..0x041CCA */
        d1 = (uint32_t)((int32_t)rd32(m, a4 + 0x0Cu) >> 8); /* 0x041CC6..0x041CCC */
        wr16(m, a4 + 0x64u, (uint16_t)d0);              /* 0x041CCE */
        wr16(m, a4 + 0x66u, (uint16_t)d1);              /* 0x041CD2 */
        wr32(m, a4 + 0x60u, 0u);                        /* 0x041CD6 */
    }

    wr8(m, a4 + 0x38u, rd8(m, a4 + 0x41u));             /* 0x041CDE..0x041CE2 */
    wr8(m, a4 + 0x39u, 0u);                             /* 0x041CE6 clr.b $39(a4) */

    d2 = (uint32_t)(rd8(m, a4 + 0x42u) >> 4);           /* 0x041CEA..0x041CF0 */
    if ((int16_t)(uint16_t)d2 > 0x000D) {               /* 0x041CF2 cmpi.w #$d, d2 ; 0x041CF6 ble.b $41d04 */
        d2 = 0x000Du;                                   /* 0x041CF8 move.w #$d, d2 */
        wr8(m, a4 + 0x42u, (uint8_t)(0x0Du << 4));      /* 0x041CFC..0x041D00 */
    }
    wr16(m, a4 + 0x6Au, (uint16_t)d2);                  /* 0x041D04 move.w d2, $6a(a4) */

    d1 = (uint32_t)rd8(m, a4 + 0x43u);                  /* 0x041D08..0x041D0A */
    d2 = (uint32_t)rd8(m, a4 + 0x42u) << 16;            /* 0x041D0E..0x041D14 */
    d4 = d2 >> 8;                                       /* 0x041D16..0x041D18 */
    d2 = divs_w_41c60(d2, 0x0708);                      /* 0x041D1A divs.w #$708, d2 */
    d2 = set_word(d2, (uint16_t)(-(int16_t)(uint16_t)d2)); /* 0x041D1E neg.w d2 */
    d4 = divs_w_41c60(d4, 0x001E);                      /* 0x041D20 divs.w #$1e, d4 */

    r->d[0] = (0x0Du << 4) & 0xFFu;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x041D24 move.b $38(a4), d0 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;
    push_long(m, r, 0x00041D2Eu);                       /* 0x041D28 jsr $9e3a.l */
    sGl_009E3A(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 2);             /* 0x041D2E asr.l #$2, d0 */
    d7 = d0;                                            /* 0x041D30 move.l d0, d7 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x041D32 muls.w d1, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 10);                 /* 0x041D34..0x041D36 */
    wr32(m, a4 + 0x18u, d0);                            /* 0x041D38 move.l d0, $18(a4) */
    d0 = (uint32_t)((int32_t)(int16_t)d7 * (int32_t)(int16_t)d2); /* 0x041D3C..0x041D3E */
    d0 = (uint32_t)((int32_t)d0 >> 8);                  /* 0x041D40 asr.l #$8, d0 */
    wr32(m, a4 + 0x80u, d0);                            /* 0x041D42 move.l d0, $80(a4) */
    d7 = (uint32_t)((int32_t)(int16_t)d7 * (int32_t)(int16_t)d4); /* 0x041D46 muls.w d4, d7 */
    wr32(m, a4 + 0x78u, d7);                            /* 0x041D48 move.l d7, $78(a4) */

    r->d[0] = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);  /* 0x041D4C move.b $38(a4), d0 */
    push_long(m, r, 0x00041D56u);                       /* 0x041D50 jsr $9e26.l */
    sGl_009E26(m, r);
    d0 = (uint32_t)((int32_t)r->d[0] >> 2);             /* 0x041D56 asr.l #$2, d0 */
    d7 = d0;                                            /* 0x041D58 move.l d0, d7 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x041D5A muls.w d1, d0 */
    d0 = (uint32_t)((int32_t)d0 >> 10);                 /* 0x041D5C..0x041D5E */
    wr32(m, a4 + 0x1Cu, d0);                            /* 0x041D60 move.l d0, $1c(a4) */
    d0 = (uint32_t)((int32_t)(int16_t)d7 * (int32_t)(int16_t)d2); /* 0x041D64..0x041D66 */
    d0 = (uint32_t)((int32_t)d0 >> 8);                  /* 0x041D68 asr.l #$8, d0 */
    wr32(m, a4 + 0x84u, d0);                            /* 0x041D6A move.l d0, $84(a4) */
    d7 = (uint32_t)((int32_t)(int16_t)d7 * (int32_t)(int16_t)d4); /* 0x041D6E muls.w d4, d7 */
    wr32(m, a4 + 0x7Cu, d7);                            /* 0x041D70 move.l d7, $7c(a4) */

    wr32(m, a4 + 0x20u, 0u);                            /* 0x041D74 clr.l $20(a4) */
    d0 = (uint32_t)(uint8_t)(rd8(m, a4 + 0x38u) + 4u) >> 3; /* 0x041D78..0x041D80 */
    wr16(m, a4 + 0x68u, (uint16_t)d0);                  /* 0x041D82 move.w d0, $68(a4) */

    r->d[0] = d0;
    r->d[7] = d7;
    push_long(m, r, 0x00041D8Au);                       /* 0x041D86 jsr $4210c(pc) */
    sGl_04210C(m, r);
    push_long(m, r, 0x00041D8Eu);                       /* 0x041D8A jsr $4216c(pc) */
    sGl_04216C(m, r);

    if (rd8(m, a4 + 0x40u) == 2u) {                     /* 0x041D8E cmpi.b #$2, $40(a4) ; 0x041D94 beq.b $41da4 */
        wr8(m, a5 + 0x6214u, 0xFFu);                    /* 0x041DA4 move.b #$ff, $6214(a5) */
    } else {
        push_word(m, r, 0x001Eu);                       /* 0x041D96 move.w #$1e, -(a7) */
        push_long(m, r, 0x00041DA0u);                   /* 0x041D9A jsr $b562a.l */
        if (sGl_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x041DA0 addq.l #$2, a7 */
    }

    wr32(m, a4 + 0x04u, 0x00041DB2u);                   /* 0x041DAA move.l #$41db2, $4(a4) */
    push_long(m, r, 0x00041DB6u);                       /* 0x041DB2 jsr $41df6(pc) */
    if (sGl_041DF6(m, r) < 0)
        return -1;

    {
        uint32_t a3 = a4 + 0x90u;                       /* 0x041DB6 lea.l $90(a4), a3 */
        uint16_t cnt = 0u, dead = 0u;

        do {
            if (rd16(m, a3 + 0x02u) == 0u)              /* 0x041DBE tst.w $2(a3) ; 0x041DC2 bne.b $41dc6 */
                dead = (uint16_t)(dead + 1u);           /* 0x041DC4 addq.w #$1, d1 */
            a3 += 0x10u;                                /* 0x041DC6 adda.w #$10, a3 */
            cnt = (uint16_t)(cnt + 1u);                 /* 0x041DCA addq.w #$1, d0 */
        } while (cnt != 0x000Fu);                       /* 0x041DCC..0x041DD0 */
        r->a[3] = a3;
        r->d[0] = cnt;
        r->d[1] = dead;
        if (dead == 0x000Fu) {                          /* 0x041DD2 (no capture reaches it yet, not counted) */
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }
    }

    push_long(m, r, 0x00041DDEu);                       /* 0x041DDA jsr $41eaa(pc) */
    sGl_041EAA(m, r);
    push_long(m, r, 0x00041DE2u);                       /* 0x041DDE jsr $41f5e(pc) */
    if (sGl_041F5E(m, r) < 0)
        return -1;
    push_long(m, r, 0x00041DE6u);                       /* 0x041DE2 jsr $4200e(pc) */
    if (sGl_04200E(m, r) < 0)
        return -1;

    r->a[0] = 0x00041F82u;                              /* 0x041DE6 lea.l $41f82(pc), a0 */
    push_long(m, r, 0x00041DF0u);                       /* 0x041DEA jsr $2947a.l */
    if (Gl_02947A(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                      /* 0x041DF0 rts */
    return 0;
}
