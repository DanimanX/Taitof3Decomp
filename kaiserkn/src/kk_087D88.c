/* ROM 0x087D88: task body for perspective scroll/line-RAM background effect (fills 0x628000/0x62A000 line tables, builds 80-entry perspective scale table in stack frame, then loops yielding via 0x000A86). */
#include "kk_auto.h"

int Kk_087D88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, a6, d0l, d1l, d3l;
    uint16_t d0w, d1w, d2w, d4w, d6w, d7w;

    switch (r->pc) {
    case 0x00087D88u: goto L_087D88;
    case 0x00087E0Au: goto L_087E0A;
    default: return -1;
    }

L_087D88:
    push_long(m, r, r->a[6]);                                      /* 0x087D88 link.w a6, #$feb8 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] = (uint32_t)(r->a[7] + (int32_t)(int16_t)0xFEB8u);
    wr32(m, a6 - 0x148u, 0u);                                      /* 0x087D8C clr.l -$148(a6) */
    wr32(m, a6 - 0x144u, 0u);                                      /* 0x087D90 clr.l -$144(a6) */
    d0w = 0x8080u;                                                 /* 0x087D94 move.w #$8080, d0 */
    d1w = 0x16E0u ^ 0x003Fu;                                       /* 0x087D98..0x087D9C move.w #$16e0, d1 ; eori.w #$3f, d1 */
    d2w = 0x00DFu;                                                 /* 0x087DA0 move.w #$df, d2 */
    a0 = 0x0062A000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x087DA4..0x087DAA */
    do {
        wr16(m, a0 - 0x2000u, d0w);                                /* 0x087DAE move.w d0, -$2000(a0) */
        wr16(m, a0, d1w);                                          /* 0x087DB2 move.w d1, (a0)+ */
        a0 += 2u;
        d2w = (uint16_t)(d2w - 1u);                                /* 0x087DB4 dbra d2, $87dae */
    } while (d2w != 0xFFFFu);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    d4w = 0x004Fu;                                                 /* 0x087DB8 move.w #$4f, d4 */
    d3l = 0x00014000u;                                             /* 0x087DBC move.l #$14000, d3 */
    a0 = a6 - 0x140u;                                              /* 0x087DC2 lea.l -$140(a6), a0 */
    do {
        uint16_t div;
        uint16_t q, rem;
        d0l = d3l >> 8;                                            /* 0x087DC6..0x087DC8 move.l d3, d0 ; lsr.l #$8, d0 */
        div = (uint16_t)d0l;
        d1l = 0x00010000u;                                         /* 0x087DCA move.l #$10000, d1 */
        q = (uint16_t)(d1l / div);                                 /* 0x087DD0 divu.w d0, d1 */
        rem = (uint16_t)(d1l % div);
        d1l = ((uint32_t)rem << 16) | q;
        d1w = (uint16_t)(0u - (uint16_t)d1l);                      /* 0x087DD2 neg.w d1 */
        d1w = (uint16_t)(d1w + 0x0100u);                           /* 0x087DD4 addi.w #$100, d1 */
        d1l = (d1l & 0xFFFF0000u) | d1w;
        d0w = (uint16_t)((d1w << 8) | 0x0080u);                    /* 0x087DD8..0x087DDC */
        d0l = (d0l & 0xFFFF0000u) | d0w;
        wr16(m, a0, d0w);                                          /* 0x087DE0 move.w d0, (a0)+ */
        a0 += 2u;
        d1l = (uint32_t)d1w * 0x00B7u;                             /* 0x087DE2 mulu.w #$b7, d1 */
        d1w = (uint16_t)((int16_t)(uint16_t)d1l >> 2);             /* 0x087DE6 asr.w #$2, d1 */
        d1l = (d1l & 0xFFFF0000u) | d1w;
        wr16(m, a0, d1w);                                          /* 0x087DE8 move.w d1, (a0)+ */
        a0 += 2u;
        d3l += 0x00000200u;                                        /* 0x087DEA addi.l #$200, d3 */
        d4w = (uint16_t)(d4w - 1u);                                /* 0x087DF0 dbra d4, $87dc6 */
    } while (d4w != 0xFFFFu);
    r->d[0] = d0l;
    r->d[1] = d1l;
    r->d[3] = d3l;
    r->d[4] = set_word(r->d[4], d4w);
    r->a[0] = a0;
    r->d[7] = 0u;                                                  /* 0x087DF4 moveq #$0, d7 */

    wr32(m, a6 - 0x148u, rd32(m, a6 - 0x144u));                    /* 0x087DF6 move.l -$144(a6), -$148(a6) */
    wr32(m, a6 - 0x144u, rd32(m, a5 - 0x7EECu));                   /* 0x087DFC move.l -$7eec(a5), -$144(a6) */
    push_word(m, r, 1u);                                           /* 0x087E02 move.w #$1, -(a7) */
    push_long(m, r, 0x00087E0Au);                                  /* 0x087E06 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_087E0A:
    /* 0x087E0A (no capture reaches it yet, not counted) */
    a6 = r->a[6];
    r->a[7] += 2u;                                                 /* 0x087E0A addq.l #$2, a7 */
    d6w = (uint16_t)(0u - rd16(m, a6 - 0x148u));                   /* 0x087E0C..0x087E10 */
    a1 = 0x0062A000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x087E12..0x087E18 */
    d4w = 0x006Fu;                                                 /* 0x087E1C move.w #$6f, d4 */
    d7w = (uint16_t)r->d[7];
    push_long(m, r, r->d[7]);                                      /* 0x087E20 move.l d7, -(a7) */
    do {
        if (d6w < 0x00E0u) {                                       /* 0x087E22..0x087E26 cmpi.w #$e0, d6 ; bcc.b $87e46 */
            uint32_t off = (uint32_t)(int32_t)(int16_t)d6w * 2u;
            r->d[0] = set_word(r->d[0], d7w);                      /* 0x087E28 move.w d7, d0 */
            r->d[4] = set_word(r->d[4], d4w);
            r->d[6] = set_word(r->d[6], d6w);
            r->d[7] = set_word(r->d[7], d7w);
            r->a[1] = a1;
            push_long(m, r, 0x00087E30u);                          /* 0x087E2A jsr $2a182.l */
            if (Kk_02A182(m, r) < 0) {
                return -1;
            }
            wr16(m, a1 + off - 0x2000u, 0x5080u);                  /* 0x087E30 move.w #$5080, $e000(a1, d6.w*2) */
            d0l = (uint32_t)((int32_t)r->d[0] >> 7);               /* 0x087E38 asr.l #$7, d0 */
            d0w = (uint16_t)(((uint16_t)d0l + 0x0E4Cu) ^ 0x003Fu); /* 0x087E3A..0x087E3E */
            r->d[0] = (d0l & 0xFFFF0000u) | d0w;
            wr16(m, a1 + off, d0w);                                /* 0x087E42 move.w d0, (a1, d6.w*2) */
        }
        d6w = (uint16_t)(d6w + 1u);                                /* 0x087E46 addq.w #$1, d6 */
        d7w = (uint16_t)(d7w + 0x022Bu);                           /* 0x087E48 addi.w #$22b, d7 */
        d4w = (uint16_t)(d4w - 1u);                                /* 0x087E4C dbra d4, $87e22 */
    } while (d4w != 0xFFFFu);
    r->d[7] = rd32(m, r->a[7]);                                    /* 0x087E50 move.l (a7)+, d7 */
    r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 4u)); /* 0x087E52 addq.w #$4, d7 */

    d6w = (uint16_t)(0u - rd16(m, a6 - 0x148u) + 0x0070u);         /* 0x087E54..0x087E5A */
    d4w = 0x004Fu;                                                 /* 0x087E5E move.w #$4f, d4 */
    d3l = 0x00014000u;                                             /* 0x087E62 move.l #$14000, d3 */
    a0 = 0x00628000u;                                              /* 0x087E68 lea.l $628000.l, a0 */
    a1 = 0x0062A000u;                                              /* 0x087E6E lea.l $62a000.l, a1 */
    d0w = rd16(m, a5 - 0x7EF8u);                                   /* 0x087E74 move.w -$7ef8(a5), d0 */
    a0 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x087E78 adda.w d0, a0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;                         /* 0x087E7A adda.w d0, a1 */
    a2 = a6 - 0x140u;                                              /* 0x087E7C lea.l -$140(a6), a2 */
    do {
        if (d6w < 0x00E0u) {                                       /* 0x087E80..0x087E84 */
            uint32_t off = (uint32_t)(int32_t)(int16_t)d6w * 2u;
            wr16(m, a0 + off, rd16(m, a2));                        /* 0x087E86 move.w (a2), (a0, d6.w*2) */
            d0w = (uint16_t)(rd16(m, a2 + 2u) ^ 0x003Fu);          /* 0x087E8A..0x087E8E */
            wr16(m, a1 + off, d0w);                                /* 0x087E92 move.w d0, (a1, d6.w*2) */
        }
        d6w = (uint16_t)(d6w + 1u);                                /* 0x087E96 addq.w #$1, d6 */
        d3l += 0x00000200u;                                        /* 0x087E98 addi.l #$200, d3 */
        a2 += 4u;                                                  /* 0x087E9E addq.l #$4, a2 */
        d4w = (uint16_t)(d4w - 1u);                                /* 0x087EA0 dbra d4, $87e80 */
    } while (d4w != 0xFFFFu);

    d0w = 0x8080u;                                                 /* 0x087EA4 move.w #$8080, d0 */
    d1w = 0x16E0u ^ 0x003Fu;                                       /* 0x087EA8..0x087EAC */
    d2w = 0x000Fu;                                                 /* 0x087EB0 moveq #$f, d2 */
    do {
        if (d6w < 0x00E0u) {                                       /* 0x087EB2..0x087EB6 */
            uint32_t off = (uint32_t)(int32_t)(int16_t)d6w * 2u;
            wr16(m, a0 + off, d0w);                                /* 0x087EB8 move.w d0, (a0, d6.w*2) */
            wr16(m, a1 + off, d1w);                                /* 0x087EBC move.w d1, (a1, d6.w*2) */
        }
        d6w = (uint16_t)(d6w + 1u);                                /* 0x087EC0 addq.w #$1, d6 */
        d2w = (uint16_t)(d2w - 1u);                                /* 0x087EC2 dbra d2, $87eb2 */
    } while (d2w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = (uint32_t)d2w;
    r->d[3] = d3l;
    r->d[4] = set_word(r->d[4], d4w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    wr32(m, a6 - 0x148u, rd32(m, a6 - 0x144u));                    /* 0x087EC6 bra.w $87df6 */
    wr32(m, a6 - 0x144u, rd32(m, a5 - 0x7EECu));                   /* 0x087DFC */
    push_word(m, r, 1u);                                           /* 0x087E02 */
    push_long(m, r, 0x00087E0Au);                                  /* 0x087E06 */
    r->pc = 0x00000A86u;
    return 0;
}
