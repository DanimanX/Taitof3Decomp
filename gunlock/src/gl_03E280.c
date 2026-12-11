/* ROM 0x03E280: advance the 8-byte path script at A4+0x68 when timer A4+0x80
 * hits zero (mirroring angle if parent+0x62 is set, setting target velocity
 * A4+0x74/A4+0x78 from sin/cos), then integrate velocity/position at 0x03E308
 * and update facing angle A4+0x38 via 0x03A9AE. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009EF6u + (uint32_t)idx * 2u)); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x00009F76u + (uint32_t)idx * 2u)); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

int Gl_03E280(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a2, parent, d0, d1, d2;
    uint16_t timer, w;

    timer = (uint16_t)(rd16(m, a4 + 0x80u) - 1u);                      /* 0x03E280 subq.w #$1, $80(a4) */
    wr16(m, a4 + 0x80u, timer);
    if (timer == 0u) {                                                 /* 0x03E284 bne.w $3e308 */
        a2 = rd32(m, a4 + 0x68u);                                      /* 0x03E288 movea.l $68(a4), a2 */
        w = rd16(m, a2);                                               /* 0x03E28E move.w (a2)+, d2 */
        a2 += 2u;
        d2 = (uint32_t)w;                                              /* 0x03E28C moveq #0, d2 */
        r->a[2] = a2;
        r->d[2] = d2;
        if ((int16_t)w < 0) {                                          /* 0x03E290 bmi.w $3e346 */
            wr16(m, a4 + 0x80u, 1u);                                   /* 0x03E346 move.w #1, $80(a4) */
            wr32(m, a4 + 0x68u, a2);                                   /* 0x03E34C move.l a2, $68(a4) */
            r->a[7] = sp + 4u;                                         /* 0x03E350 rts */
            return 0;
        }
        wr16(m, a4 + 0x7Cu, rd16(m, a2)); a2 += 2u;                    /* 0x03E294 move.w (a2)+, $7c(a4) */
        wr16(m, a4 + 0x7Eu, rd16(m, a2)); a2 += 2u;                    /* 0x03E298 move.w (a2)+, $7e(a4) */
        wr16(m, a4 + 0x80u, rd16(m, a2)); a2 += 2u;                    /* 0x03E29C move.w (a2)+, $80(a4) */
        wr32(m, a4 + 0x68u, a2);                                       /* 0x03E2A0 move.l a2, $68(a4) */
        r->a[2] = a2;

        parent = rd32(m, a4 + 0x6Cu);                                  /* 0x03E2A4 tst.b ([$6c,a4],$62) */
        if (rd8(m, parent + 0x62u) != 0u) {                            /* 0x03E2AC beq.b $3e2b8 */
            uint8_t b = (uint8_t)(d2 & 0xFFu);
            b = (uint8_t)(b - 0x40u);                                  /* 0x03E2AE subi.b #$40, d2 */
            b = (uint8_t)(0u - b);                                     /* 0x03E2B2 neg.b d2 */
            b = (uint8_t)(b + 0x40u);                                  /* 0x03E2B4 addi.b #$40, d2 */
            d2 = (d2 & 0xFFFFFF00u) | b;
            r->d[2] = d2;
        }
        wr8(m, a4 + 0x70u, (uint8_t)(d2 & 0xFFu));                     /* 0x03E2B8 move.b d2, $70(a4) */

        if (rd16(m, a4 + 0x7Eu) == 0u) {                               /* 0x03E2BC..0x03E2C0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2 & 0xFFu);          /* 0x03E2C2 move.b d2, d0 */
            push_long(m, r, 0x03E2CAu);                                /* 0x03E2C4 jsr $9e5e.l */
            sub_9E5E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 4);                    /* 0x03E2CA asr.l #4, d0 */
            wr32(m, a4 + 0x74u, d0);                                   /* 0x03E2CC move.l d0, $74(a4) */

            r->d[0] = (d0 & 0xFFFFFF00u) | (d2 & 0xFFu);               /* 0x03E2D0 move.b d2, d0 */
            push_long(m, r, 0x03E2D8u);                                /* 0x03E2D2 jsr $9e4e.l */
            sub_9E4E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 4);                    /* 0x03E2D8 asr.l #4, d0 */
            wr32(m, a4 + 0x78u, d0);                                   /* 0x03E2DA move.l d0, $78(a4) */
        } else {
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2 & 0xFFu);          /* 0x03E2E0 move.b d2, d0 */
            push_long(m, r, 0x03E2E8u);                                /* 0x03E2E2 jsr $9e5e.l */
            sub_9E5E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 3);                    /* 0x03E2E8 asr.l #3, d0 */
            d1 = (uint32_t)((int32_t)d0 >> 2);                         /* 0x03E2EA..0x03E2EC */
            d0 += d1;                                                  /* 0x03E2EE add.l d1, d0 */
            wr32(m, a4 + 0x74u, d0);                                   /* 0x03E2F0 move.l d0, $74(a4) */

            r->d[0] = (d0 & 0xFFFFFF00u) | (d2 & 0xFFu);               /* 0x03E2F4 move.b d2, d0 */
            push_long(m, r, 0x03E2FCu);                                /* 0x03E2F6 jsr $9e4e.l */
            sub_9E4E(m, r);
            d0 = (uint32_t)((int32_t)r->d[0] >> 3);                    /* 0x03E2FC asr.l #3, d0 */
            d1 = (uint32_t)((int32_t)d0 >> 2);                         /* 0x03E2FE..0x03E300 */
            d0 += d1;                                                  /* 0x03E302 add.l d1, d0 */
            wr32(m, a4 + 0x78u, d0);                                   /* 0x03E304 move.l d0, $78(a4) */
        }
    }

    /* 0x03E308 */
    d0 = rd32(m, a4 + 0x74u);                                          /* 0x03E308 move.l $74(a4), d0 */
    d1 = rd32(m, a4 + 0x18u);                                          /* 0x03E30C move.l $18(a4), d1 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 6);                          /* 0x03E310..0x03E312 */
    d1 += d0;                                                          /* 0x03E314 add.l d0, d1 */
    wr32(m, a4 + 0x18u, d1);                                           /* 0x03E316 move.l d1, $18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1);                     /* 0x03E31A add.l d1, $8(a4) */

    d0 = rd32(m, a4 + 0x78u);                                          /* 0x03E31E move.l $78(a4), d0 */
    d1 = rd32(m, a4 + 0x1Cu);                                          /* 0x03E322 move.l $1c(a4), d1 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 6);                          /* 0x03E326..0x03E328 */
    d1 += d0;                                                          /* 0x03E32A add.l d0, d1 */
    wr32(m, a4 + 0x1Cu, d1);                                           /* 0x03E32C move.l d1, $1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);                     /* 0x03E330 add.l d1, $c(a4) */

    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x70u);            /* 0x03E334 move.b $70(a4), d2 */
    r->d[1] = set_word(d1, rd16(m, a4 + 0x7Cu));                       /* 0x03E338 move.w $7c(a4), d1 */
    push_long(m, r, 0x03E342u);                                        /* 0x03E33C jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0)
        return -1;
    r->d[0] = 0u;                                                      /* 0x03E342 moveq #0, d0 */
    r->a[7] = sp + 4u;                                                 /* 0x03E344 rts */
    return 0;
}
