/* ROM 0x01B4F0: spawn enemies from descriptor list SP+4 (4 bytes/entry,
 * Fixed (stack pass 2): d2 (descriptor count) / a0 / d1 kept live into the callee frames.
 * terminated by 0xFFFF): pick free enemy slots at A5-0x3EB8 (0x0174B2),
 * initialize position/flags/type (remapping via 0x53078 when A5-0x3272!=0),
 * call the type init routine from table 0x51BD0, and enter mode 0 via 0x01BE54.
 * d6 returns the spawn count; d0-d4/a0-a3/a6 are saved and restored. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);                    /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                                     /* 0x0174C2 */

    wr32(m, sp - 16u, r->d[0]);                           /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                      /* 0x0174C4 */
            wr8(m, a0, 0u);                               /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);                         /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);               /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;             /* 0x0174F0 */
        d2 += 1u;                                         /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);                         /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                        /* 0x0174F8 movem.l ; 0x0174FC rts */
}

static int call_enemy_init(const f3mem_t *m, f3regs_t *r, uint32_t target, uint32_t ret)
{
    push_long(m, r, ret);
    switch (target) {
    case 0x000BD5A8u: return Bb_0BD5A8(m, r);
    case 0x000BEA6Cu: return Bb_0BEA6C(m, r);
    case 0x000BEEE8u: return Bb_0BEEE8(m, r);
    case 0x000BF25Cu: return Bb_0BF25C(m, r);
    case 0x000C2900u: return Bb_0C2900(m, r);
    default: return -1;
    }
}

int Bb_01B4F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv[10] = {
        r->d[0], r->d[1], r->d[2], r->d[3], r->d[4],
        r->a[0], r->a[1], r->a[2], r->a[3], r->a[6]
    };
    uint32_t a0, a1, a2, a3, a6;
    uint32_t d2, d3, d4, d6;
    int i;

    r->a[7] = sp - 40u;                                   /* 0x01B4F0 movem.l d0-d4/a0-a3/a6,-(a7) */
    for (i = 0; i < 10; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

    a0 = rd32(m, r->a[7] + 0x2Cu);                        /* 0x01B4F4 */
    d2 = 0u;                                              /* 0x01B4F8 */
    while (rd16(m, a0) != 0xFFFFu) {                      /* 0x01B4FA */
        d2 += 1u;                                         /* 0x01B500 */
        a0 += 4u;                                         /* 0x01B502 */
    }
    if ((uint16_t)d2 == 0u)                               /* 0x01B508 */
        goto out;

    d3 = 0u;                                              /* 0x01B50E */
    {
        int16_t idx = (rd16(m, a5 - 0x3272u) != 0u) ? -1 : 0; /* 0x01B510-0x01B516 */
        d4 = rd16(m, (uint32_t)(0x0001B648 + idx * 2));   /* 0x01B518 */
    }
    d4 = (d4 % (uint16_t)d2) & 0xFFFFu;                   /* 0x01B51E-0x01B528 divu.w d2,d4 ; swap ; ext.l */
    if (d4 & 0x8000u)
        d4 |= 0xFFFF0000u;
    d6 = 0u;                                              /* 0x01B52A */
    r->d[2] = d2;      /* Whalefix: d2 is the descriptor count (0x01B4F8 loop) */
    a0 = rd32(m, r->a[7] + 0x2Cu);                        /* 0x01B52C */
    r->a[0] = a0;      /* Whalefix: a0=descriptor base stays live */
    a1 = 0x00051BD0u;                                     /* 0x01B530 */

    while (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d3 * 4u) != 0xFFFFu) { /* 0x01B536 */
        uint32_t d1;
        uint8_t flags;

        push_long(m, r, a5 - 0x3EB8u);                    /* 0x01B540 */
        push_word(m, r, 0x0080u);                         /* 0x01B544 */
        push_word(m, r, 0x000Fu);                         /* 0x01B548 */
        push_long(m, r, 0u);                              /* 0x01B54C */
        push_long(m, r, 0x0001B558u);                     /* 0x01B552 */
        h_0174B2(m, r);
        a6 = rd32(m, r->a[7]);                            /* 0x01B558 */
        r->a[7] += 0x0Cu;                                 /* 0x01B55A */
        if (a6 == 0u)                                     /* 0x01B55E */
            break;

        wr32(m, a6, 0u);                                  /* 0x01B568 */
        wr8(m, a6 + 0x0Fu, 0u);                           /* 0x01B56E */
        wr8(m, a6, 0x8Cu);                                /* 0x01B574 */
        wr8(m, a6 + 2u, 0x40u);                           /* 0x01B578 */
        wr16(m, a6 + 4u, 0x0014u);                        /* 0x01B57E */
        wr16(m, a6 + 0x10u, 0u);                          /* 0x01B584 */
        wr16(m, a6 + 0x12u, 0x0100u);                     /* 0x01B58A */

        d1 = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d3 * 4u); /* 0x01B590-0x01B592 */
        d1 = ((uint32_t)(uint16_t)(d1 + d1)) << 16;       /* 0x01B596-0x01B598 */
        wr32(m, a6 + 6u, d1);                             /* 0x01B59A */

        d1 = rd8(m, a0 + 1u + (uint32_t)(int32_t)(int16_t)d3 * 4u); /* 0x01B59E-0x01B5A0 (scale*4) */
        wr16(m, a6 + 0x5Au, (uint16_t)d1);                /* 0x01B5A4 */
        wr32(m, a6 + 0x0Au, 0xFFC00000u);                 /* 0x01B5A8 */

        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~2u));          /* 0x01B5B0 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x01B5B4 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x10u));       /* 0x01B5BA */

        d1 = rd8(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d4 * 4u) & 0x7Fu; /* 0x01B5BE-0x01B5C4 (scale*4) */
        flags = rd8(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d6 * 4u); /* 0x01B5C8 (scale*4) */
        if (flags & 0x80u) {                              /* 0x01B5CC */
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 2u));       /* 0x01B5CE */
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x01B5D2 */
        }
        if (rd16(m, a5 - 0x3272u) != 0u)                  /* 0x01B5D8 */
            d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x00053078u + (uint32_t)(int32_t)(int16_t)d1); /* 0x01B5DE (no capture reaches it yet, not counted) */
        wr16(m, a6 + 0x4Eu, (uint16_t)d1);                /* 0x01B5E6 */

        wr32(m, a6 + 0x22u, rd32(m, a1 + 4u + (uint32_t)(int32_t)(int16_t)d1 * 8u)); /* 0x01B5EA (scale*8) */
        a3 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d1 * 8u); /* 0x01B5F0 */
        a2 = rd32(m, a3);                                 /* 0x01B5F4 */
        a3 += 4u;
        wr32(m, a6 + 0x32u, a3);                          /* 0x01B5F6 */

        r->d[1] = d1;  /* Whalefix: 0x01B5C0-0x01B5C4 leaves the type in d1 */
        {
            uint32_t inner_sp = r->a[7];
            uint32_t isv[14] = {
                r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5], d6, r->d[7],
                a0, a1, a2, a3, r->a[4], a6
            };
            r->a[7] = inner_sp - 56u;                     /* 0x01B5FA movem.l d0-d7/a0-a4/a6,-(a7) */
            for (i = 0; i < 14; i++)
                wr32(m, r->a[7] + 4u * (uint32_t)i, isv[i]);
            r->d[1] = d1; r->d[2] = d2; r->d[3] = d3; r->d[4] = d4; r->d[6] = d6;
            r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3; r->a[6] = a6;
            if (call_enemy_init(m, r, a2, 0x0001B600u) < 0) /* 0x01B5FE */
                return -1;
            r->d[0] = isv[0]; r->d[1] = isv[1]; r->d[2] = isv[2]; r->d[3] = isv[3];
            r->d[4] = isv[4]; r->d[5] = isv[5]; d6 = isv[6]; r->d[7] = isv[7];
            a0 = isv[8]; a1 = isv[9]; a2 = isv[10]; a3 = isv[11]; r->a[4] = isv[12]; a6 = isv[13];
            r->a[7] = inner_sp;                           /* 0x01B600 */
        }

        wr16(m, a6 + 0x54u, rd16(m, a6 + 0x3Eu));         /* 0x01B604 */
        wr32(m, a6 + 0x40u, 0u);                          /* 0x01B60A */
        if ((rd8(m, a6 + 0x0Fu) & 2u) == 0u) {            /* 0x01B612 */
            wr16(m, a6 + 0x58u, 0u);                      /* 0x01B61A */
            push_long(m, r, a6);                          /* 0x01B620 */
            push_word(m, r, 0u);                          /* 0x01B622 */
            push_long(m, r, 0x0001B62Cu);                 /* 0x01B626 */
            Bb_01BE54(m, r);
            r->a[7] += 6u;                                /* 0x01B62C */
        }

        d3 += 1u;                                         /* 0x01B630 */
        d4 = ((d4 + 1u) % (uint16_t)d2) & 0xFFFFu;        /* 0x01B632-0x01B638 */
        if (d4 & 0x8000u)
            d4 |= 0xFFFF0000u;
        d6 += 1u;                                         /* 0x01B63A */
    }
    r->d[6] = d6;

out:
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3]; r->d[4] = sv[4];
    r->a[0] = sv[5]; r->a[1] = sv[6]; r->a[2] = sv[7]; r->a[3] = sv[8]; r->a[6] = sv[9];
    r->a[7] = sp + 4u;                                    /* 0x01B640-0x01B644 */
    return 0;
}
