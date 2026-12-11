/* ROM 0x046920: initialize the +0x1AC/+0x1AE shadow-emitter counters when bit 0 of A4+0x6C is set and fall through to 0x046944, else run 0x046B56. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

/* ROM 0x025676: push continuation and tail-call Gl_025930 after Gl_0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                           /* 0x02567A bra.w $25930 */
}

/* ROM 0x046B56: shared frame body for the 0x046920/0x046944 states. */
static int sub_46B56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    if (rd8(m, a4 + 0x20Fu) == 0u) {                                   /* 0x046B56..0x046B5A */
        r->d[0] = rd32(m, a4 + 0x08u) + 0xFFFFBC00u;                  /* 0x046B5C..0x046B62 */
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x2D0u);         /* 0x046B68 */
        r->d[2] = rd32(m, a4 + 0x10u) + 0xFFFFE000u;                  /* 0x046B6C */
        wr32(m, a4 + 0x190u, r->d[0]);                                /* 0x046B72 */
        wr32(m, a4 + 0x194u, r->d[1]);
        wr32(m, a4 + 0x198u, r->d[2]);
    } else {
        r->d[0] = rd32(m, a4 + 0x19Cu);                               /* 0x046B92 */
        r->d[1] = rd32(m, a4 + 0x1A0u);
        r->d[2] = rd32(m, a4 + 0x1A4u);
        wr32(m, a4 + 0x190u, rd32(m, a4 + 0x190u) + r->d[0]);         /* 0x046B98 */
        wr32(m, a4 + 0x194u, rd32(m, a4 + 0x194u) + r->d[1]);         /* 0x046B9C */
        wr32(m, a4 + 0x198u, rd32(m, a4 + 0x198u) + r->d[2]);         /* 0x046BA0 */
    }

    if ((int16_t)rd16(m, a4 + 0x182u) < 0)                            /* 0x046BA4..0x046BA8 */
        goto draw;
    if (rd32(m, a4 + 0x198u) != 0u)                                   /* 0x046BAC..0x046BB0 */
        goto scan;
    if (rd8(m, a4 + 0x18Au) == 0u) {                                  /* 0x046BB4..0x046BB8 */
        r->d[2] = rd32(m, a4 + 0x190u);
        r->d[4] = rd32(m, a4 + 0x194u);
        r->d[3] = r->d[2];
        r->d[5] = r->d[4];
        r->d[2] -= 0x00000800u;
        r->d[3] += 0x00000800u;
        r->d[4] -= 0x00004800u;
        r->d[5] -= 0x00002000u;
        push_long(m, r, 0x046BE4u);                                   /* 0x046BDE jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        W16(r->d[0], (uint16_t)r->d[1]);                              /* 0x046BE4 move.w d1, d0 */
        if ((r->d[1] & 0xFFFFu) != 0u) {                              /* 0x046BE6 beq.b $46c12 */
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x182u, w);
                if ((int16_t)w < 0)
                    return -1;
                if ((int16_t)rd16(m, a4 + 0x182u) <= 0x23) {
                    r->d[0] = 0x00002000u;
                    push_long(m, r, 0x046D50u);
                    if (Gl_001F24(m, r) < 0)
                        return -1;
                    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u));
                    wr8(m, a4 + 0x18Au, 0xFFu);
                    W16(r->d[3], rd16(m, a5 - 0x7F0Au) & 1u);
                    r->a[0] = 0x00044C0Au;
                    r->a[2] = a4 + 0x190u;
                    push_long(m, r, 0x046C06u);
                    if (Gl_044BAA(m, r) < 0)
                        return -1;
                }
            }
            if ((int16_t)rd16(m, a4 + 0x188u) < 0)
                wr16(m, a4 + 0x188u, 1u);
        }
    }

    r->d[2] = rd32(m, a4 + 0x190u);
    r->d[4] = rd32(m, a4 + 0x194u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00002000u;
    r->d[5] += 0x00003800u;
    push_long(m, r, 0x046C3Cu);                                       /* 0x046C36 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    W16(r->d[0], (uint16_t)r->d[1]);                                  /* 0x046C3C move.w d1, d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {                                  /* 0x046C3E beq.b $46c70 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x182u, w);
            if ((int16_t)w < 0)
                return -1;
            if (rd8(m, a4 + 0x18Au) == 0u && (int16_t)rd16(m, a4 + 0x182u) <= 0x23) {
                r->d[0] = 0x00002000u;
                push_long(m, r, 0x046D50u);
                if (Gl_001F24(m, r) < 0)
                    return -1;
                wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u));
                wr8(m, a4 + 0x18Au, 0xFFu);
                W16(r->d[3], rd16(m, a5 - 0x7F0Au) & 1u);
                r->a[0] = 0x00044C0Au;
                r->a[2] = a4 + 0x190u;
                push_long(m, r, 0x046C64u);
                if (Gl_044BAA(m, r) < 0)
                    return -1;
            }
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0)
            wr16(m, a4 + 0x188u, 1u);
    }

scan:
    r->a[0] = a4 + 0x01A8u;                                           /* 0x046C70 */
    push_long(m, r, 0x046C7Au);                                       /* 0x046C74 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x182u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x182u, w);
            if ((int16_t)w < 0)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x188u) < 0)
            wr16(m, a4 + 0x188u, 1u);
    }

draw:
    r->d[3] = (rd32(m, a4 + 0x198u) != 0u) ? 0x00000030u : 0x0000002Au; /* 0x046C9C..0x046CA4 */
    w = rd16(m, a4 + 0x188u);                                         /* 0x046CA6 */
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);                                       /* 0x046CAC */
        wr16(m, a4 + 0x188u, w);
        if ((int16_t)w >= 0)
            r->d[3] = 0x00000002u;                                    /* 0x046CB2 */
    }

    r->a[0] = 0x000C1432u;                                            /* 0x046CB4 */
    r->d[0] = rd32(m, a4 + 0x190u);                                   /* 0x046CBA */
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);                                   /* 0x046CC0 */
    if (r->d[2] == 0u) {
        push_long(m, r, 0x046CCCu);                                   /* 0x046CC6 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x046CD4u);                                   /* 0x046CCE jsr $29ab2.l */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C141Au;                                            /* 0x046CD4 */
    r->d[5] = (rd8(m, a4 + 0x18Au) != 0u) ? 1u : 0u;                  /* 0x046CDA..0x046CE2 */
    r->d[0] = rd32(m, a4 + 0x190u);                                   /* 0x046CE4 */
    r->d[1] = rd32(m, a4 + 0x194u);
    r->d[2] = rd32(m, a4 + 0x198u);                                   /* 0x046CEA */
    if (r->d[2] == 0u) {
        push_long(m, r, 0x046CF6u);                                   /* 0x046CF0 jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        r->d[2] += 0x00000100u;                                       /* 0x046CF8 */
        push_long(m, r, 0x046D04u);                                   /* 0x046CFE jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x18Cu, (uint16_t)r->d[0]);                          /* 0x046D04 */
    wr16(m, a4 + 0x18Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x18Bu, (uint8_t)r->d[4]);                            /* 0x046D0A */
    W16(r->d[2], rd16(m, a4 + 0x182u));                               /* 0x046D0E */
    if ((int16_t)(uint16_t)r->d[2] < 0) {                             /* 0x046D12 bmi.b $46d42 */
        r->a[7] += 4u;                                                /* 0x046D42 rts */
        return 0;
    }

    r->a[0] = a4 + 0x01A8u;                                           /* 0x046D14 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Cu);       /* 0x046D18 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x18Eu);
    r->d[5] = rd32(m, a4 + 0x190u);                                   /* 0x046D1E */
    r->d[6] = rd32(m, a4 + 0x194u);
    r->d[7] = rd32(m, a4 + 0x198u);
    if (r->d[7] == 0u)                                                /* 0x046D24..0x046D26 */
        return Gl_0306E6(m, r);                                       /* 0x046D28 jmp $306e6.l */

    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                      /* 0x046D2E swap d2 */
    W16(r->d[2], 2u);                                                 /* 0x046D30 */
    W16(r->d[3], 6u);                                                 /* 0x046D34 */
    B8(r->d[4], rd8(m, a4 + 0x18Bu));                                 /* 0x046D38 */
    return Gl_030446(m, r);                                           /* 0x046D3C jmp $30446.l */
}

int Gl_046920(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if ((rd8(m, a4 + 0x6Cu) & 1u) == 0u)                              /* 0x046920..0x046926 btst.b #$0, $6c(a4) ; beq.w $46b56 */
        return sub_46B56(m, r);

    wr32(m, a4 + 0x184u, 0x00046944u);                                /* 0x04692A move.l #$46944, $184(a4) */
    d0w = (uint16_t)(rd16(m, a5 - 0x5CF0u) + 2u);                     /* 0x046932..0x046936 */
    d0w = (uint16_t)((d0w >> 3) + 3u);                                /* 0x046938..0x04693A */
    W16(r->d[0], d0w);
    wr16(m, a4 + 0x1AEu, d0w);                                        /* 0x04693C move.w d0, $1ae(a4) */
    wr16(m, a4 + 0x1ACu, 0u);                                         /* 0x046940 clr.w $1ac(a4) */
    return Gl_046944(m, r);                                           /* 0x046944 fall through */
}
