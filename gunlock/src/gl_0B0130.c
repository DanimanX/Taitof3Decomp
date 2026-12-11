/* ROM 0x0B0130: Initialize 20 ending particle/star entries at +0x20(A4) and run 0x0B01E6 tick loop via 0x02EDCC. */
#include "gl_auto.h"

int Gl_0B0130(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr32(m, a4 + 0x04u, 0x000B01E6u);                       /* 0x0B0130 */
    wr16(m, a4 + 0x18u, 0x0126u);                           /* 0x0B0138 */
    if (rd8(m, a4 + 0x0Cu) != 0u)                           /* 0x0B013E..0x0B0142 */
        wr16(m, a4 + 0x18u, 0x0140u);                       /* 0x0B0144 */

    uint16_t d0w = (uint16_t)(0x0100u | (uint8_t)rd8(m, a4 + 0x0Du)); /* 0x0B014A..0x0B014E */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x1Cu, d0w);                               /* 0x0B0152 */

    r->d[5] = 0x20u;                                        /* 0x0B0156 */
    if (rd8(m, a4 + 0x0Eu) != 0u)                           /* 0x0B0158..0x0B015C */
        r->d[5] = set_word(r->d[5], 0x0160u);               /* 0x0B015E */

    uint16_t attr = (uint16_t)((rd8(m, a4 + 0x0Fu) & 1u) << 2); /* 0x0B0162..0x0B0168 */
    r->d[0] = set_word(r->d[0], attr);
    wr16(m, a4 + 0x1Au, attr);                              /* 0x0B016A */
    wr16(m, a4 + 0x1Eu, 0u);                                /* 0x0B016E */

    r->d[0] = 0x000003FFu & rd32(m, a5 - 0x7F0Au);          /* 0x0B017A..0x0B0180 */
    r->a[0] = 0x00009EF6u + r->d[0];                        /* 0x0B0174, 0x0B0184 */
    push_long(m, r, 0x000B018Cu);                           /* 0x0B0186 jsr $2946.l */
    if (Gl_002946(m, r) < 0)
        return -1;

    uint16_t d6w = 0x0020u;                                 /* 0x0B018C */
    uint16_t d7w = 0x0013u;                                 /* 0x0B018E */
    uint32_t tbl = r->a[0];
    uint16_t d5w = (uint16_t)r->d[5];
    do {
        uint16_t ext0 = (uint16_t)(int8_t)rd8(m, tbl++);    /* 0x0B0190..0x0B0192 */
        uint16_t xoff = (uint16_t)((ext0 & 0xFF00u) | (uint8_t)((int8_t)ext0 >> 4)); /* 0x0B0194 */
        uint16_t d1w = rd16(m, a4 + 0x1Eu);                 /* 0x0B0196 */
        xoff = (uint16_t)(xoff + d1w);                      /* 0x0B019A */
        d1w = (uint16_t)(int8_t)(uint8_t)(d1w + 0x10u);     /* 0x0B019C..0x0B01A0 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a4 + 0x1Eu, d1w);                           /* 0x0B01A2 */
        wr16(m, a4 + d6w, xoff);                            /* 0x0B01A6 */

        uint16_t ypos = (uint16_t)((int16_t)(int8_t)rd8(m, tbl++) - (int16_t)d5w); /* 0x0B01AA..0x0B01AE */
        wr16(m, a4 + d6w + 2u, ypos);                       /* 0x0B01B0 */

        uint16_t speed = (uint16_t)((rd8(m, tbl++) & 0x0Fu) + 2u); /* 0x0B01B4..0x0B01B8 */
        wr16(m, a4 + d6w + 4u, speed);                      /* 0x0B01BA */

        uint8_t timer = (uint8_t)((rd8(m, tbl++) & 0x1Fu) + 0x20u); /* 0x0B01BE..0x0B01C2 */
        wr8(m, a4 + d6w + 6u, timer);                       /* 0x0B01C6 */
        wr8(m, a4 + d6w + 7u, timer);                       /* 0x0B01CA */

        uint16_t kind = (uint16_t)(rd8(m, tbl++) & 0x0Fu);  /* 0x0B01CE..0x0B01D0 */
        wr16(m, a4 + d6w + 8u, kind);                       /* 0x0B01D2 */

        uint16_t anim = (uint16_t)(rd8(m, tbl++) & 3u);     /* 0x0B01D6..0x0B01D8 */
        r->d[0] = anim;
        wr16(m, a4 + d6w + 10u, anim);                      /* 0x0B01DA */

        d6w = (uint16_t)(d6w + 12u);                        /* 0x0B01DE */
    } while ((uint16_t)(--d7w) != 0xFFFFu);                 /* 0x0B01E2 */
    r->a[0] = tbl;

    /* 0x0B01E6 tick entry */
    r->d[0] = rd32(m, a4 + 0x10u);                          /* 0x0B01E6 */
    if (r->d[0] < rd32(m, rd32(m, a4 + 0x14u) + 0x68u)) {   /* 0x0B01EA..0x0B01F2 */
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);
        wr16(m, a4, 0u);                                    /* 0x0B0266 clr.w (a4) */
        r->a[7] += 4u;                                      /* 0x0B0268 rts */
        return 0;
    }

    d6w = 0x0020u;                                          /* 0x0B01F4 */
    d7w = 0x0013u;                                          /* 0x0B01F6 */
    do {
        uint16_t kind = rd16(m, a4 + d6w + 8u);             /* 0x0B01F8 */
        r->a[0] = rd32(m, 0x000B026Au + (uint32_t)(int16_t)kind * 4u); /* 0x0B01FC */

        int16_t y = (int16_t)(rd16(m, a4 + d6w + 4u) + rd16(m, a4 + d6w + 2u)); /* 0x0B0202..0x0B0206 */
        if (y >= 0x00B8) {                                  /* 0x0B020A..0x0B020E */
            y = (int16_t)0xFF48;                            /* 0x0B0210 */
            int16_t jitter = (int16_t)((rd16(m, a5 - 0x7F0Au) & 0x3Fu) - 0x1F); /* 0x0B0214..0x0B021A */
            wr16(m, a4, (uint16_t)(rd16(m, a4) + jitter));  /* 0x0B021E */
        }
        wr16(m, a4 + d6w + 2u, (uint16_t)y);                /* 0x0B0220 */

        r->d[0] = set_word(r->d[0], rd16(m, a4 + d6w));     /* 0x0B0224 */
        r->d[1] = set_word(r->d[1], (uint16_t)y);
        r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x1Cu));   /* 0x0B0228 */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x18u));   /* 0x0B022C */
        r->d[4] = rd8(m, a4 + 0x1Du);                       /* 0x0B0230..0x0B0232 */
        uint16_t frame = (uint16_t)(rd16(m, a4 + d6w + 10u) + rd16(m, a4 + 0x1Au)); /* 0x0B0236..0x0B023A */
        r->d[5] = set_word(r->d[5], frame);

        int8_t t = (int8_t)(rd8(m, a4 + d6w + 6u) - 1u);    /* 0x0B023E */
        wr8(m, a4 + d6w + 6u, (uint8_t)t);
        if (t < 0) {                                        /* 0x0B0242 */
            wr8(m, a4 + d6w + 6u, rd8(m, a4 + d6w + 7u));   /* 0x0B0244 */
            int16_t aidx = (int16_t)(rd16(m, a4 + d6w + 10u) - 1u); /* 0x0B024A */
            if (aidx < 0)                                   /* 0x0B024E */
                aidx = 3;                                   /* 0x0B0250 */
            wr16(m, a4 + d6w + 10u, (uint16_t)aidx);
        }

        r->d[6] = set_word(r->d[6], d6w);
        push_long(m, r, 0x000B025Cu);                       /* 0x0B0256 jsr $2edcc.l */
        if (Gl_02EDCC(m, r) < 0)
            return -1;

        d6w = (uint16_t)(d6w + 12u);                        /* 0x0B025C */
    } while ((uint16_t)(--d7w) != 0xFFFFu);                 /* 0x0B0260 */

    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[7] += 4u;                                          /* 0x0B0264 rts */
    return 0;
}
