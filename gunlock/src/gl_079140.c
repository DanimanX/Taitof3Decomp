/* ROM 0x079140: Enemy dive/sweep attack state machine, hit detection, and sprite draw. */
#include "gl_auto.h"

/* 0x03A3B8 (no capture reaches it yet, not counted) */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);
    wr8(m, a5 + 0x6209u, nb);

    if ((nb & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        d7 = 0x002Fu;
        do {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
        } while (--d7 != 0xFFFFu);
    } else {
        a1 = 0x00414208u;
        d7 = 0x002Fu;
        do {
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x180u;
        } while (--d7 != 0xFFFFu);
    }

    if (found) {
        wr16(m, a1, d3);
        wr32(m, a1 + 0x04u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    } else {
        a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    r->a[1] = a1;
}

/* 0x0794BA (no capture reaches it yet, not counted) */
static int sub_0794BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t count = rd8(m, a4 + 0x76u);

    if (count < 3u) {
        uint16_t w74 = rd16(m, a4 + 0x74u);
        uint8_t b;

        r->d[0] = rd32(m, a4 + 8u) + 0xFFFFF400u;
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[3] = set_word(r->d[3], 0x2Au);
        b = (uint8_t)(((uint8_t)w74 << 1) + 0x20u);
        r->d[4] = ((((w74 & 0xFF00u) | b) << 16) & 0xFFFF0000u) | 2u;
        push_long(m, r, 0x000794ECu);
        sub_03A3B8(m, r);

        r->d[0] = rd32(m, a4 + 8u) + 0xC00u;
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[3] = set_word(r->d[3], 0x2Au);
        b = (uint8_t)((uint8_t)(-(int8_t)((uint8_t)w74 << 1)) + 0x60u);
        r->d[4] = ((((w74 & 0xFF00u) | b) << 16) & 0xFFFF0000u) | 2u;
        push_long(m, r, 0x00079516u);
        sub_03A3B8(m, r);

        wr8(m, a4 + 0x76u, (uint8_t)(count + 1u));
    }

    wr8(m, a4 + 0x77u, 8u);
    r->a[7] += 4u;
    return 0;
}

int Gl_079140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;
    uint32_t d0;

    w = (uint16_t)(rd16(m, a4 + 0x74u) - 1u);       /* 0x079140 subq.w #$1, $74(a4) */
    wr16(m, a4 + 0x74u, w);
    if ((int16_t)w >= 0) {                         /* 0x079144 bmi.w $7916e */
        /* 0x079148 (no capture reaches it yet, not counted) */
        d0 = rd32(m, a4 + 0x80u);
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0);
        d0 = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);
        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 5);
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0);
        d0 = rd32(m, a4 + 0x18u);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);
        r->d[0] = d0;
        goto label_0793C6;
    }

    wr32(m, a4 + 0x04u, 0x00079190u);              /* 0x07916E move.l #$79190, $4(a4) */
    w = (uint16_t)(0x10u - rd16(m, a5 - 0x5CF0u) + 0x20u); /* 0x079176..07917C */
    wr16(m, a4 + 0x74u, w);                        /* 0x079180 */
    r->d[1] = 0xEu;                                /* 0x079188 moveq #$e, d1 */
    w = (uint16_t)((int16_t)rd16(m, a5 - 0x7F0Au) >> 14); /* 0x079184..07918A */
    r->d[0] = set_word(0u, w);
    wr16(m, a4 + 0x74u, (uint16_t)(rd16(m, a4 + 0x74u) + w)); /* 0x07918C */

    w = (uint16_t)(rd16(m, a4 + 0x74u) - 1u);      /* 0x079190 subq.w #$1, $74(a4) */
    wr16(m, a4 + 0x74u, w);
    if (w != 0u) {                                 /* 0x079194 beq.w $791b4 */
        d0 = rd32(m, a4 + 0x1Cu);                  /* 0x079198 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x07919C */
        d0 = rd32(m, a4 + 0x68u);                  /* 0x0791A0 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0); /* 0x0791A4 */
        d0 = rd32(m, a4 + 0x18u);                  /* 0x0791A8 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x0791AC */
        r->d[0] = d0;
        goto label_0793C6;                         /* 0x0791B0 */
    }

    /* 0x0791B4 (no capture reaches it yet, not counted) */
    wr32(m, a4 + 0x04u, 0x000791D2u);
    w = (uint16_t)(0x20u + rd16(m, a5 - 0x5CF0u));
    wr16(m, a4 + 0x74u, w);
    r->d[1] = 0xEu;
    w = (uint16_t)((int16_t)rd16(m, a5 - 0x7F0Au) >> 14);
    r->d[0] = set_word(0u, w);
    wr16(m, a4 + 0x74u, (uint16_t)(rd16(m, a4 + 0x74u) + w));

    w = (uint16_t)(rd16(m, a4 + 0x74u) - 1u);
    wr16(m, a4 + 0x74u, w);
    if ((int16_t)w >= 0) {
        d0 = rd32(m, a4 + 0x60u);
        if (d0 < 0x0004E000u) {
            wr32(m, a4 + 0x60u, d0 + 0x2000u);
        }
        if (rd16(m, a4 + 0x74u) == 0x000Au) {
            uint8_t d0b = 0x40u;
            if ((int32_t)rd32(m, a4 + 0x18u) >= 0) {
                d0b += 8u;
            } else {
                d0b -= 8u;
            }
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
            r->a[0] = 0x00079618u;
            push_long(m, r, 0x00079220u);
            if (Gl_03D308(m, r) < 0) return -1;
        }
        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 6);
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d0);
        d0 = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);
        d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 5);
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0);
        d0 = rd32(m, a4 + 0x18u);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);
        r->d[0] = d0;
        goto label_0793C6;
    }

    wr32(m, a4 + 0x04u, 0x00079266u);
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 1);
    wr32(m, a4 + 0x1Cu, d0);
    wr16(m, a4 + 0x74u, 0x0028u);
    wr16(m, a4 + 0x76u, 0x0010u);

    w = (uint16_t)(rd16(m, a4 + 0x74u) - 1u);
    wr16(m, a4 + 0x74u, w);
    if (w != 0u) {
        d0 = rd32(m, a4 + 0x60u);
        if (d0 < 0x0004E000u) {
            wr32(m, a4 + 0x60u, d0 + 0x2000u);
        }
        {
            uint8_t b = (uint8_t)(rd8(m, a4 + 0x77u) - 1u);
            wr8(m, a4 + 0x77u, b);
            if (b == 0u) {
                push_long(m, r, 0x00079292u);
                if (sub_0794BA(m, r) < 0) return -1;
            }
        }
        d0 = (uint32_t)((int32_t)rd32(m, a5 - 0x294Cu) >> 8);
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d0);
        d0 = rd32(m, a4 + 0x1Cu);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);
        d0 = rd32(m, a4 + 0x18u);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);
        r->d[0] = d0;
        goto label_0793C6;
    }

    wr32(m, a4 + 0x04u, 0x000792CCu);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x40u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);
    r->a[0] = 0x00079618u;
    push_long(m, r, 0x000792CCu);
    if (Gl_03D308(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x60u) != 0u) {
        wr32(m, a4 + 0x60u, rd32(m, a4 + 0x60u) - 0x4000u);
    }
    d0 = rd32(m, a4 + 0x80u);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d0);
    d0 = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x68u) >> 1);
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0);
    d0 = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);
    r->d[0] = d0;

label_0793C6:
    push_long(m, r, 0x000793CCu);                  /* 0x0793C6 jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    w = (uint16_t)r->d[1];                         /* 0x0793CC move.w d1, d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {                                 /* 0x0793CE beq.b $793e0 */
        /* 0x0793D0 (no capture reaches it yet, not counted) */
        w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], w);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {
            push_long(m, r, 0x0007949Cu);
            if (Gl_027CAE(m, r) < 0) return -1;
            r->d[0] = 0x300u;
            r->a[0] = a4 + 0x3Cu;
            push_long(m, r, 0x000794A8u);
            if (Gl_0308BC(m, r) < 0) return -1;
            r->d[4] = 0u;
            return Gl_03AF72(m, r);
        }
        goto label_0793F6;
    }

    push_long(m, r, 0x000793E6u);                  /* 0x0793E0 jsr $25632.l */
    if (Gl_025632(m, r) < 0) return -1;
    w = (uint16_t)r->d[1];                         /* 0x0793E6 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {                                 /* 0x0793E8 beq.b $79402 */
        /* 0x0793EA (no capture reaches it yet, not counted) */
        w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], w);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {
            r->d[0] = 0x300u;
            push_long(m, r, 0x00079482u);
            if (Gl_001F24(m, r) < 0) return -1;
            r->a[0] = a4 + 0x3Cu;
            push_long(m, r, 0x00079488u);
            if (Gl_030884(m, r) < 0) return -1;
            push_long(m, r, 0x0007948Eu);
            if (Gl_027CAE(m, r) < 0) return -1;
            r->d[4] = 0u;
            return Gl_03AEBC(m, r);
        }
    } else {
        goto label_079402;
    }

label_0793F6:
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {        /* 0x0793F6 tst.w $3a(a4); bpl.b $79402 */
        wr16(m, a4 + 0x3Au, 1u);                   /* 0x0793FC move.w #$1, $3a(a4) */
    }

label_079402:
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x079402 move.w $46(a4), d3 */
    w = rd16(m, a4 + 0x3Au);                       /* 0x079406 move.w $3a(a4), d0 */
    r->d[0] = set_word(r->d[0], w);
    if ((int16_t)w >= 0) {                         /* 0x07940A bmi.b $79416 */
        /* 0x07940C (no capture reaches it yet, not counted) */
        w = (uint16_t)(w - 1u);
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0) {
            r->d[3] = 2u;
        }
    }

    r->a[0] = 0x000C370Eu;                         /* 0x079416 lea.l $c370e.l, a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x07941C */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x079420 */
    r->d[2] = rd32(m, a4 + 0x10u);                 /* 0x079424 */
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a4 + 0x60u) + 5u)); /* 0x079428..07942C */
    push_long(m, r, 0x00079434u);                  /* 0x07942E jsr $2db44.l */
    if (Gl_02DB44(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x079434 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);        /* 0x079438 */

    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x07943C */
    r->d[1] = rd32(m, a4 + 0x0Cu);                 /* 0x079440 */
    r->d[2] = rd32(m, a4 + 0x10u);                 /* 0x079444 */
    push_long(m, r, 0x0007944Eu);                  /* 0x079448 jsr $2c0de.l */
    if (Gl_02C0DE(m, r) < 0) return -1;

    {
        uint16_t x = (uint16_t)(rd16(m, a4 + 0x24u) + 0x00D0u); /* 0x07944E..079456 */
        uint16_t y = rd16(m, a4 + 0x26u);          /* 0x079452 */
        r->d[0] = set_word(r->d[0], x);
        r->d[1] = set_word(r->d[1], y);
        if (x > 0x01A0u) {                         /* 0x07945A cmpi.w #$1a0, d0; bhi.w $794b0 */
            /* 0x0794B0 (no capture reaches it yet, not counted) */
            r->a[0] = a4 + 0x3Cu;
            push_long(m, r, 0x000794B6u);
            if (Gl_030884(m, r) < 0) return -1;
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }
        y = (uint16_t)(y + 0x0100u);               /* 0x079462 addi.w #$100, d1 */
        r->d[1] = set_word(r->d[1], y);
        if (y > 0x0200u) {                         /* 0x079466 cmpi.w #$200, d1; bhi.w $794b0 */
            r->a[0] = a4 + 0x3Cu;
            push_long(m, r, 0x000794B6u);
            if (Gl_030884(m, r) < 0) return -1;
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }
    }

    push_long(m, r, 0x00079474u);                  /* 0x07946E jsr $30738.l */
    if (Gl_030738(m, r) < 0) return -1;
    r->a[7] += 4u;                                 /* 0x079474 rts */
    return 0;
}
