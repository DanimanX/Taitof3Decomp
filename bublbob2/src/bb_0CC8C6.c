/* ROM 0x0CC8C6: boss phase-2 circular sweep: move by polar velocity (angle
 * +0x62, speed (D5>>16)<<5) via 0x0BDD3E, step angle by +/-2 (+0x71), stop at
 * HP threshold A5+0x6EE2 (advance +0x73, reload A5+0x6EE1=0x3C, shot 0x32),
 * update facing +3 bit 0, and fire spread shot 0x17 when A5+0x6EF6 >= 10. */
#include "bb_auto.h"

/* ROM 0x042694: dispatch a shot by its ROM descriptor and marshal its extra words. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);
    uint32_t fn;

    push_movem(m, r, 0x471Fu);                         /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                        /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);              /* 0x04269C */
    r->a[1] = rd32(m, descriptor);                     /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);                       /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                       /* 0x0426AA */
    r->a[2] = extra;                                   /* 0x0426AE */
    for (unsigned i = count; i != 0u; --i)             /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);                          /* 0x0426C8 */
    push_long(m, r, r->a[1]);                          /* 0x0426CA */
    push_long(m, r, r->d[1]);                          /* 0x0426CC */
    push_long(m, r, r->d[2]);                          /* 0x0426CE */
    push_word(m, r, command);                          /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                      /* 0x0426D2 */
    fn = rd32(m, r->a[0]);
    if (fn == 0x000C3EFEu) {
        if (Bb_0C3EFE(m, r) < 0) return -1;
    } else if (fn == 0x000C5AB0u) {
        if (Bb_0C5AB0(m, r) < 0) return -1;
    } else {
        return -1;
    }
    for (unsigned i = 0; i < 5; ++i)                   /* 0x0426D6-0x0426D8 */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                 /* 0x0426DC rts */
    return 0;
}

int Bb_0CC8C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t d0, d1;
    uint16_t spd, thresh;

    d1 = r->d[5];                                      /* 0x0CC8C6 */
    d1 = (d1 >> 16) | (d1 << 16);                      /* 0x0CC8C8 swap */
    spd = (uint16_t)((uint16_t)d1 << 5);               /* 0x0CC8CA */
    d1 = (d1 & 0xFFFF0000u) | spd;
    d0 = rd8(m, a6 + 0x62u);                           /* 0x0CC8CC-0x0CC8CE */
    r->d[0] = d0;
    r->d[1] = d1;

    push_word(m, r, (uint16_t)d0);                     /* 0x0CC8D2 */
    push_word(m, r, spd);                              /* 0x0CC8D4 */
    push_long(m, r, 0u);                               /* 0x0CC8D6 */
    push_long(m, r, 0u);                               /* 0x0CC8DC */
    push_long(m, r, 0x000CC8E8u);                      /* 0x0CC8E2 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);                        /* 0x0CC8E8 */
    d1 = rd32(m, r->a[7]);                             /* 0x0CC8EC */
    r->a[7] += 0x0Cu;                                  /* 0x0CC8EE */
    r->d[0] = d0;
    r->d[1] = d1;

    if (rd8(m, a6 + 0x71u) != 0u)                      /* 0x0CC8F2 */
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) - 2u)); /* 0x0CC8F8 */
    else
        wr8(m, a6 + 0x62u, (uint8_t)(rd8(m, a6 + 0x62u) + 2u)); /* 0x0CC8FE */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);           /* 0x0CC902 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1);     /* 0x0CC906 */

    thresh = rd16(m, a5 + 0x6EE2u);                    /* 0x0CC90A */
    r->d[0] = set_word(r->d[0], thresh);
    if ((int16_t)thresh >= (int16_t)rd16(m, a6 + 0x60u)) { /* 0x0CC90E-0x0CC912 blt */
        wr16(m, a5 + 0x6EE2u, (uint16_t)(thresh - 3u)); /* 0x0CC914 */
        wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u)); /* 0x0CC918 */
        wr32(m, a6 + 0x26u, 0x000CC358u);              /* 0x0CC91C */
        wr32(m, a6 + 0x2Au, 0x000CC358u);              /* 0x0CC924 */
        wr16(m, a6 + 0x2Eu, 0u);                       /* 0x0CC92C */
        wr8(m, a5 + 0x6EE1u, 0x3Cu);                   /* 0x0CC930 */
        push_word(m, r, 0u);                           /* 0x0CC936 */
        push_long(m, r, rd32(m, a6 + 6u));             /* 0x0CC93A */
        push_long(m, r, rd32(m, a6 + 0x0Au));          /* 0x0CC93E */
        push_long(m, r, a6);                           /* 0x0CC942 */
        push_word(m, r, 0x32u);                        /* 0x0CC944 */
        push_long(m, r, 0x000CC94Eu);                  /* 0x0CC948 jsr 0x042694 */
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;                              /* 0x0CC94E */
    } else {
        uint8_t ang, b;
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CC954 */
        ang = rd8(m, a6 + 0x62u);                      /* 0x0CC95A-0x0CC95C */
        b = (uint8_t)(ang - 0x40u);                    /* 0x0CC960 */
        r->d[0] = b;
        if (b & 0x80u)                                 /* 0x0CC964 bpl */
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CC966 */
    }

    if ((rd8(m, a6 + 0x76u) & 0x0Cu) != 0u &&          /* 0x0CC96C-0x0CC97A */
        (int8_t)rd8(m, a5 + 0x6EF6u) >= 10) {          /* 0x0CC97C-0x0CC982 */
        uint16_t t = (uint16_t)(rd16(m, a5 + 0x6EE6u) - 1u); /* 0x0CC984 */
        wr16(m, a5 + 0x6EE6u, t);
        if (t & 0x8000u) {                             /* 0x0CC988 bpl */
            uint16_t idx = rd8(m, a5 + 0x6EF6u);       /* 0x0CC98A-0x0CC98C */
            uint16_t reload = rd16(m, 0x000CC9BAu + (uint32_t)(idx * 2u)); /* 0x0CC990 */
            r->d[0] = reload;
            wr16(m, a5 + 0x6EE6u, reload);             /* 0x0CC998 */
            push_word(m, r, 0u);                       /* 0x0CC99C */
            push_long(m, r, rd32(m, a6 + 6u));         /* 0x0CC9A0 */
            push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0CC9A4 */
            push_long(m, r, a6);                       /* 0x0CC9A8 */
            push_word(m, r, 0x17u);                    /* 0x0CC9AA */
            push_long(m, r, 0x000CC9B4u);              /* 0x0CC9AE jsr 0x042694 */
            if (h_042694(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;                          /* 0x0CC9B4 */
        }
    }
    r->a[7] += 4u;                                     /* 0x0CC9B8 rts */
    return 0;
}
