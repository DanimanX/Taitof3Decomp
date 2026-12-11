/* ROM 0x06D75C: perspective-divide (D0, D1) by layer-2 camera scale (A5-0x42FC / A5-0x4300) and branch to 0x06D786. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02A118: divide (D0, D1 - A5[-0x4300]) by A5[-0x42FC] and read shade byte from 0x02EE74 into D4. */
static void s02A118(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = rd16(m, a5 - 0x42FCu);              /* 0x02A118 move.w -$42fc(a5), d2 */
    uint8_t b;

    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = divs_w(r->d[0], (int16_t)d2w);            /* 0x02A11C divs.w d2, d0 */
    r->d[1] -= rd32(m, a5 - 0x4300u);                   /* 0x02A11E sub.l -$4300(a5), d1 */
    r->d[1] = divs_w(r->d[1], (int16_t)d2w);            /* 0x02A122 divs.w d2, d1 */
    /* 0x02A124 move.b $4d4e(pc, d2.w), d4 (base 0x02A126 + 0x4D4E = 0x02EE74) */
    b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d2w);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    r->a[7] += 4u;                                      /* 0x02A12A rts */
}

static int s_queue74(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t target = rd32(m, r->a[4] + 0x0074u);

    push_long(m, r, ret);
    if (target == 0x0002A914u)
        return Gl_02A914(m, r);
    return -1;                                         /* 0x06D93A (no capture reaches it yet, not counted) */
}

/* 0x06D786: per-frame body of the mid-boss parts (supports Gl_02A914 at A4+0x74). */
static int s06D786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2;
    uint16_t w;
    int32_t d4;

    wr16(m, a4 + 0x0048u, (uint16_t)r->d[0]);          /* 0x06D786 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x004Au, (uint16_t)r->d[1]);

    d4 = (int16_t)(uint16_t)((r->d[4] & 0x00FFu) - 0x0040u); /* 0x06D78C..0x06D794 */
    r->d[4] = set_word(r->d[4], (uint16_t)d4);
    if (d4 < 0)
        r->d[4] &= 0xFFFF0000u;                        /* 0x06D796 clr.w d4 */
    wr8(m, a4 + 0x0044u, (uint8_t)r->d[4]);            /* 0x06D798 move.b d4, $44(a4) */

    push_long(m, r, 0x06D7A2u);                        /* 0x06D79C jsr 0x30798 */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u)                     /* 0x06D7A2 beq.w $6d8de */
        return -1;                                     /* 0x06D7A6 (no capture reaches it yet, not counted) */

    r->d[0] = rd32(m, a4 + 0x0014u) - rd32(m, 0x40569Cu); /* 0x06D8DE..0x06D8E6 */
    wr32(m, a4 + 0x000Cu, r->d[0]);                    /* 0x06D8E6 move.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x0008u);                   /* 0x06D8EA movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0010u) - rd32(m, 0x4056A0u); /* 0x06D8F0 sub.l */
    wr32(m, a4 + 0x0094u, r->d[0]);                    /* 0x06D8F4 movem.l d0-d2, $94(a4) */
    wr32(m, a4 + 0x0098u, r->d[1]);
    wr32(m, a4 + 0x009Cu, r->d[2]);

    if ((int16_t)rd16(m, a4 + 0x0082u) >= 0) {         /* 0x06D8FA tst.w $82(a4) ; bmi.b */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u)); /* 0x06D900 */
        if ((int16_t)rd16(m, a4 + 0x008Eu) >= 0) {     /* 0x06D904 tst.w $8e(a4) ; bmi.b */
            wr16(m, a4 + 0x008Eu, (uint16_t)(rd16(m, a4 + 0x008Eu) - 1u)); /* 0x06D90A */
            if ((int16_t)rd16(m, a4 + 0x008Eu) >= 0) { /* 0x06D90E bmi.b $6d916 */
                r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x0046u) & 0x00C0u));
                r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] & 0xFFFFu) + 2u));
            }
        }
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x06D916 */
        r->d[5] = 0u;                                  /* 0x06D91A moveq #0, d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0088u); /* 0x06D91C */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 8u); /* 0x06D920 */
        r->d[5] = set_word(r->d[5], (uint16_t)((r->d[5] & 0xFFFFu) >> 4)); /* 0x06D924 */
        r->a[0] = 0x000C3B22u;                         /* 0x06D926 */
        if (rd16(m, a4 + 0x0068u) >= 0x0004u)          /* 0x06D92C cmpi.w #4 ; bcc */
            return -1;                                 /* 0x06D942 (no capture reaches it yet, not counted) */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x06D934 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
        if (s_queue74(m, r, 0x06D940u) < 0)            /* 0x06D93A jsr ([$74,a4]) */
            return -1;
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u)); /* 0x06D954 */
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) {         /* 0x06D958 tst.w $3a(a4) ; bmi.b */
        wr16(m, a4 + 0x003Au, (uint16_t)(rd16(m, a4 + 0x003Au) - 1u)); /* 0x06D95E */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) {     /* 0x06D962 bmi.b $6d96a */
            r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x0046u) & 0x00C0u));
            r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] & 0xFFFFu) + 2u));
        }
    }
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x06D96A */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x006Au)); /* 0x06D96E */
    if ((r->d[5] & 0xFFFFu) != 0u) {
        r->a[0] = 0x000C3B82u;                         /* 0x06D974 lea.l $c3b82, a0 */
    } else {
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u); /* 0x06D97C */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 8u); /* 0x06D980 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) >> 4); /* 0x06D984 */
        r->a[0] = 0x000C3AC2u;                         /* 0x06D986 */
    }
    if (rd16(m, a4 + 0x0068u) >= 0x0004u)              /* 0x06D98C cmpi.w #4 ; bcc */
        return -1;                                     /* 0x06D9A8 (no capture reaches it yet, not counted) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x06D994 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
    if (s_queue74(m, r, 0x06D9A0u) < 0)                /* 0x06D99A jsr ([$74,a4]) */
        return -1;
    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);          /* 0x06D9A0 */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);

    if (rd8(m, a4 + 0x0078u) == 0u)                    /* 0x06D9BA tst.b $78(a4) ; beq.w */
        goto L06DC7E;

    r->d[7] = 0x00000003u;                             /* 0x06D9C2 moveq #$3, d7 */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x0046u) & 0x00C0u)); /* 0x06D9C4 */
    r->d[3] = set_word(r->d[3], (uint16_t)((r->d[3] & 0xFFFFu) + 0x0012u)); /* 0x06D9CC */
    r->d[4] = 0u;                                      /* 0x06D9D0 moveq #0, d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x06D9D2 */
    r->d[4] = set_word(r->d[4], (uint16_t)((r->d[4] & 0xFFFFu) + 0x0070u)); /* 0x06D9D6 */
    if ((r->d[4] & 0xFFFFu) > 0x00C0u)                 /* 0x06D9DA cmpi.w #$c0 ; bls */
        r->d[4] = set_word(r->d[4], 0x00C0u);          /* 0x06D9E0 move.w #$c0, d4 */
    wr8(m, a4 + 0x0079u, (uint8_t)(rd8(m, a4 + 0x0079u) + 1u)); /* 0x06D9E4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0079u); /* 0x06D9E8 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] & 1u)); /* 0x06D9EC */
    if ((r->d[5] & 0xFFFFu) == 0u)                     /* 0x06D9F0 beq.w */
        goto L06DC7E;
    r->d[5] = 0x0000000Au;                             /* 0x06D9F4 moveq #$a, d5 */
    r->a[0] = 0x000C5D8Eu;                             /* 0x06D9F6 lea.l $c5d8e, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x006Au)); /* 0x06D9FC */
    if ((r->d[0] & 0xFFFFu) != 0u)                     /* 0x06DA00 */
        return -1;                                     /* 0x06DA16 (no capture reaches it yet, not counted) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u); /* 0x06DA02 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] & 0xFFu) + 8u); /* 0x06DA06 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x00F0u)); /* 0x06DA0A */
    a2 = 0x06DA3Eu + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 2); /* 0x06DA0E */

    do {                                               /* 0x06DA20..0x06DA36 */
        r->d[0] = rd32(m, a4 + 0x0094u);
        r->d[1] = rd32(m, a4 + 0x0098u);
        r->d[2] = rd32(m, a4 + 0x009Cu);
        r->d[0] += rd32(m, a2);
        a2 += 4u;
        r->d[1] += rd32(m, a2);
        a2 += 4u;
        r->d[2] += 0x00000100u;
        push_long(m, r, 0x06DA36u);                    /* 0x06DA30 jsr 0x2A04E */
        if (Gl_02A04E(m, r) < 0)
            return -1;
        r->d[7] = set_word(r->d[7], (uint16_t)((r->d[7] & 0xFFFFu) - 1u));
    } while ((r->d[7] & 0xFFFFu) != 0xFFFFu);
    r->a[2] = a2;

L06DC7E:
    w = (uint16_t)(rd16(m, a4 + 0x0026u) + 0x00D0u);
    if (w > 0x01A0u)                                   /* 0x06DC8A bhi.b $6dc92 */
        return -1;                                     /* 0x06DC92 (no capture reaches it yet, not counted) */
    wr8(m, a4 + 0x007Au, 0xFFu);                       /* 0x06DC8C st.b $7a(a4) */

    push_long(m, r, rd32(m, a4 + 0x0010u));            /* 0x06DCA2 move.l $10(a4), -(a7) */
    r->d[0] = rd32(m, 0x4056A0u);                      /* 0x06DCA6 move.l -$2960(a5), d0 */
    wr32(m, a4 + 0x0010u, rd32(m, a4 + 0x0010u) - r->d[0]); /* 0x06DCAA sub.l d0, $10(a4) */
    r->d[2] = set_word(r->d[2], 0x0004u);              /* 0x06DCAE move.w #$4, d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x06DCB2 */
    push_long(m, r, 0x06DCBCu);                        /* 0x06DCB6 jsr 0x3058A */
    if (Gl_03058A(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x0010u, rd32(m, r->a[7]));           /* 0x06DCBC move.l (a7)+, $10(a4) */
    r->a[7] += 4u;
    r->a[7] += 4u;                                     /* 0x06DCC0 rts */
    return 0;
}

int Gl_06D75C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x06D762u);                        /* 0x06D75C jsr $2a118.l */
    s02A118(m, r);
    return s06D786(m, r);                              /* 0x06D762 bra.b $6d786 */
}
