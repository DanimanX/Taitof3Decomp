/* ROM 0x03E762: winged drone approach/arc-in phase handler, transitioning to 0x03E834 or 0x03E982. */
#include "gl_auto.h"

/* ROM 0x009E5E: 256-entry signed word cos table lookup. */
static uint32_t s_tbl_cos(const f3mem_t *m, uint32_t d0)
{
    uint16_t w = rd16(m, 0x00009F76u + (d0 & 0xFFu) * 2u);
    return (uint32_t)(int32_t)(int16_t)w;
}

/* ROM 0x03A8EA: pick nearest active player record into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t active = rd8(m, a5 - 0x34EEu);

    r->d[0] = rd32(m, a4 + 0x08u);                          /* 0x03A8EA movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | active;              /* 0x03A8F0 move.b -$34ee(a5), d4 */
    if (active == 0u || (active & 0x02u) == 0u) {            /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                              /* 0x03A92A */
    } else if ((active & 0x01u) == 0u) {                     /* 0x03A8FC..0x03A900 */
        r->a[1] = a5 - 0x33ECu;                              /* 0x03A930 */
    } else {
        push_long(m, r, r->d[1]);                            /* 0x03A902 movem.l d0-d1, -(a7) */
        push_long(m, r, r->d[0]);
        r->d[2] = rd32(m, a5 - 0x34E4u);                     /* 0x03A906 */
        r->d[3] = rd32(m, a5 - 0x34E0u);
        push_long(m, r, 0x0003A912u);                        /* 0x03A90C jsr $b7b6.l */
        if (Gl_00B7B6(m, r) < 0)
            return -1;
        r->d[4] = set_word(r->d[4], (uint16_t)r->d[1]);      /* 0x03A912 move.w d1, d4 */
        r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;           /* 0x03A914 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[2] = rd32(m, a5 - 0x33E4u);                     /* 0x03A918 */
        r->d[3] = rd32(m, a5 - 0x33E0u);
        push_long(m, r, 0x0003A924u);                        /* 0x03A91E jsr $b7b6.l */
        if (Gl_00B7B6(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {         /* 0x03A924..0x03A926 */
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);  /* 0x03A928 */
            r->a[1] = a5 - 0x34ECu;                          /* 0x03A92A */
        } else {
            r->a[1] = a5 - 0x33ECu;                          /* 0x03A930 */
        }
    }
    r->a[7] += 4u;                                           /* 0x03A92E / 0x03A934 rts */
    return 0;
}

int Gl_03E762(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd8(m, a4 + 0xD0u) != 0u || rd8(m, a4 + 0xD1u) != 0u) { /* 0x03E762..0x03E76E */
        return Gl_03E982(m, r);                              /* 0x03E766 / 0x03E76E bne.w $3e982 */
    }

    uint8_t cnt = rd8(m, a4 + 0x6Eu);                        /* 0x03E772..0x03E774 */
    uint8_t next_cnt = (uint8_t)(cnt - 1u);                  /* 0x03E778 subq.b #$1, d0 */
    r->d[0] = (uint32_t)next_cnt;

    if (cnt > 1u) {                                          /* 0x03E77A bhi.b $3e7f2 */
        wr8(m, a4 + 0x6Eu, next_cnt);                        /* 0x03E7F2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | next_cnt;        /* 0x03E7F6 move.b d0, d1 */
        uint32_t d2 = rd32(m, a4 + 0x10u);                   /* 0x03E7F8 move.l $10(a4), d2 */
        push_long(m, r, 0x0003E802u);                        /* 0x03E7FC jsr $9e5e.l */
        uint32_t d0 = s_tbl_cos(m, r->d[0]);
        r->a[7] += 4u;
        d0 = (uint32_t)(-(int32_t)(d0 << 1)) + 0x8000u;      /* 0x03E802..0x03E806 */
        wr32(m, a4 + 0x10u, d0);                             /* 0x03E80C move.l d0, $10(a4) */
        d0 -= d2;                                            /* 0x03E810 sub.l d2, d0 */
        wr32(m, a4 + 0x20u, d0);                             /* 0x03E812 move.l d0, $20(a4) */

        push_long(m, r, 0x0003E81Eu);                        /* 0x03E816..0x03E818 jsr $9e5e.l */
        d0 = s_tbl_cos(m, r->d[1]);
        r->a[7] += 4u;
        r->a[0] = 0x00009F76u;
        d2 = rd32(m, a4 + 0x64u);                            /* 0x03E81E move.l $64(a4), d2 */
        d0 = (uint32_t)((int32_t)d0 >> 8);                   /* 0x03E822 asr.l #$8, d0 */
        d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d2); /* 0x03E824 muls.w d2, d0 */
        d0 = (uint32_t)((int32_t)d0 >> 6);                   /* 0x03E826 asr.l #$6, d0 */
        wr32(m, a4 + 0x1Cu, d0);                             /* 0x03E828 move.l d0, $1c(a4) */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);       /* 0x03E82C add.l d0, $c(a4) */
        r->d[0] = d0;
        r->d[2] = d2;
        return Gl_03F436(m, r);                              /* 0x03E830 jmp $3f436(pc) */
    }

    push_long(m, r, 0x0003E782u);                            /* 0x03E77C jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x78u, r->a[1]);                            /* 0x03E782 move.l a1, $78(a4) */
    wr8(m, a4 + 0x6Eu, 0u);                                  /* 0x03E786 sf.b $6e(a4) */
    wr32(m, a4 + 0x04u, 0x0003E834u);                        /* 0x03E78A move.l #$3e834, $4(a4) */
    wr32(m, a4 + 0x88u, 0x60u);                              /* 0x03E792 move.l #$60, $88(a4) */

    uint32_t spd = rd32(m, a4 + 0x64u);                      /* 0x03E79A move.l $64(a4), d0 */
    wr32(m, a4 + 0x1Cu, spd);                                /* 0x03E7A0 move.l d0, $1c(a4) */
    uint32_t d1 = spd + spd;                                 /* 0x03E7A4 add.l d1, d1 */
    wr32(m, a4 + 0x64u, d1);                                 /* 0x03E7A6 move.l d1, $64(a4) */

    wr16(m, a4 + 0x38u, 0x4000u);                            /* 0x03E7AA..0x03E7B0 */
    wr16(m, a4 + 0x62u, 0x4000u);                            /* 0x03E7B4 */
    wr32(m, a4 + 0x10u, 0u);                                 /* 0x03E7B8 */
    wr32(m, a4 + 0x20u, 0u);                                 /* 0x03E7BC */
    wr16(m, a4 + 0x46u, 0x001Cu);                            /* 0x03E7C0 */
    if (rd8(m, a4 + 0x40u) != 0u) {                          /* 0x03E7C6..0x03E7CA */
        wr16(m, a4 + 0x46u, 0x0038u);                        /* 0x03E7CC */
    }
    wr16(m, a4 + 0x60u, 0xA800u);                            /* 0x03E7D2 */
    wr8(m, a4 + 0x77u, 0u);                                  /* 0x03E7D8 sf.b $77(a4) */

    uint32_t dx = rd32(m, a4 + 0x08u) - rd32(m, a5 - 0x2968u); /* 0x03E7DC..0x03E7E0 */
    if ((int32_t)dx < 0) {                                   /* 0x03E7E4 bpl.b $3e834 */
        wr16(m, a4 + 0x60u, 0xD800u);                        /* 0x03E7E6 */
        wr8(m, a4 + 0x77u, 0xFFu);                           /* 0x03E7EC st.b $77(a4) */
    }
    r->d[0] = dx;
    r->d[1] = 0u;
    return Gl_03E834(m, r);                                  /* 0x03E7E4 / 0x03E7F0 -> 0x03E834 */
}
