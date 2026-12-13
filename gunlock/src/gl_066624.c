/* ROM 0x066624: update the diving enemy, from its launch countdown through
 * steering, firing, hit detection and destruction. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = ext.l(word at 0x9EF6 + (D0 & 0xFF)*2), A0 = 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009EF6u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = ext.l(word at 0x9F76 + (D0 & 0xFF)*2), A0 = 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x00009F76u + (uint32_t)(uint16_t)r->d[0] * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638 (local register-faithful copy preserving high bits of D2/D3): D1 = sin*D1, D0 = cos*D1. */
static void sGl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2 = (uint8_t)r->d[0];
    uint16_t d3 = (uint16_t)r->d[1];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;                 /* 0x04B638 move.b d0, d2 */
    r->d[3] = set_word(r->d[3], d3);                        /* 0x04B63A move.w d1, d3 */

    push_long(m, r, 0x0004B642u);                           /* 0x04B63C jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[1]);
    r->d[1] <<= 2;
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2;                 /* 0x04B64A move.b d2, d0 */
    push_long(m, r, 0x0004B652u);                           /* 0x04B64C jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)d3 * (int32_t)(int16_t)r->d[0]);
    r->d[0] <<= 2;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);

    r->a[7] += 4u;                                          /* 0x04B65A rts */
}

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t copy_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    unsigned length = rd8(m, fifo);
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->a[7] += 4u;
    return ring;
}

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void send_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int16_t)index;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    const uint16_t headers[] = {0x058Fu, 0x068Du, 0x068Eu};
    const uint32_t returns[] = {0x0B577Eu, 0x0B5798u, 0x0B57B2u};
    const uint8_t fields[][4] = {
        {rd8(m, a0), rd8(m, a0 + 2u), old, 0u},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 3u), rd8(m, a0 + 4u)},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 5u), rd8(m, a0 + 1u)},
    };
    for (unsigned packet = old == 0u ? 1u : 0u; packet < 3u; ++packet) {
        unsigned len = headers[packet] >> 8;
        wr16(m, fifo, headers[packet]);
        for (unsigned i = 0; i < len - 2u; ++i)
            wr8(m, fifo + 2u + i, fields[packet][i]);
        push_long(m, r, returns[packet]);
        ring = copy_sound_packet(m, r, fifo, ring);
    }
    r->d[1] = set_word(r->d[1], ring);
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch an enabled sound request through the sound table. */
static int dispatch_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x0B5EB4u)) {
        r->a[1] = 0xC00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint32_t target = 0x0B568Eu + (uint32_t)(int16_t)rd16(m, 0x0B568Eu + 2u * rd8(m, a0));
        r->a[0] = a0 + 1u;
        push_long(m, r, 0x0B5682u);
        if (target != 0x0B574Eu)
            return -1;
        send_sound(m, r);
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));
    }
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return dispatch_sound(m, r);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0307F4: accumulate active locks on this object. */
static int sub_0307F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_0307F8(m, r);
}

/* ROM 0x030880: detach the two banks of locks, preserving both BSR frames. */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;
    return Gl_030884(m, r);

}

/* ROM 0x03A606: allocate a slot, alternating forward and backward scans. */
static int sub_03A606(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);
    uint32_t toggle = r->a[5] + 0x620Du;
    uint8_t flip = (uint8_t)~rd8(m, toggle);
    wr8(m, toggle, flip);
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = flip & 0x80u ? 0x41DE08u - (i + 1u) * 0x80u : 0x41C608u + i * 0x80u;
        if (rd16(m, slot)) continue;
        r->a[1] = slot;
        wr16(m, slot, r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x394B4u + (int16_t)r->d[3] * 4u));
        for (unsigned j = 0; j < 3; ++j) wr32(m, slot + 8u + j * 4u, r->d[j]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr32(m, slot + 0x24u, 0x07FF07FFu);
        r->a[7] += 8u;
        return 0;
    }
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x03A51A: allocate a slot, alternating forward and backward scans. */
static int sub_03A51A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[7]);
    uint32_t toggle = r->a[5] + 0x620Au;
    uint8_t flip = (uint8_t)~rd8(m, toggle);
    wr8(m, toggle, flip);
    for (unsigned i = 0; i < 32u; ++i) {
        uint32_t slot = flip & 0x80u ? 0x419A08u - (i + 1u) * 0x80u : 0x418A08u + i * 0x80u;
        if (rd16(m, slot)) continue;
        r->a[1] = slot;
        wr16(m, slot, r->d[3]);
        wr32(m, slot + 4u, rd32(m, 0x39434u + (int16_t)r->d[3] * 4u));
        for (unsigned j = 0; j < 3; ++j) wr32(m, slot + 8u + j * 4u, r->d[j]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr32(m, slot + 0x24u, 0x07FF07FFu);
        r->a[7] += 8u;
        return 0;
    }
    r->a[1] = 0;
    r->a[7] += 8u;
    return 0;
}

/* ROM 0x049E5C: initialize limb timer record at (A3) with period D0.b */
static void sub_049E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    wr8(m, a3, 0u);                                /* 0x049E5C sf.b (a3) */
    wr8(m, a3 + 1u, (uint8_t)r->d[0]);             /* 0x049E5E move.b d0,$1(a3) */
    wr16(m, a3 + 2u, 0u);                          /* 0x049E62 clr.w $2(a3) */
    r->a[7] += 4u;                                 /* 0x049E66 rts */
}

/* ROM 0x03A8EA: select nearest active player slot into A1 */
static void sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint8_t d4b;

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03A8EA movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    d4b = rd8(m, a5 - 0x34EEu);                    /* 0x03A8F0 move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {           /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                    /* 0x03A92A */
        r->a[7] += 4u;
        return;
    }
    if ((d4b & 1u) == 0u) {                        /* 0x03A8FC..0x03A900 */
        r->a[1] = a5 - 0x33ECu;                    /* 0x03A930 */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, r->d[1]);                      /* 0x03A902 */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4]) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
}

/* ROM 0x047DEA: initialize animation descriptor at A3 from tables 0x047ECC (D1) / 0x047EEC (D0) */
static void sub_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                          /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)((int32_t)(int16_t)r->d[1] * 4))); /* 0x047DEE */
    a0 = rd32(m, 0x00047EECu + (uint32_t)((int32_t)(int16_t)r->d[0] * 4)); /* 0x047DF6 */
    wr32(m, a3 + 0x08u, rd32(m, a0));              /* 0x047DFC move.l (a0)+,$8(a3) */
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));              /* 0x047E00 move.w (a0)+,$2(a3) */
    a0 += 2u;
    wr32(m, a3 + 0x04u, a0);                       /* 0x047E04 move.l a0,$4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x047E08 rts */
}

/* ROM 0x048FA0: 8-way (d0 byte, quadrant) sine/cosine lookup.
 * D0.b selects the angle slice, D1 = radius: D1 = 40*D1, D0 = ((D0+4)&0xF8),
 * the slice handler rotates/negates the byte, EA = 0x49078 + (D0+D1).w, and the
 * two longs there come back in D0/D1 (order and signs per handler). A0 = EA+4.
 * Its jump table at 0x048FB8 has 8 entries: 0x48FD8 0x48FE6 0x48FFA 0x4900E
 * 0x49024 0x4903A 0x49052 0x49066. */
static void s048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;
    uint32_t ea, v0, v1;
    uint8_t  b;
    int      h;

    d1w = (uint16_t)(d1w << 2);            /* 0x048FA2 lsl.w #2,d1 */
    d1w = (uint16_t)(d1w + d2w);           /* 0x048FA4 add.w d2,d1 */
    d1w = (uint16_t)(d1w << 3);            /* 0x048FA6 lsl.w #3,d1 */

    d0w = (uint16_t)(uint8_t)((uint8_t)d0w + 4u);  /* 0x048FA8 addq.b #4,d0 */
    d0w = (uint16_t)(d0w & 0x00F8u);               /* 0x048FAA andi.w #$f8,d0 */
    h = (int)((d0w >> 5) & 7u);                    /* 0x048FAE..0x048FB2 */

    b = (uint8_t)d0w;
    switch (h) {
    case 0:                                        /* 0x048FD8 */
        break;
    case 1:                                        /* 0x048FE6 */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0x40u);                  /* addi.b #$40 */
        break;
    case 2:                                        /* 0x048FFA */
        b = (uint8_t)(b - 0x40u);                  /* subi.b #$40 */
        break;
    case 3:                                        /* 0x04900E */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0x80u);                  /* addi.b #$80 */
        break;
    case 4:                                        /* 0x049024 */
        b = (uint8_t)(b - 0x80u);                  /* subi.b #$80 */
        break;
    case 5:                                        /* 0x04903A */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        b = (uint8_t)(b + 0xC0u);                  /* addi.b #$c0 */
        break;
    case 6:                                        /* 0x049052 */
        b = (uint8_t)(b - 0xC0u);                  /* subi.b #$c0 */
        break;
    default:                                       /* 0x049066 */
        b = (uint8_t)(0u - b);                     /* neg.b d0 */
        break;
    }
    d0w = (uint16_t)((d0w & 0xFF00u) | b);
    d0w = (uint16_t)(d0w + d1w);                   /* add.w d1,d0 */
    ea = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;

    v0 = rd32(m, ea);                              /* move.l (a0)+,... */
    v1 = rd32(m, ea + 4u);                         /* move.l (a0),... */

    switch (h) {
    case 0:                                        /* d0 = [ea], d1 = [ea+4] */
        r->d[0] = v0;
        r->d[1] = v1;
        break;
    case 1:                                        /* d1 = [ea], d0 = [ea+4] */
        r->d[1] = v0;
        r->d[0] = v1;
        break;
    case 2:                                        /* d1 = [ea], d0 = -[ea+4] */
        r->d[1] = v0;
        r->d[0] = (uint32_t)(-(int32_t)v1);
        break;
    case 3:                                        /* d0 = [ea], d1 = [ea+4], -d0 */
        r->d[0] = (uint32_t)(-(int32_t)v0);
        r->d[1] = v1;
        break;
    case 4:                                        /* d0 = [ea], d1 = [ea+4], both neg */
        r->d[0] = (uint32_t)(-(int32_t)v0);
        r->d[1] = (uint32_t)(-(int32_t)v1);
        break;
    case 5:                                        /* d1 = [ea], d0 = [ea+4], both neg */
        r->d[1] = (uint32_t)(-(int32_t)v0);
        r->d[0] = (uint32_t)(-(int32_t)v1);
        break;
    case 6:                                        /* d1 = [ea], d0 = [ea+4], -d1 */
        r->d[1] = (uint32_t)(-(int32_t)v0);
        r->d[0] = v1;
        break;
    default:                                       /* d0 = [ea], d1 = [ea+4], -d1 */
        r->d[0] = v0;
        r->d[1] = (uint32_t)(-(int32_t)v1);
        break;
    }
    r->a[0] = ea + 4u;
    r->a[7] += 4u;                                 /* rts */
}

/* 0x04B69A: Quantize facing with hysteresis. */
static int sub_04B69A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    /* 0x04B69A addq.b  #$4, d0                    */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 4u);
    /* 0x04B69C andi.b  #$f8, d0                   */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0xF8u);
    /* 0x04B6A0 bclr.b  #$3, d0                    */ unsigned old_bit = r->d[0] & (1u << 3u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & ~(1u << 3u));
    /* 0x04B6A4 beq.b   $4b6b8                     */ if ((old_bit) == 0u) goto L04B6B8;
    /* 0x04B6A6 move.b  d0, d2                     */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    /* 0x04B6A8 sub.b   d1, d2                     */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[2] - r->d[1]);
    /* 0x04B6AA bpl.b   $4b6ae                     */ if ((int8_t)r->d[2] >= 0) goto L04B6AE;
    /* 0x04B6AC neg.b   d2                         */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0u - r->d[2]);
L04B6AE:
    /* 0x04B6AE cmpi.b  #$10, d2                   */
    /* 0x04B6B2 bhi.b   $4b6b8                     */ if ((uint8_t)r->d[2] > 0x10u) goto L04B6B8;
    /* 0x04B6B4 move.b  d1, d0                     */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[1]);
    /* 0x04B6B6 rts                                */ r->a[7] += 4u;
    return 0;
L04B6B8:
    /* 0x04B6B8 move.b  d0, d1                     */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    /* 0x04B6BA rts                                */ r->a[7] += 4u;
    return 0;
}

/* 0x049AC0: Launch an object and queue its sound. */
static int sub_049AC0(const f3mem_t *m, f3regs_t *r)
{
    /* 0x049AC0 tst.b   -$34ef(a5)                 */
    /* 0x049AC4 beq.b   $49b1a                     */ if (rd8(m, r->a[5] - 0x34EFu) == 0) goto L049B1A;
    /* 0x049AC6 tst.b   -$5ce4(a5)                 */
    /* 0x049ACA bne.b   $49b1a                     */ if (rd8(m, r->a[5] - 0x5CE4u) != 0) goto L049B1A;
    /* 0x049ACC moveq   #$3, d3                    */ r->d[3] = 3u;
    /* 0x049ACE jsr     $3a51a.l                   */ push_long(m, r, 0x049AD4u);
    if (sub_03A51A(m, r) < 0) return -1;
    /* 0x049AD4 beq.b   $49b1a                     */ if (r->a[1] == 0) goto L049B1A;
    /* 0x049AD6 move.l  a0, $68(a1)                */ wr32(m, r->a[1] + 0x68u, r->a[0]);
    /* 0x049ADA sub.l   (a0)+, d0                  */ r->d[0] = r->d[0] - rd32(m, r->a[0]);
    r->a[0] += 4u;
    /* 0x049ADC sub.l   (a0), d1                   */ r->d[1] = r->d[1] - rd32(m, r->a[0]);
    /* 0x049ADE movem.l d0-d1, $70(a1)             */ wr32(m, r->a[1] + 0x70u, r->d[0]);
    wr32(m, r->a[1] + 0x70u + 4u, r->d[1]);
    /* 0x049AE4 addi.b  #$8, d5                    */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 8u);
    /* 0x049AE8 andi.w  #$f0, d5                   */ r->d[5] = set_word(r->d[5], r->d[5] & 0xF0u);
    /* 0x049AEC move.b  d5, d0                     */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[5]);
    /* 0x049AEE lsr.w   #$4, d5                    */ r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 4u);
    /* 0x049AF0 move.w  d5, $38(a1)                */ wr16(m, r->a[1] + 0x38u, r->d[5]);
    /* 0x049AF4 move.w  -$5cf0(a5), d1             */ r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x049AF8 move.w  $49aa0(pc, d1.w * 2), d1   */ r->d[1] = set_word(r->d[1], rd16(m, 0x49AA0u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u));
    /* 0x049AFE jsr     $4b638.l                   */ push_long(m, r, 0x049B04u);
    sGl_04B638(m, r);
    /* 0x049B04 movem.l d0-d1, $18(a1)             */ wr32(m, r->a[1] + 0x18u, r->d[0]);
    wr32(m, r->a[1] + 0x18u + 4u, r->d[1]);
    /* 0x049B0A move.w  #$1f, -(a7)                */ push_word(m, r, 0x1Fu);
    /* 0x049B0E jsr     $b562a.l                   */ push_long(m, r, 0x049B14u);
    if (request_sound(m, r) < 0) return -1;
    /* 0x049B14 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x049B16 moveq   #$ff, d0                   */ r->d[0] = 0xFFFFFFFFu;
    /* 0x049B18 rts                                */ r->a[7] += 4u;
    return 0;
L049B1A:
    /* 0x049B1A moveq   #$0, d0                    */ r->d[0] = 0u;
    /* 0x049B1C rts                                */ r->a[7] += 4u;
    return 0;
}

int Gl_066624(const f3mem_t *m, f3regs_t *r)
{
    /* The object runner calls the frame routine saved at A4+4.
     * Dispatch by entry PC so a fresh call still runs the initializer. */
    switch (r->pc) {
    case 0x06666Eu: goto L06666E;
    case 0x0666DAu: goto L0666DA;
    case 0x0666FCu: goto L0666FC;
    case 0x06675Au: goto L06675A;
    case 0x0667ECu: goto L0667EC;
    case 0x066904u: goto L066904;
    case 0x066920u: goto L066920;
    case 0x0669BAu: goto L0669BA;
    case 0x0669E0u: goto L0669E0;
    case 0x066B2Cu: goto L066B2C;
    case 0x066BE6u: goto L066BE6;
    case 0x066C0Cu: goto L066C0C;
    case 0x066C52u: goto L066C52;
    default: break;
    }

    /* 0x066624 move.b  $43(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x43u));
    /* 0x066628 lsl.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 8u);
    /* 0x06662A move.w  d0, $38(a4)                */ wr16(m, r->a[4] + 0x38u, r->d[0]);
    /* 0x06662E move.w  d0, $98(a4)                */ wr16(m, r->a[4] + 0x98u, r->d[0]);
    /* 0x066632 move.w  d0, $9a(a4)                */ wr16(m, r->a[4] + 0x9Au, r->d[0]);
    /* 0x066636 move.w  d0, $68(a4)                */ wr16(m, r->a[4] + 0x68u, r->d[0]);
    /* 0x06663A move.b  $38(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x06663E move.w  #$4c0, d1                  */ r->d[1] = set_word(r->d[1], 0x4C0u);
    /* 0x066642 jsr     $4b638.l                   */ push_long(m, r, 0x066648u);
    sGl_04B638(m, r);
    /* 0x066648 movem.l d0-d1, $18(a4)             */ wr32(m, r->a[4] + 0x18u, r->d[0]);
    wr32(m, r->a[4] + 0x18u + 4u, r->d[1]);
    /* 0x06664E clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x066652 move.l  $10(a4), $a8(a4)           */ wr32(m, r->a[4] + 0xA8u, rd32(m, r->a[4] + 0x10u));
    /* 0x066658 move.l  #$4000, $10(a4)            */ wr32(m, r->a[4] + 0x10u, 0x4000u);
    /* 0x066660 move.l  #$6666e, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6666Eu);
    /* 0x066668 move.w  #$20, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x20u);
L06666E:
    /* 0x06666E subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x066672 bmi.b   $66676                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L066676;
    /* 0x066674 rts                                */ r->a[7] += 4u;
    return 0;

    /* Save the origin and select the initial flight pattern. */
L066676:
    /* 0x066676 move.w  #$28, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x28u);
    /* 0x06667C movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x066682 movem.l d0-d2, $78(a4)             */ wr32(m, r->a[4] + 0x78u, r->d[0]);
    wr32(m, r->a[4] + 0x78u + 4u, r->d[1]);
    wr32(m, r->a[4] + 0x78u + 8u, r->d[2]);
    /* 0x066688 moveq   #$2, d0                    */ r->d[0] = 2u;
    /* 0x06668A moveq   #$6, d1                    */ r->d[1] = 6u;
    /* 0x06668C lea.l   $b0(a4), a3                */ r->a[3] = r->a[4] + 0xB0u;
    /* 0x066690 jsr     $47dea.l                   */ push_long(m, r, 0x066696u);
    sub_047DEA(m, r);
    /* 0x066696 move.w  $2(a4), d0                 */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 2u));
    /* 0x06669A andi.w  #$f, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] & 0xFu);
    /* 0x06669E lsl.w   #$3, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 3u);
    /* 0x0666A0 add.w   -$5cf0(a5), d0             */ r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, r->a[5] - 0x5CF0u));
    /* 0x0666A4 neg.w   d0                         */ r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x0666A6 addi.w  #$90, d0                   */ r->d[0] = set_word(r->d[0], r->d[0] + 0x90u);
    /* 0x0666AA ext.l   d0                         */ r->d[0] = (int32_t)(int16_t)r->d[0];
    /* 0x0666AC asl.l   #$7, d0                    */ r->d[0] = r->d[0] << 7u;
    /* 0x0666AE move.l  d0, $74(a4)                */ wr32(m, r->a[4] + 0x74u, r->d[0]);
    /* 0x0666B2 sf.b    $64(a4)                    */ wr8(m, r->a[4] + 0x64u, 0u);
    /* 0x0666B6 moveq   #$0, d0                    */ r->d[0] = 0u;
    /* 0x0666B8 move.b  $41(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x41u));
    /* 0x0666BC move.w  d0, $66(a4)                */ wr16(m, r->a[4] + 0x66u, r->d[0]);
    /* 0x0666C0 cmpi.b  #$2, $42(a4)               */
    /* 0x0666C6 beq.w   $667e4                     */ if (rd8(m, r->a[4] + 0x42u) == 2u) goto L0667E4;
    /* 0x0666CA cmpi.b  #$3, $42(a4)               */
    /* 0x0666D0 bcc.b   $666f4                     */ if (rd8(m, r->a[4] + 0x42u) >= 3u) goto L0666F4;
    /* 0x0666D2 move.l  #$666da, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x666DAu);
L0666DA:
    /* 0x0666DA subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x0666DE bmi.w   $667e4                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L0667E4;
    /* 0x0666E2 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x0666E8 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x0666EC add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x0666F0 bra.w   $66c78                     */ goto L066C78;
L0666F4:
    /* 0x0666F4 move.l  #$666fc, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x666FCu);
L0666FC:
    /* 0x0666FC subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x066700 bmi.b   $66752                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L066752;
    /* 0x066702 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066708 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x06670C add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x066710 move.l  $a8(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0xA8u);
    /* 0x066714 sub.l   -$2960(a5), d0             */ r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2960u);
    /* 0x066718 sub.l   $10(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x10u);
    /* 0x06671C asr.l   #$6, d0                    */ r->d[0] = (int32_t)r->d[0] >> 6u;
    /* 0x06671E cmpi.l  #$500, d0                  */
    /* 0x066724 ble.b   $6672e                     */ if ((int32_t)r->d[0] <= (int32_t)0x500u) goto L06672E;
    /* 0x066726 move.l  #$500, d0                  */ r->d[0] = 0x500u;
    /* 0x06672C bra.b   $66738                     */ goto L066738;
L06672E:
    /* 0x06672E cmpi.l  #$0, d0                    */
    /* 0x066734 bge.b   $66738                     */ if ((int32_t)r->d[0] >= (int32_t)0u) goto L066738;
    /* 0x066736 moveq   #$0, d0                    */ r->d[0] = 0u;
L066738:
    /* 0x066738 sub.l   $20(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x20u);
    /* 0x06673C asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x06673E add.l   d0, $20(a4)                */ wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) + r->d[0]);
    /* 0x066742 move.l  $20(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x20u);
    /* 0x066746 add.l   $10(a4), d0                */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x10u);
    /* 0x06674A move.l  d0, $10(a4)                */ wr32(m, r->a[4] + 0x10u, r->d[0]);
    /* 0x06674E bra.w   $66c78                     */ goto L066C78;
L066752:
    /* 0x066752 move.l  #$6675a, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x6675Au);

    /* Turn toward the vertical and ease into the dive. */
L06675A:
    /* 0x06675A move.b  #$c0, d2                   */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0xC0u);
    /* 0x06675E cmp.b   $98(a4), d2                */
    /* 0x066762 beq.w   $667e4                     */ if ((uint8_t)r->d[2] == rd8(m, r->a[4] + 0x98u)) goto L0667E4;
    /* 0x066766 move.w  $98(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x98u));
    /* 0x06676A move.w  #$280, d1                  */ r->d[1] = set_word(r->d[1], 0x280u);
    /* 0x06676E jsr     $3a982.l                   */ push_long(m, r, 0x066774u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x066774 move.w  d0, $98(a4)                */ wr16(m, r->a[4] + 0x98u, r->d[0]);
    /* 0x066778 move.b  $98(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x98u));
    /* 0x06677C move.b  $9a(a4), d1                */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x9Au));
    /* 0x066780 jsr     $4b69a.l                   */ push_long(m, r, 0x066786u);
    if (sub_04B69A(m, r) < 0) return -1;
    /* 0x066786 move.b  d0, $38(a4)                */ wr8(m, r->a[4] + 0x38u, r->d[0]);
    /* 0x06678A move.b  d1, $9a(a4)                */ wr8(m, r->a[4] + 0x9Au, r->d[1]);
    /* 0x06678E move.b  $98(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x98u));
    /* 0x066792 move.w  #$300, d1                  */ r->d[1] = set_word(r->d[1], 0x300u);
    /* 0x066796 jsr     $4b638.l                   */ push_long(m, r, 0x06679Cu);
    sGl_04B638(m, r);
    /* 0x06679C sub.l   $18(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);
    /* 0x0667A0 sub.l   $1c(a4), d1                */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0x1Cu);
    /* 0x0667A4 move.l  #$fffffc80, d2             */ r->d[2] = 0xFFFFFC80u;
    /* 0x0667AA sub.l   $20(a4), d2                */ r->d[2] = r->d[2] - rd32(m, r->a[4] + 0x20u);
    /* 0x0667AE asr.l   #$6, d0                    */ r->d[0] = (int32_t)r->d[0] >> 6u;
    /* 0x0667B0 asr.l   #$6, d1                    */ r->d[1] = (int32_t)r->d[1] >> 6u;
    /* 0x0667B2 asr.l   #$5, d2                    */ r->d[2] = (int32_t)r->d[2] >> 5u;
    /* 0x0667B4 add.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);
    /* 0x0667B8 add.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[1]);
    /* 0x0667BC add.l   d2, $20(a4)                */ wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) + r->d[2]);
    /* 0x0667C0 movem.l $18(a4), d0-d2             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x0667C6 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x0667CA add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x0667CE add.l   d2, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]);
    /* 0x0667D2 bpl.b   $667dc                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= 0) goto L0667DC;
    /* 0x0667D4 clr.l   $10(a4)                    */ wr32(m, r->a[4] + 0x10u, 0u);
    /* 0x0667D8 clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
L0667DC:
    /* 0x0667DC jsr     $67158(pc)                 */ push_long(m, r, 0x0667E0u);
    if (Gl_067158(m, r) < 0) return -1;
    /* 0x0667E0 bra.w   $66c78                     */ goto L066C78;
L0667E4:
    /* 0x0667E4 move.l  #$667ec, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x667ECu);
L0667EC:
    /* 0x0667EC tst.l   $10(a4)                    */
    /* 0x0667F0 beq.w   $6689c                     */ if (rd32(m, r->a[4] + 0x10u) == 0) goto L06689C;
    /* 0x0667F4 move.b  #$c0, d2                   */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0xC0u);
    /* 0x0667F8 move.w  $98(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x98u));
    /* 0x0667FC move.w  #$400, d1                  */ r->d[1] = set_word(r->d[1], 0x400u);
    /* 0x066800 jsr     $3a982.l                   */ push_long(m, r, 0x066806u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x066806 move.w  d0, $98(a4)                */ wr16(m, r->a[4] + 0x98u, r->d[0]);
    /* 0x06680A move.b  $98(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x98u));
    /* 0x06680E move.b  $9a(a4), d1                */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x9Au));
    /* 0x066812 jsr     $4b69a.l                   */ push_long(m, r, 0x066818u);
    if (sub_04B69A(m, r) < 0) return -1;
    /* 0x066818 move.b  d0, $38(a4)                */ wr8(m, r->a[4] + 0x38u, r->d[0]);
    /* 0x06681C move.b  d1, $9a(a4)                */ wr8(m, r->a[4] + 0x9Au, r->d[1]);
    /* 0x066820 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066826 asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x066828 sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x06682C cmpi.b  #$2, $42(a4)               */
    /* 0x066832 bcc.b   $66842                     */ if (rd8(m, r->a[4] + 0x42u) >= 2u) goto L066842;
    /* 0x066834 cmpi.l  #$8000, $10(a4)            */
    /* 0x06683C ble.b   $66842                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) <= (int32_t)0x8000u) goto L066842;
    /* 0x06683E sub.l   -$294c(a5), d1             */ r->d[1] = r->d[1] - rd32(m, r->a[5] - 0x294Cu);
L066842:
    /* 0x066842 asr.l   #$3, d1                    */ r->d[1] = (int32_t)r->d[1] >> 3u;
    /* 0x066844 sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x066848 move.l  $10(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x06684C lsr.l   #$4, d0                    */ r->d[0] = r->d[0] >> 4u;
    /* 0x06684E cmpi.l  #$800, d0                  */
    /* 0x066854 bls.b   $6685e                     */ if (r->d[0] <= 0x800u) goto L06685E;
    /* 0x066856 move.l  #$800, d0                  */ r->d[0] = 0x800u;
    /* 0x06685C bra.b   $6686c                     */ goto L06686C;
L06685E:
    /* 0x06685E cmpi.l  #$220, d0                  */
    /* 0x066864 bcc.b   $6686c                     */ if (r->d[0] >= 0x220u) goto L06686C;
    /* 0x066866 move.l  #$220, d0                  */ r->d[0] = 0x220u;
L06686C:
    /* 0x06686C neg.l   d0                         */ r->d[0] = 0u - r->d[0];
    /* 0x06686E sub.l   $20(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x20u);
    /* 0x066872 asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x066874 add.l   d0, $20(a4)                */ wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) + r->d[0]);
    /* 0x066878 movem.l $18(a4), d0-d2             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x06687E add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x066882 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x066886 add.l   d2, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]);
    /* 0x06688A bpl.b   $66894                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= 0) goto L066894;
    /* 0x06688C clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x066890 clr.l   $10(a4)                    */ wr32(m, r->a[4] + 0x10u, 0u);
L066894:
    /* 0x066894 jsr     $67158(pc)                 */ push_long(m, r, 0x066898u);
    if (Gl_067158(m, r) < 0) return -1;
    /* 0x066898 bra.w   $66c78                     */ goto L066C78;

    /* Select a player or a scripted target. */
L06689C:
    /* 0x06689C clr.w   $9c(a4)                    */ wr16(m, r->a[4] + 0x9Cu, 0u);
    /* 0x0668A0 subq.w  #$1, $66(a4)               */ wr16(m, r->a[4] + 0x66u, rd16(m, r->a[4] + 0x66u) - 1u);
    /* 0x0668A4 bmi.w   $669d8                     */ if ((int16_t)rd16(m, r->a[4] + 0x66u) < 0) goto L0669D8;
    /* 0x0668A8 tst.w   -$5ce2(a5)                 */
    /* 0x0668AC bne.w   $669d8                     */ if (rd16(m, r->a[5] - 0x5CE2u) != 0) goto L0669D8;
    /* 0x0668B0 move.w  #$1e, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x1Eu);
    /* 0x0668B6 move.w  -$7f0a(a5), d0             */ r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x0668BA add.w   $2(a4), d0                 */ r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, r->a[4] + 2u));
    /* 0x0668BE btst.b  #$0, -$7f0a(a5)            */
    /* 0x0668C4 bne.b   $668ce                     */ if ((rd8(m, r->a[5] - 0x7F0Au) & (1u << 0u)) != 0u) goto L0668CE;
    /* 0x0668C6 move.b  #$40, $68(a4)              */ wr8(m, r->a[4] + 0x68u, 0x40u);
    /* 0x0668CC bra.b   $668d4                     */ goto L0668D4;
L0668CE:
    /* 0x0668CE move.b  #$c0, $68(a4)              */ wr8(m, r->a[4] + 0x68u, 0xC0u);
L0668D4:
    /* 0x0668D4 move.l  #$66904, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x66904u);
    /* 0x0668DC move.w  $2(a4), d0                 */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 2u));
    /* 0x0668E0 andi.w  #$f, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] & 0xFu);
    /* 0x0668E4 lsl.w   #$2, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] << 2u);
    /* 0x0668E6 add.w   $66(a4), d0                */ r->d[0] = set_word(r->d[0], r->d[0] + rd16(m, r->a[4] + 0x66u));
    /* 0x0668EA move.w  $66a6c(pc, d0.w * 2), d0    */ r->d[0] = set_word(r->d[0], rd16(m, 0x66A6Cu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u));
    /* 0x0668F0 bmi.b   $66904                     */ if ((int16_t)r->d[0] < 0) goto L066904;
    /* 0x0668F2 move.l  $66aec(pc, d0.w * 4), $70(a4) */ wr32(m, r->a[4] + 0x70u, rd32(m, 0x66AECu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u));
    /* 0x0668FA move.l  #$66920, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x66920u);
    /* 0x066902 bra.b   $66920                     */ goto L066920;
L066904:
    /* 0x066904 jsr     $3a8ea.l                   */ push_long(m, r, 0x06690Au);
    sub_03A8EA(m, r);
    /* 0x06690A move.l  $8(a1), d0                 */ r->d[0] = rd32(m, r->a[1] + 8u);
    /* 0x06690E sub.l   -$2968(a5), d0             */ r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x066912 move.l  d0, $70(a4)                */ wr32(m, r->a[4] + 0x70u, r->d[0]);
    /* 0x066916 move.l  $8(a1), d0                 */ r->d[0] = rd32(m, r->a[1] + 8u);
    /* 0x06691A sub.l   $8(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 8u);
    /* 0x06691E bra.b   $6692c                     */ goto L06692C;
L066920:
    /* 0x066920 move.l  $8(a4), d0                 */ r->d[0] = rd32(m, r->a[4] + 8u);
    /* 0x066924 sub.l   -$2968(a5), d0             */ r->d[0] = r->d[0] - rd32(m, r->a[5] - 0x2968u);
    /* 0x066928 sub.l   $70(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x70u);
L06692C:
    /* 0x06692C bpl.b   $66930                     */ if ((int32_t)r->d[0] >= 0) goto L066930;
    /* 0x06692E neg.l   d0                         */ r->d[0] = 0u - r->d[0];
L066930:
    /* 0x066930 tst.w   $60(a4)                    */
    /* 0x066934 bmi.b   $6693c                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L06693C;
    /* 0x066936 subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x06693A bpl.b   $66946                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L066946;
L06693C:
    /* 0x06693C cmpi.l  #$1400, d0                 */
    /* 0x066942 bls.w   $669ac                     */ if (r->d[0] <= 0x1400u) goto L0669AC;
L066946:
    /* 0x066946 movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x06694C movem.l $70(a4), d2-d3             */ r->d[2] = rd32(m, r->a[4] + 0x70u);
    r->d[3] = rd32(m, r->a[4] + 0x70u + 4u);
    /* 0x066952 add.l   -$2968(a5), d2             */ r->d[2] = r->d[2] + rd32(m, r->a[5] - 0x2968u);
    /* 0x066956 jsr     $afa4.l                    */ push_long(m, r, 0x06695Cu);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x06695C move.b  d0, d2                     */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    /* 0x06695E move.w  #$180, d1                  */ r->d[1] = set_word(r->d[1], 0x180u);
    /* 0x066962 move.w  #$340, d4                  */ r->d[4] = set_word(r->d[4], 0x340u);
    /* 0x066966 sub.b   $68(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] - rd8(m, r->a[4] + 0x68u));
    /* 0x06696A addi.b  #$18, d0                   */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0x18u);
    /* 0x06696E cmpi.b  #$30, d0                   */
    /* 0x066972 bls.b   $6697c                     */ if ((uint8_t)r->d[0] <= 0x30u) goto L06697C;
    /* 0x066974 move.w  #$600, d1                  */ r->d[1] = set_word(r->d[1], 0x600u);
    /* 0x066978 move.w  #$240, d4                  */ r->d[4] = set_word(r->d[4], 0x240u);
L06697C:
    /* 0x06697C move.w  $68(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x68u));
    /* 0x066980 jsr     $3a982.l                   */ push_long(m, r, 0x066986u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x066986 move.w  d0, $68(a4)                */ wr16(m, r->a[4] + 0x68u, r->d[0]);
    /* 0x06698A lsr.w   #$8, d0                    */ r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 8u);
    /* 0x06698C move.w  d4, d1                     */ r->d[1] = set_word(r->d[1], r->d[4]);
    /* 0x06698E jsr     $4b638.l                   */ push_long(m, r, 0x066994u);
    sGl_04B638(m, r);
    /* 0x066994 sub.l   $18(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);
    /* 0x066998 sub.l   $1c(a4), d1                */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0x1Cu);
    /* 0x06699C asr.l   #$4, d0                    */ r->d[0] = (int32_t)r->d[0] >> 4u;
    /* 0x06699E asr.l   #$4, d1                    */ r->d[1] = (int32_t)r->d[1] >> 4u;
    /* 0x0669A0 add.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);
    /* 0x0669A4 add.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[1]);
    /* 0x0669A8 bra.w   $66a04                     */ goto L066A04;
L0669AC:
    /* 0x0669AC move.l  #$669ba, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x669BAu);
    /* 0x0669B4 move.w  #$f, $60(a4)               */ wr16(m, r->a[4] + 0x60u, 0xFu);
L0669BA:
    /* 0x0669BA subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x0669BE bmi.w   $66b00                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L066B00;
    /* 0x0669C2 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x0669C8 asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x0669CA asr.l   #$4, d1                    */ r->d[1] = (int32_t)r->d[1] >> 4u;
    /* 0x0669CC sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x0669D0 sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x0669D4 bra.w   $66a04                     */ goto L066A04;
L0669D8:
    /* 0x0669D8 move.l  #$669e0, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x669E0u);
L0669E0:
    /* 0x0669E0 move.w  #$600, d1                  */ r->d[1] = set_word(r->d[1], 0x600u);
    /* 0x0669E4 move.b  $38(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x0669E8 jsr     $4b638.l                   */ push_long(m, r, 0x0669EEu);
    sGl_04B638(m, r);
    /* 0x0669EE sub.l   $18(a4), d0                */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 0x18u);
    /* 0x0669F2 sub.l   $1c(a4), d1                */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0x1Cu);
    /* 0x0669F6 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x0669F8 asr.l   #$5, d1                    */ r->d[1] = (int32_t)r->d[1] >> 5u;
    /* 0x0669FA add.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[0]);
    /* 0x0669FE add.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[1]);
    /* 0x066A02 bra.b   $66a5a                     */ goto L066A5A;
L066A04:
    /* 0x066A04 jsr     $3a8ea.l                   */ push_long(m, r, 0x066A0Au);
    sub_03A8EA(m, r);
    /* 0x066A0A movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x066A10 movem.l $8(a1), d2-d3              */ r->d[2] = rd32(m, r->a[1] + 8u);
    r->d[3] = rd32(m, r->a[1] + 8u + 4u);
    /* 0x066A16 jsr     $afa4.l                    */ push_long(m, r, 0x066A1Cu);
    if (Gl_00AFA4(m, r) < 0) return -1;
    /* 0x066A1C move.b  d0, d2                     */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(r->d[0]);
    /* 0x066A1E move.w  $98(a4), d0                */ r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x98u));
    /* 0x066A22 addi.w  #$18, $9c(a4)              */ wr16(m, r->a[4] + 0x9Cu, rd16(m, r->a[4] + 0x9Cu) + 0x18u);
    /* 0x066A28 cmpi.w  #$400, $9c(a4)             */
    /* 0x066A2E bls.b   $66a36                     */ if (rd16(m, r->a[4] + 0x9Cu) <= 0x400u) goto L066A36;
    /* 0x066A30 move.w  #$400, $9c(a4)             */ wr16(m, r->a[4] + 0x9Cu, 0x400u);
L066A36:
    /* 0x066A36 move.w  $9c(a4), d1                */ r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x9Cu));
    /* 0x066A3A jsr     $3a982.l                   */ push_long(m, r, 0x066A40u);
    if (Gl_03A982(m, r) < 0) return -1;
    /* 0x066A40 move.w  d0, $98(a4)                */ wr16(m, r->a[4] + 0x98u, r->d[0]);
    /* 0x066A44 move.b  $98(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x98u));
    /* 0x066A48 move.b  $9a(a4), d1                */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x9Au));
    /* 0x066A4C jsr     $4b69a.l                   */ push_long(m, r, 0x066A52u);
    if (sub_04B69A(m, r) < 0) return -1;
    /* 0x066A52 move.b  d0, $38(a4)                */ wr8(m, r->a[4] + 0x38u, r->d[0]);
    /* 0x066A56 move.b  d1, $9a(a4)                */ wr8(m, r->a[4] + 0x9Au, r->d[1]);
L066A5A:
    /* 0x066A5A movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066A60 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x066A64 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x066A68 bra.w   $66c78                     */ goto L066C78;

    /* DATA 0x066A6C-0x066AFF: signed target indices and X coordinates at 0x0668EA and 0x0668F2. */
L066B00:
    /* 0x066B00 move.l  #$66b2c, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x66B2Cu);
    /* 0x066B08 move.w  -$5cf0(a5), d0             */ r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x5CF0u));
    /* 0x066B0C lsr.w   #$1, d0                    */ r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 1u);
    /* 0x066B0E neg.w   d0                         */ r->d[0] = set_word(r->d[0], 0u - r->d[0]);
    /* 0x066B10 addi.w  #$f, d0                    */ r->d[0] = set_word(r->d[0], r->d[0] + 0xFu);
    /* 0x066B14 move.w  -$7f0a(a5), d1             */ r->d[1] = set_word(r->d[1], rd16(m, r->a[5] - 0x7F0Au));
    /* 0x066B18 andi.w  #$3, d1                    */ r->d[1] = set_word(r->d[1], r->d[1] & 3u);
    /* 0x066B1C add.w   d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[0] + r->d[1]);
    /* 0x066B1E move.w  d0, $60(a4)                */ wr16(m, r->a[4] + 0x60u, r->d[0]);
    /* 0x066B22 lea.l   $c0(a4), a3                */ r->a[3] = r->a[4] + 0xC0u;
    /* 0x066B26 jsr     $49e5c.l                   */ push_long(m, r, 0x066B2Cu);
    sub_049E5C(m, r);
L066B2C:
    /* 0x066B2C move.b  $38(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066B30 moveq   #$20, d1                   */ r->d[1] = 0x20u;
    /* 0x066B32 jsr     $48fa0.l                   */ push_long(m, r, 0x066B38u);
    s048FA0(m, r);
    /* 0x066B38 movem.l d0-d1, $90(a4)             */ wr32(m, r->a[4] + 0x90u, r->d[0]);
    wr32(m, r->a[4] + 0x90u + 4u, r->d[1]);
    /* 0x066B3E move.b  $38(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066B42 moveq   #$4, d1                    */ r->d[1] = 4u;
    /* 0x066B44 jsr     $48fa0.l                   */ push_long(m, r, 0x066B4Au);
    s048FA0(m, r);
    /* 0x066B4A add.l   d0, $90(a4)                */ wr32(m, r->a[4] + 0x90u, rd32(m, r->a[4] + 0x90u) + r->d[0]);
    /* 0x066B4E add.l   d1, $94(a4)                */ wr32(m, r->a[4] + 0x94u, rd32(m, r->a[4] + 0x94u) + r->d[1]);
    /* 0x066B52 move.b  $38(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066B56 subi.b  #$40, d0                   */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] - 0x40u);
    /* 0x066B5A moveq   #$8, d1                    */ r->d[1] = 8u;
    /* 0x066B5C jsr     $48fa0.l                   */ push_long(m, r, 0x066B62u);
    s048FA0(m, r);
    /* 0x066B62 add.l   d0, $90(a4)                */ wr32(m, r->a[4] + 0x90u, rd32(m, r->a[4] + 0x90u) + r->d[0]);
    /* 0x066B66 add.l   d1, $94(a4)                */ wr32(m, r->a[4] + 0x94u, rd32(m, r->a[4] + 0x94u) + r->d[1]);
    /* 0x066B6A subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x066B6E bmi.b   $66b9e                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L066B9E;
    /* 0x066B70 movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x066B76 add.l   $90(a4), d0                */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x90u);
    /* 0x066B7A add.l   $94(a4), d1                */ r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x94u);
    /* 0x066B7E lea.l   $c0(a4), a3                */ r->a[3] = r->a[4] + 0xC0u;
    /* 0x066B82 jsr     $49e7c.l                   */ push_long(m, r, 0x066B88u);
    if (Gl_049E7C(m, r) < 0) return -1;
    /* 0x066B88 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066B8E asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x066B90 asr.l   #$5, d1                    */ r->d[1] = (int32_t)r->d[1] >> 5u;
    /* 0x066B92 sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x066B96 sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x066B9A bra.w   $66a5a                     */ goto L066A5A;
L066B9E:
    /* 0x066B9E movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x066BA4 add.l   $90(a4), d0                */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 0x90u);
    /* 0x066BA8 add.l   $94(a4), d1                */ r->d[1] = r->d[1] + rd32(m, r->a[4] + 0x94u);
    /* 0x066BAC move.b  $38(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066BB0 lea.l   $8(a4), a0                 */ r->a[0] = r->a[4] + 8u;
    /* 0x066BB4 jsr     $49ac0.l                   */ push_long(m, r, 0x066BBAu);
    if (sub_049AC0(m, r) < 0) return -1;
    /* 0x066BBA beq.w   $669d8                     */ if (r->d[0] == 0) goto L0669D8;
    /* 0x066BBE move.l  #$66be6, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x66BE6u);
    /* 0x066BC6 move.b  $38(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066BCA addi.b  #$80, d0                   */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0x80u);
    /* 0x066BCE move.w  #$680, d1                  */ r->d[1] = set_word(r->d[1], 0x680u);
    /* 0x066BD2 jsr     $4b638.l                   */ push_long(m, r, 0x066BD8u);
    sGl_04B638(m, r);
    /* 0x066BD8 movem.l d0-d1, $18(a4)             */ wr32(m, r->a[4] + 0x18u, r->d[0]);
    wr32(m, r->a[4] + 0x18u + 4u, r->d[1]);
    /* 0x066BDE st.b    $64(a4)                    */ wr8(m, r->a[4] + 0x64u, 0xFFu);
    /* 0x066BE2 bra.w   $66c6a                     */ goto L066C6A;
L066BE6:
    /* 0x066BE6 move.l  #$66c0c, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x66C0Cu);
    /* 0x066BEE move.b  $38(a4), d0                */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066BF2 addi.b  #$80, d0                   */ r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 0x80u);
    /* 0x066BF6 move.w  #$1c0, d1                  */ r->d[1] = set_word(r->d[1], 0x1C0u);
    /* 0x066BFA jsr     $4b638.l                   */ push_long(m, r, 0x066C00u);
    sGl_04B638(m, r);
    /* 0x066C00 movem.l d0-d1, $18(a4)             */ wr32(m, r->a[4] + 0x18u, r->d[0]);
    wr32(m, r->a[4] + 0x18u + 4u, r->d[1]);
    /* 0x066C06 move.w  #$6, $60(a4)               */ wr16(m, r->a[4] + 0x60u, 6u);
L066C0C:
    /* 0x066C0C subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x066C10 bmi.b   $66c26                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) < 0) goto L066C26;
    /* 0x066C12 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066C18 asr.l   #$3, d0                    */ r->d[0] = (int32_t)r->d[0] >> 3u;
    /* 0x066C1A asr.l   #$3, d1                    */ r->d[1] = (int32_t)r->d[1] >> 3u;
    /* 0x066C1C sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x066C20 sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x066C24 bra.b   $66c6a                     */ goto L066C6A;
L066C26:
    /* 0x066C26 move.l  #$66c52, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x66C52u);
    /* 0x066C2E move.w  #$17, $60(a4)              */ wr16(m, r->a[4] + 0x60u, 0x17u);
    /* 0x066C34 movem.l $78(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x78u);
    r->d[1] = rd32(m, r->a[4] + 0x78u + 4u);
    /* 0x066C3A sub.l   $8(a4), d0                 */ r->d[0] = r->d[0] - rd32(m, r->a[4] + 8u);
    /* 0x066C3E sub.l   $c(a4), d1                 */ r->d[1] = r->d[1] - rd32(m, r->a[4] + 0xCu);
    /* 0x066C42 asr.l   #$4, d0                    */ r->d[0] = (int32_t)r->d[0] >> 4u;
    /* 0x066C44 asr.l   #$4, d1                    */ r->d[1] = (int32_t)r->d[1] >> 4u;
    /* 0x066C46 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x066C4A add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x066C4E bra.w   $66d04                     */ goto L066D04;
L066C52:
    /* 0x066C52 subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x066C56 bpl.b   $66c60                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L066C60;
    /* 0x066C58 sf.b    $64(a4)                    */ wr8(m, r->a[4] + 0x64u, 0u);
    /* 0x066C5C bra.w   $6689c                     */ goto L06689C;
L066C60:
    /* 0x066C60 move.l  $1c(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x1Cu);
    /* 0x066C64 asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x066C66 sub.l   d0, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[0]);
L066C6A:
    /* 0x066C6A movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066C70 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x066C74 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);

    /* Limit separation between the object and the trailing sprite. */
L066C78:
    /* 0x066C78 moveq   #$0, d0                    */ r->d[0] = 0u;
    /* 0x066C7A moveq   #$0, d1                    */ r->d[1] = 0u;
    /* 0x066C7C move.l  $78(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x78u);
    /* 0x066C80 sub.l   $8(a4), d2                 */ r->d[2] = r->d[2] - rd32(m, r->a[4] + 8u);
    /* 0x066C84 move.l  $7c(a4), d3                */ r->d[3] = rd32(m, r->a[4] + 0x7Cu);
    /* 0x066C88 sub.l   $c(a4), d3                 */ r->d[3] = r->d[3] - rd32(m, r->a[4] + 0xCu);
    /* 0x066C8C jsr     $a6ea.l                    */ push_long(m, r, 0x066C92u);
    if (Gl_00A6EA(m, r) < 0) return -1;
    /* 0x066C92 cmpi.w  #$100, d1                  */
    /* 0x066C96 bls.b   $66ce8                     */ if ((uint16_t)r->d[1] <= 0x100u) goto L066CE8;
    /* 0x066C98 tst.b   $64(a4)                    */
    /* 0x066C9C beq.b   $66ca6                     */ if (rd8(m, r->a[4] + 0x64u) == 0) goto L066CA6;
    /* 0x066C9E cmpi.w  #$700, d1                  */
    /* 0x066CA2 bcc.b   $66cc8                     */ if ((uint16_t)r->d[1] >= 0x700u) goto L066CC8;
    /* 0x066CA4 bra.b   $66cac                     */ goto L066CAC;
L066CA6:
    /* 0x066CA6 cmpi.w  #$500, d1                  */
    /* 0x066CAA bcc.b   $66cce                     */ if ((uint16_t)r->d[1] >= 0x500u) goto L066CCE;
L066CAC:
    /* 0x066CAC lsr.w   #$2, d1                    */ r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] >> 2u);
    /* 0x066CAE cmpi.w  #$80, d1                   */
    /* 0x066CB2 bcc.b   $66cb8                     */ if ((uint16_t)r->d[1] >= 0x80u) goto L066CB8;
    /* 0x066CB4 move.w  #$80, d1                   */ r->d[1] = set_word(r->d[1], 0x80u);
L066CB8:
    /* 0x066CB8 jsr     $4b638.l                   */ push_long(m, r, 0x066CBEu);
    sGl_04B638(m, r);
    /* 0x066CBE sub.l   d0, $78(a4)                */ wr32(m, r->a[4] + 0x78u, rd32(m, r->a[4] + 0x78u) - r->d[0]);
    /* 0x066CC2 sub.l   d1, $7c(a4)                */ wr32(m, r->a[4] + 0x7Cu, rd32(m, r->a[4] + 0x7Cu) - r->d[1]);
    /* 0x066CC6 bra.b   $66cf4                     */ goto L066CF4;
L066CC8:
    /* 0x066CC8 move.w  #$600, d1                  */ r->d[1] = set_word(r->d[1], 0x600u);
    /* 0x066CCC bra.b   $66cd2                     */ goto L066CD2;
L066CCE:
    /* 0x066CCE move.w  #$400, d1                  */ r->d[1] = set_word(r->d[1], 0x400u);
L066CD2:
    /* 0x066CD2 jsr     $4b638.l                   */ push_long(m, r, 0x066CD8u);
    sGl_04B638(m, r);
    /* 0x066CD8 add.l   $8(a4), d0                 */ r->d[0] = r->d[0] + rd32(m, r->a[4] + 8u);
    /* 0x066CDC add.l   $c(a4), d1                 */ r->d[1] = r->d[1] + rd32(m, r->a[4] + 0xCu);
    /* 0x066CE0 movem.l d0-d1, $78(a4)             */ wr32(m, r->a[4] + 0x78u, r->d[0]);
    wr32(m, r->a[4] + 0x78u + 4u, r->d[1]);
    /* 0x066CE6 bra.b   $66cf4                     */ goto L066CF4;
L066CE8:
    /* 0x066CE8 move.l  $8(a4), $78(a4)            */ wr32(m, r->a[4] + 0x78u, rd32(m, r->a[4] + 8u));
    /* 0x066CEE move.l  $c(a4), $7c(a4)            */ wr32(m, r->a[4] + 0x7Cu, rd32(m, r->a[4] + 0xCu));
L066CF4:
    /* 0x066CF4 move.l  $10(a4), d0                */ r->d[0] = rd32(m, r->a[4] + 0x10u);
    /* 0x066CF8 beq.b   $66d00                     */ if (r->d[0] == 0) goto L066D00;
    /* 0x066CFA addi.l  #$100, d0                  */ r->d[0] = r->d[0] + 0x100u;
L066D00:
    /* 0x066D00 move.l  d0, $80(a4)                */ wr32(m, r->a[4] + 0x80u, r->d[0]);

    /* Accumulate projectile and lock damage before drawing both sprites. */
L066D04:
    /* 0x066D04 tst.l   $10(a4)                    */
    /* 0x066D08 bne.b   $66d30                     */ if (rd32(m, r->a[4] + 0x10u) != 0) goto L066D30;
    /* 0x066D0A jsr     $25632.l                   */ push_long(m, r, 0x066D10u);
    if (Gl_025632(m, r) < 0) return -1;
    /* 0x066D10 move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x066D12 beq.b   $66d30                     */ if ((uint16_t)r->d[0] == 0) goto L066D30;
    /* 0x066D14 andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x066D18 add.w   d0, d0                     */ r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
    /* 0x066D1A add.w   d0, d0                     */ r->d[0] = set_word(r->d[0], r->d[0] + r->d[0]);
    /* 0x066D1C sub.w   d0, $36(a4)                */ wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x066D20 bmi.w   $66e9c                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L066E9C;
    /* 0x066D24 tst.w   $3a(a4)                    */
    /* 0x066D28 bpl.b   $66d30                     */ if ((int16_t)rd16(m, r->a[4] + 0x3Au) >= 0) goto L066D30;
    /* 0x066D2A move.w  #$1, $3a(a4)               */ wr16(m, r->a[4] + 0x3Au, 1u);
L066D30:
    /* 0x066D30 jsr     $307f4.l                   */ push_long(m, r, 0x066D36u);
    if (sub_0307F4(m, r) < 0) return -1;
    /* 0x066D36 beq.w   $66d54                     */ if ((uint16_t)r->d[1] == 0) goto L066D54;
    /* 0x066D3A move.w  d1, d0                     */ r->d[0] = set_word(r->d[0], r->d[1]);
    /* 0x066D3C andi.w  #$3fff, d0                 */ r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu);
    /* 0x066D40 sub.w   d0, $36(a4)                */ wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]);
    /* 0x066D44 bmi.w   $66e9c                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L066E9C;
    /* 0x066D48 tst.w   $3a(a4)                    */
    /* 0x066D4C bpl.b   $66d54                     */ if ((int16_t)rd16(m, r->a[4] + 0x3Au) >= 0) goto L066D54;
    /* 0x066D4E move.w  #$1, $3a(a4)               */ wr16(m, r->a[4] + 0x3Au, 1u);
L066D54:
    /* 0x066D54 cmpi.b  #$2, $42(a4)               */
    /* 0x066D5A beq.b   $66d74                     */ if (rd8(m, r->a[4] + 0x42u) == 2u) goto L066D74;
    /* 0x066D5C move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x066D60 beq.b   $66d6e                     */ if (r->d[2] == 0) goto L066D6E;
    /* 0x066D62 jsr     $28c36.l                   */ push_long(m, r, 0x066D68u);
    if (Gl_028C36(m, r) < 0) return -1;
    /* 0x066D68 addi.w  #$34, d3                   */ r->d[3] = set_word(r->d[3], r->d[3] + 0x34u);
    /* 0x066D6C bra.b   $66dce                     */ goto L066DCE;
L066D6E:
    /* 0x066D6E move.w  #$18, d3                   */ r->d[3] = set_word(r->d[3], 0x18u);
    /* 0x066D72 bra.b   $66dce                     */ goto L066DCE;
L066D74:
    /* 0x066D74 move.l  $10(a4), d3                */ r->d[3] = rd32(m, r->a[4] + 0x10u);
    /* 0x066D78 bne.b   $66d7e                     */ if (r->d[3] != 0) goto L066D7E;
    /* 0x066D7A moveq   #$30, d3                   */ r->d[3] = 0x30u;
    /* 0x066D7C bra.b   $66dce                     */ goto L066DCE;
L066D7E:
    /* 0x066D7E cmpi.l  #$1ffff, d3                */
    /* 0x066D84 bls.b   $66d8c                     */ if (r->d[3] <= 0x1FFFFu) goto L066D8C;
    /* 0x066D86 move.l  #$1ffff, d3                */ r->d[3] = 0x1FFFFu;
L066D8C:
    /* 0x066D8C asl.l   #$2, d3                    */ r->d[3] = r->d[3] << 2u;
    /* 0x066D8E swap    d3                         */ r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    /* 0x066D90 move.l  $66dae(pc, d3.w * 4), d3       */ r->d[3] = rd32(m, 0x66DAEu + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u);
    /* 0x066D94 nop                                */
    /* 0x066D96 move.w  d3, $46(a4)                */ wr16(m, r->a[4] + 0x46u, r->d[3]);
    /* 0x066D9A lea.l   $c1078.l, a0               */ r->a[0] = 0xC1078u;
    /* 0x066DA0 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x066DA2 move.b  $38(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066DA6 addi.b  #$8, d5                    */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 8u);
    /* 0x066DAA lsr.w   #$4, d5                    */ r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 4u);
    /* 0x066DAC bra.b   $66dfc                     */ goto L066DFC;

    /* DATA 0x066DAE-0x066DCD: eight depth attributes read by 0x066D90. */
L066DCE:
    /* 0x066DCE move.w  d3, $46(a4)                */ wr16(m, r->a[4] + 0x46u, r->d[3]);
    /* 0x066DD2 lea.l   $c1078.l, a0               */ r->a[0] = 0xC1078u;
    /* 0x066DD8 moveq   #$0, d5                    */ r->d[5] = 0u;
    /* 0x066DDA move.b  $38(a4), d5                */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x38u));
    /* 0x066DDE addi.b  #$8, d5                    */ r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(r->d[5] + 8u);
    /* 0x066DE2 lsr.w   #$4, d5                    */ r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 4u);
    /* 0x066DE4 cmpi.b  #$1, $42(a4)               */
    /* 0x066DEA bls.b   $66dfc                     */ if (rd8(m, r->a[4] + 0x42u) <= 1u) goto L066DFC;
    /* 0x066DEC movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x066DF2 jsr     $2b310.l                   */ push_long(m, r, 0x066DF8u);
    if (Gl_02B310(m, r) < 0) return -1;
    /* 0x066DF8 move.w  $46(a4), d3                */ r->d[3] = set_word(r->d[3], rd16(m, r->a[4] + 0x46u));
L066DFC:
    /* 0x066DFC tst.w   $3a(a4)                    */
    /* 0x066E00 bmi.b   $66e10                     */ if ((int16_t)rd16(m, r->a[4] + 0x3Au) < 0) goto L066E10;
    /* 0x066E02 subq.w  #$1, $3a(a4)               */ wr16(m, r->a[4] + 0x3Au, rd16(m, r->a[4] + 0x3Au) - 1u);
    /* 0x066E06 bmi.b   $66e10                     */ if ((int16_t)rd16(m, r->a[4] + 0x3Au) < 0) goto L066E10;
    /* 0x066E08 andi.w  #$c0, d3                   */ r->d[3] = set_word(r->d[3], r->d[3] & 0xC0u);
    /* 0x066E0C addi.w  #$2, d3                    */ r->d[3] = set_word(r->d[3], r->d[3] + 2u);
L066E10:
    /* 0x066E10 movem.l $8(a4), d0-d1              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    /* 0x066E16 move.l  $10(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x10u);
    /* 0x066E1A bne.b   $66e24                     */ if (r->d[2] != 0) goto L066E24;
    /* 0x066E1C jsr     $2db44.l                   */ push_long(m, r, 0x066E22u);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x066E22 bra.b   $66e2a                     */ goto L066E2A;
L066E24:
    /* 0x066E24 jsr     $29bd8.l                   */ push_long(m, r, 0x066E2Au);
    if (Gl_029BD8(m, r) < 0) return -1;
L066E2A:
    /* 0x066E2A movem.w d0-d1, $24(a4)             */ wr16(m, r->a[4] + 0x24u, r->d[0]);
    wr16(m, r->a[4] + 0x24u + 2u, r->d[1]);
    /* 0x066E30 move.b  d4, $44(a4)                */ wr8(m, r->a[4] + 0x44u, r->d[4]);
    /* 0x066E34 lea.l   $c10d8.l, a0               */ r->a[0] = 0xC10D8u;
    /* 0x066E3A movem.l $78(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x78u);
    r->d[1] = rd32(m, r->a[4] + 0x78u + 4u);
    /* 0x066E40 move.l  $80(a4), d2                */ r->d[2] = rd32(m, r->a[4] + 0x80u);
    /* 0x066E44 bne.b   $66e4e                     */ if (r->d[2] != 0) goto L066E4E;
    /* 0x066E46 jsr     $2db44.l                   */ push_long(m, r, 0x066E4Cu);
    if (Gl_02DB44(m, r) < 0) return -1;
    /* 0x066E4C bra.b   $66e54                     */ goto L066E54;
L066E4E:
    /* 0x066E4E jsr     $29bd8.l                   */ push_long(m, r, 0x066E54u);
    if (Gl_029BD8(m, r) < 0) return -1;
L066E54:
    /* 0x066E54 movem.w $24(a4), d0-d1             */ r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x24u + 2u);
    /* 0x066E5A addi.w  #$120, d0                  */ r->d[0] = set_word(r->d[0], r->d[0] + 0x120u);
    /* 0x066E5E cmpi.w  #$240, d0                  */
    /* 0x066E62 bhi.b   $66e6e                     */ if ((uint16_t)r->d[0] > 0x240u) goto L066E6E;
    /* 0x066E64 addi.w  #$110, d1                  */ r->d[1] = set_word(r->d[1], r->d[1] + 0x110u);
    /* 0x066E68 cmpi.w  #$220, d1                  */
    /* 0x066E6C bls.b   $66e7c                     */ if ((uint16_t)r->d[1] <= 0x220u) goto L066E7C;
L066E6E:
    /* 0x066E6E jsr     $30880.l                   */ push_long(m, r, 0x066E74u);
    if (sub_030880(m, r) < 0) return -1;
    /* 0x066E74 jsr     $67100(pc)                 */ push_long(m, r, 0x066E78u);
    if (Gl_067100(m, r) < 0) return -1;
    /* 0x066E78 clr.w   (a4)                       */ wr16(m, r->a[4], 0u);
    /* 0x066E7A rts                                */ r->a[7] += 4u;
    return 0;
L066E7C:
    /* 0x066E7C tst.w   $36(a4)                    */
    /* 0x066E80 bmi.b   $66e9a                     */ if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) goto L066E9A;
    /* 0x066E82 tst.l   $10(a4)                    */
    /* 0x066E86 beq.l   $30738                     */ if (rd32(m, r->a[4] + 0x10u) == 0) return Gl_030738(m, r);
    /* 0x066E8C move.w  #$5, d2                    */ r->d[2] = set_word(r->d[2], 5u);
    /* 0x066E90 move.b  $44(a4), d4                */ r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x44u));
    /* 0x066E94 jmp     $3058a.l                   */ return Gl_03058A(m, r);
L066E9A:
    /* 0x066E9A rts                                */ r->a[7] += 4u;
    return 0;

    /* Begin destruction and spawn debris. */
L066E9C:
    /* 0x066E9C move.l  #$1000, d0                 */ r->d[0] = 0x1000u;
    /* 0x066EA2 jsr     $1f24.l                    */ push_long(m, r, 0x066EA8u);
    if (Gl_001F24(m, r) < 0) return -1;
    /* 0x066EA8 jsr     $30880.l                   */ push_long(m, r, 0x066EAEu);
    if (sub_030880(m, r) < 0) return -1;
    /* 0x066EAE addq.w  #$3, -$4732(a5)            */ wr16(m, r->a[5] - 0x4732u, rd16(m, r->a[5] - 0x4732u) + 3u);
    /* 0x066EB2 jsr     $670dc(pc)                 */ push_long(m, r, 0x066EB6u);
    if (Gl_0670DC(m, r) < 0) return -1;
    /* 0x066EB6 cmpi.l  #$380, $1c(a4)             */
    /* 0x066EBE blt.b   $66ec8                     */ if ((int32_t)rd32(m, r->a[4] + 0x1Cu) < (int32_t)0x380u) goto L066EC8;
    /* 0x066EC0 move.l  #$380, $1c(a4)             */ wr32(m, r->a[4] + 0x1Cu, 0x380u);
L066EC8:
    /* 0x066EC8 addi.l  #$100, $80(a4)             */ wr32(m, r->a[4] + 0x80u, rd32(m, r->a[4] + 0x80u) + 0x100u);
    /* 0x066ED0 move.l  #$60, $8c(a4)              */ wr32(m, r->a[4] + 0x8Cu, 0x60u);
    /* 0x066ED8 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066EDE asr.l   #$2, d0                    */ r->d[0] = (int32_t)r->d[0] >> 2u;
    /* 0x066EE0 asr.l   #$2, d1                    */ r->d[1] = (int32_t)r->d[1] >> 2u;
    /* 0x066EE2 move.b  -$7f0a(a5), d2             */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x7F0Au));
    /* 0x066EE6 ext.w   d2                         */ r->d[2] = set_word(r->d[2], (int16_t)(int8_t)r->d[2]);
    /* 0x066EE8 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x066EEA add.l   d2, d0                     */ r->d[0] = r->d[0] + r->d[2];
    /* 0x066EEC move.l  d0, $84(a4)                */ wr32(m, r->a[4] + 0x84u, r->d[0]);
    /* 0x066EF0 move.b  -$7f09(a5), d2             */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x7F09u));
    /* 0x066EF4 ext.w   d2                         */ r->d[2] = set_word(r->d[2], (int16_t)(int8_t)r->d[2]);
    /* 0x066EF6 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x066EF8 add.l   d2, d1                     */ r->d[1] = r->d[1] + r->d[2];
    /* 0x066EFA move.l  d1, $88(a4)                */ wr32(m, r->a[4] + 0x88u, r->d[1]);
    /* 0x066EFE move.b  -$7f08(a5), d2             */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x7F08u));
    /* 0x066F02 ext.w   d2                         */ r->d[2] = set_word(r->d[2], (int16_t)(int8_t)r->d[2]);
    /* 0x066F04 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x066F06 add.l   d2, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) + r->d[2]);
    /* 0x066F0A move.b  -$7f07(a5), d2             */ r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] - 0x7F07u));
    /* 0x066F0E ext.w   d2                         */ r->d[2] = set_word(r->d[2], (int16_t)(int8_t)r->d[2]);
    /* 0x066F10 ext.l   d2                         */ r->d[2] = (int32_t)(int16_t)r->d[2];
    /* 0x066F12 add.l   d2, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + r->d[2]);
    /* 0x066F16 move.l  #$66f5c, $4(a4)            */ wr32(m, r->a[4] + 4u, 0x66F5Cu);
    /* 0x066F1E move.w  #$a, $62(a4)               */ wr16(m, r->a[4] + 0x62u, 0xAu);
    /* 0x066F24 move.w  #$5, $60(a4)               */ wr16(m, r->a[4] + 0x60u, 5u);
    /* 0x066F2A move.w  #$31, -(a7)                */ push_word(m, r, 0x31u);
    /* 0x066F2E jsr     $b562a.l                   */ push_long(m, r, 0x066F34u);
    if (request_sound(m, r) < 0) return -1;
    /* 0x066F34 addq.l  #$2, a7                    */ r->a[7] = r->a[7] + 2u;
    /* 0x066F36 movem.l $8(a4), d0-d2              */ r->d[0] = rd32(m, r->a[4] + 8u);
    r->d[1] = rd32(m, r->a[4] + 8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 8u + 8u);
    /* 0x066F3C addi.l  #$100, d2                  */ r->d[2] = r->d[2] + 0x100u;
    /* 0x066F42 moveq   #$17, d3                   */ r->d[3] = 0x17u;
    /* 0x066F44 moveq   #$0, d4                    */ r->d[4] = 0u;
    /* 0x066F46 jsr     $3a606.l                   */ push_long(m, r, 0x066F4Cu);
    if (sub_03A606(m, r) < 0) return -1;
    /* 0x066F4C beq.b   $66f5c                     */ if (r->a[1] == 0) goto L066F5C;
    /* 0x066F4E movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x066F54 clr.l   d2                         */ r->d[2] = 0u;
    /* 0x066F56 movem.l d0-d2, $18(a1)             */ wr32(m, r->a[1] + 0x18u, r->d[0]);
    wr32(m, r->a[1] + 0x18u + 4u, r->d[1]);
    wr32(m, r->a[1] + 0x18u + 8u, r->d[2]);

    /* The initializer just loaded 5 into the new callback timer. Only its first tick runs here. */
L066F5C:
    /* 0x066F5C subq.w  #$1, $60(a4)               */ wr16(m, r->a[4] + 0x60u, rd16(m, r->a[4] + 0x60u) - 1u);
    /* 0x066F60 bpl.w   $67036                     */ if ((int16_t)rd16(m, r->a[4] + 0x60u) >= 0) goto L067036;
L067036:
    /* 0x067036 movem.l $18(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    /* 0x06703C asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x06703E asr.l   #$5, d1                    */ r->d[1] = (int32_t)r->d[1] >> 5u;
    /* 0x067040 sub.l   d0, $18(a4)                */ wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - r->d[0]);
    /* 0x067044 sub.l   d1, $1c(a4)                */ wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - r->d[1]);
    /* 0x067048 movem.l $84(a4), d0-d1             */ r->d[0] = rd32(m, r->a[4] + 0x84u);
    r->d[1] = rd32(m, r->a[4] + 0x84u + 4u);
    /* 0x06704E asr.l   #$5, d0                    */ r->d[0] = (int32_t)r->d[0] >> 5u;
    /* 0x067050 asr.l   #$5, d1                    */ r->d[1] = (int32_t)r->d[1] >> 5u;
    /* 0x067052 sub.l   d0, $84(a4)                */ wr32(m, r->a[4] + 0x84u, rd32(m, r->a[4] + 0x84u) - r->d[0]);
    /* 0x067056 sub.l   d1, $88(a4)                */ wr32(m, r->a[4] + 0x88u, rd32(m, r->a[4] + 0x88u) - r->d[1]);
    /* 0x06705A movem.l $18(a4), d0-d2             */ r->d[0] = rd32(m, r->a[4] + 0x18u);
    r->d[1] = rd32(m, r->a[4] + 0x18u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x18u + 8u);
    /* 0x067060 add.l   d0, $8(a4)                 */ wr32(m, r->a[4] + 8u, rd32(m, r->a[4] + 8u) + r->d[0]);
    /* 0x067064 add.l   d1, $c(a4)                 */ wr32(m, r->a[4] + 0xCu, rd32(m, r->a[4] + 0xCu) + r->d[1]);
    /* 0x067068 add.l   d2, $10(a4)                */ wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + r->d[2]);
    /* 0x06706C bpl.b   $67076                     */ if ((int32_t)rd32(m, r->a[4] + 0x10u) >= 0) goto L067076;
    /* 0x06706E clr.l   $20(a4)                    */ wr32(m, r->a[4] + 0x20u, 0u);
    /* 0x067072 clr.l   $10(a4)                    */ wr32(m, r->a[4] + 0x10u, 0u);
L067076:
    /* 0x067076 movem.l $84(a4), d0-d2             */ r->d[0] = rd32(m, r->a[4] + 0x84u);
    r->d[1] = rd32(m, r->a[4] + 0x84u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x84u + 8u);
    /* 0x06707C add.l   d0, $78(a4)                */ wr32(m, r->a[4] + 0x78u, rd32(m, r->a[4] + 0x78u) + r->d[0]);
    /* 0x067080 add.l   d1, $7c(a4)                */ wr32(m, r->a[4] + 0x7Cu, rd32(m, r->a[4] + 0x7Cu) + r->d[1]);
    /* 0x067084 add.l   d2, $80(a4)                */ wr32(m, r->a[4] + 0x80u, rd32(m, r->a[4] + 0x80u) + r->d[2]);
    /* 0x067088 bra.w   $66d54                     */ goto L066D54;
}

