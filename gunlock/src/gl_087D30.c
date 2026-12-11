/* ROM 0x087D30: update boss/enemy dive-in phase, smoke spawns, and transition to depth sequence. */
#include "gl_auto.h"

static void s_divs_w(uint32_t *dn, int16_t divisor)
{
    int32_t dividend = (int32_t)*dn;
    int32_t q, rem;

    if (divisor == 0)
        return;
    q = dividend / (int32_t)divisor;
    rem = dividend % (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return;
    *dn = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x0B562A: conditional sound command dispatch (early exit when disabled). */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {                /* 0x0B562A..0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) { /* 0x0B5630..0x0B563A */
            r->a[7] += 4u;                                  /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E..0x0B568C (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x03A606: allocate an auxiliary effect/smoke slot and initialize its fields. */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);                               /* 0x03A606 move.l d7,-(a7) */
    tog = (uint8_t)(~rd8(m, a5 + 0x620Du));                 /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, tog);
    if ((int8_t)tog >= 0) {                                 /* 0x03A60C bmi.b $3a62c */
        a1 = 0x0041C608u;                                   /* 0x03A60E lea.l $41c608.l,a1 */
        d7w = 0x002Fu;                                      /* 0x03A614 move.w #$2f,d7 */
        do {
            if (rd16(m, a1) == 0u)                          /* 0x03A618..0x03A61A */
                goto found;
            a1 += 0x80u;                                    /* 0x03A61C */
            d7w = (uint16_t)(d7w - 1u);                     /* 0x03A620 dbra */
        } while (d7w != 0xFFFFu);
        r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;          /* 0x03A624 */
        r->a[1] = 0u;                                       /* 0x03A626 */
        r->a[7] += 4u;                                      /* 0x03A62A rts */
        return 0;
    }

    a1 = 0x0041DE08u;                                       /* 0x03A62C lea.l $41de08.l,a1 */
    d7w = 0x002Fu;                                          /* 0x03A632 move.w #$2f,d7 */
    do {
        a1 -= 0x80u;                                        /* 0x03A636 */
        if (rd16(m, a1) == 0u)                              /* 0x03A63A..0x03A63C */
            goto found;
        d7w = (uint16_t)(d7w - 1u);                         /* 0x03A63E dbra */
    } while (d7w != 0xFFFFu);
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;              /* 0x03A642 */
    r->a[1] = 0u;                                           /* 0x03A644 */
    r->a[7] += 4u;                                          /* 0x03A648 rts */
    return 0;

found:
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x03A64A move.w d3,(a1) */
    wr32(m, a1 + 0x04u, rd32(m, 0x000394B4u + (uint32_t)((int32_t)(int16_t)r->d[3] * 4))); /* 0x03A64C */
    wr32(m, a1 + 0x08u, r->d[0]);                           /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                           /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                                /* 0x03A65E */
    wr16(m, a1 + 0x34u, 0u);                                /* 0x03A662 */
    wr16(m, a1 + 0x3Au, 0u);                                /* 0x03A666 */
    wr16(m, a1 + 0x24u, 0x07FFu);                           /* 0x03A66A */
    wr16(m, a1 + 0x26u, 0x07FFu);                           /* 0x03A670 */
    r->a[1] = a1;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;              /* 0x03A676 */
    r->a[7] += 4u;                                          /* 0x03A67A rts */
    return 0;
}

/* ROM 0x03B7A8: set up sprite draw parameters and tail-dispatch into Gl_02A04E or Gl_029BD8 + Gl_03B886. */
static int sGl_03B7A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w;
    int16_t d5w;
    uint32_t a0;

    wr32(m, a4 + 0x60u, 0x0003BA5Eu);                       /* 0x03B7A8 */
    wr32(m, a4 + 0x64u, 0x000C4ED6u);                       /* 0x03B7B0 */
    wr32(m, a4 + 0x6Cu, 0x0003B886u);                       /* 0x03B7B8..0x03B7C6 */

    d0w = (uint16_t)rd8(m, a4 + 0x41u);                     /* 0x03B7CE */
    d0w &= 0x00C0u;                                         /* 0x03B7D2 */
    d0w = (uint16_t)(d0w + 0x000Au);                        /* 0x03B7D6 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 0x46u, d0w);                               /* 0x03B7DA */

    d0w = rd16(m, a4 + 0x42u);                              /* 0x03B7DE */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                        /* 0x03B7E2 beq.b $3b83a */
        int32_t ext = (int32_t)(int16_t)(d0w + 0x0100u);    /* 0x03B7E4..0x03B7E8 */
        uint32_t v68 = (uint32_t)(ext << 8);                /* 0x03B7EA */
        r->d[0] = v68;
        wr32(m, a4 + 0x68u, v68);                           /* 0x03B7EC */
        wr32(m, a4 + 0x04u, 0x0003B7F8u);                   /* 0x03B7F0 */

        a0 = rd32(m, a4 + 0x60u);                           /* 0x03B7F8 */
        d5w = (int16_t)(int8_t)rd8(m, a0++);                /* 0x03B7FC..0x03B7FE */
        r->d[5] = set_word(r->d[5], (uint16_t)d5w);
        r->a[0] = a0;
        if (d5w < 0) {                                      /* 0x03B800 bmi.b $3b868 */
            wr16(m, a4, 0u);                                /* 0x03B868 */
            r->a[7] += 4u;                                  /* 0x03B86A rts */
            return 0;
        }
        wr32(m, a4 + 0x60u, a0);                            /* 0x03B802 */
        d0w = (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u);    /* 0x03B806..0x03B80A */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[4] = rd32(m, a4 + 0x68u);                      /* 0x03B80E */
        s_divs_w(&r->d[4], (int16_t)d0w);                   /* 0x03B812 */
        {
            uint16_t d4w = (uint16_t)(-(int16_t)(uint16_t)r->d[4] + 0x0100); /* 0x03B814..0x03B816 */
            if (d4w >= 0x0100u)                             /* 0x03B81A..0x03B81E */
                r->d[4] = 0u;                               /* 0x03B820 */
            else
                r->d[4] = set_word(r->d[4], d4w);
        }
        r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x03B822 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));   /* 0x03B828 */
        r->a[0] = rd32(m, a4 + 0x64u);                      /* 0x03B82C */
        push_long(m, r, rd32(m, a4 + 0x6Cu));               /* 0x03B830 */
        if (Gl_02A04E(m, r) < 0)                            /* 0x03B834 jmp $2a04e.l */
            return -1;
        return Gl_03B886(m, r);                             /* 0x03B886 tail */
    }

    wr32(m, a4 + 0x04u, 0x0003B842u);                       /* 0x03B83A */
    a0 = rd32(m, a4 + 0x60u);                               /* 0x03B842 */
    d5w = (int16_t)(int8_t)rd8(m, a0++);                    /* 0x03B846..0x03B848 */
    r->d[5] = set_word(r->d[5], (uint16_t)d5w);
    r->a[0] = a0;
    if (d5w < 0) {                                          /* 0x03B84A bmi.b $3b868 */
        wr16(m, a4, 0u);                                    /* 0x03B868 */
        r->a[7] += 4u;                                      /* 0x03B86A rts */
        return 0;
    }
    wr32(m, a4 + 0x60u, a0);                                /* 0x03B84C */
    r->d[0] = rd32(m, a4 + 0x08u);                          /* 0x03B850 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));       /* 0x03B856 */
    r->a[0] = rd32(m, a4 + 0x64u);                          /* 0x03B85A */
    push_long(m, r, rd32(m, a4 + 0x6Cu));                   /* 0x03B85E */
    if (Gl_029BD8(m, r) < 0)                                /* 0x03B862 jmp $29bd8.l */
        return -1;
    return Gl_03B886(m, r);                                 /* 0x03B886 tail */
}

int Gl_087D30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3;
    uint16_t w;

    if ((int32_t)rd32(m, a4 + 0x10u) >= 0x4000) {           /* 0x087D30..0x087D38 */
        push_word(m, r, 0x0032u);                           /* 0x087DE0 */
        push_long(m, r, 0x00087DEAu);                       /* 0x087DE4 */
        if (sGl_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                      /* 0x087DEA */

        push_word(m, r, 0x0033u);                           /* 0x087DEC */
        push_long(m, r, 0x00087DF6u);                       /* 0x087DF0 */
        if (sGl_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                      /* 0x087DF6 */

        wr32(m, a4 + 0x40u, 0u);                            /* 0x087DF8 */
        wr32(m, a4 + 0x20u, 0u);                            /* 0x087DFC */
        wr32(m, a4 + 0x10u, 0x00004000u);                   /* 0x087E00 */
        return sGl_03B7A8(m, r);                            /* 0x087E08 jmp $3b7a8.l */
    }

    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);               /* 0x087D3C subq.w */
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w < 0) {                                   /* 0x087D40 bpl.b $87da0 */
        uint8_t b62;

        push_word(m, r, 0x0031u);                           /* 0x087D42 */
        push_long(m, r, 0x00087D4Cu);                       /* 0x087D46 */
        if (sGl_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                      /* 0x087D4C */

        w = (uint16_t)(((uint16_t)rd8(m, a5 - 0x7F0Au) & 3u) + 3u); /* 0x087D4E..0x087D56 */
        wr16(m, a4 + 0x60u, w);                             /* 0x087D58 */
        d0 = (uint32_t)((int32_t)(int8_t)rd8(m, a5 - 0x7F09u) << 6) + rd32(m, a4 + 0x08u); /* 0x087D5C..0x087D64 */
        d1 = (uint32_t)((int32_t)(int8_t)rd8(m, a5 - 0x7F08u) >> 5) + rd32(m, a4 + 0x0Cu); /* 0x087D68..0x087D70 */
        d2 = rd32(m, a4 + 0x10u);                           /* 0x087D74 */
        d3 = 0x0000004Eu;                                   /* 0x087D78 */
        b62 = (uint8_t)((rd8(m, a4 + 0x62u) + 1u) & 3u);    /* 0x087D7A..0x087D7E */
        wr8(m, a4 + 0x62u, b62);
        if (b62 == 0u)                                      /* 0x087D84 */
            d3 = 0x0000004Du;                               /* 0x087D86 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = 0u;                                       /* 0x087D88 */
        push_long(m, r, 0x00087D90u);                       /* 0x087D8A */
        sGl_03A606(m, r);
        if (r->a[1] != 0u) {                                /* 0x087D90 beq.b $87da0 */
            r->d[0] = rd32(m, a4 + 0x18u);                  /* 0x087D92 */
            r->d[1] = rd32(m, a4 + 0x1Cu);
            r->d[2] = 0u;                                   /* 0x087D98 */
            wr32(m, r->a[1] + 0x18u, r->d[0]);              /* 0x087D9A */
            wr32(m, r->a[1] + 0x1Cu, r->d[1]);
            wr32(m, r->a[1] + 0x20u, 0u);
        }
    }

    d0 = rd32(m, a4 + 0x18u);                               /* 0x087DA0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                      /* 0x087DA4 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0);          /* 0x087DA6 */

    d0 = (uint32_t)((int32_t)rd32(m, a5 - 0x294Cu) >> 1) - rd32(m, a4 + 0x1Cu); /* 0x087DAA..0x087DB0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                      /* 0x087DB4 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0);          /* 0x087DB6 */

    d0 = 0x00000280u - rd32(m, a4 + 0x20u);                 /* 0x087DBA..0x087DC0 */
    d0 = (uint32_t)((int32_t)d0 >> 6);                      /* 0x087DC4 */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + d0);          /* 0x087DC6 */

    d0 = rd32(m, a4 + 0x18u);                               /* 0x087DCA */
    d1 = rd32(m, a4 + 0x1Cu);
    d2 = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);          /* 0x087DD0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);          /* 0x087DD4 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d2);          /* 0x087DD8 */

    /* 0x087DDC bra.w $87c10 */
    d3 = set_word(r->d[3], rd16(m, a4 + 0x46u));            /* 0x087C10 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                /* 0x087C14..0x087C18 */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);           /* 0x087C1A */
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)                                /* 0x087C1E */
            d3 = 2u;                                        /* 0x087C20 moveq #$2,d3 */
    }
    r->a[0] = 0x000C235Eu;                                  /* 0x087C22 */
    r->d[0] = rd32(m, a4 + 0x08u);                          /* 0x087C28 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00000D00u;            /* 0x087C2E */
    r->d[2] = rd32(m, a4 + 0x10u);                          /* 0x087C34 */
    r->d[3] = d3;
    if (r->d[2] == 0u) {                                    /* 0x087C38 */
        push_long(m, r, 0x00087C40u);                       /* 0x087C3A */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x00087C48u);                       /* 0x087C42 */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C30BAu;                                  /* 0x087C48 */
    r->d[0] = rd32(m, a4 + 0x08u);                          /* 0x087C4E */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[3]);         /* 0x087C54 */
    push_long(m, r, 0x00087C5Cu);                           /* 0x087C56 */
    if (Gl_02AD64(m, r) < 0)
        return -1;
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);         /* 0x087C5C */

    r->d[0] = rd32(m, a4 + 0x08u);                          /* 0x087C5E */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);                          /* 0x087C64 */
    if (r->d[2] == 0u) {                                    /* 0x087C68 */
        push_long(m, r, 0x00087C70u);                       /* 0x087C6A */
        if (Gl_02D904(m, r) < 0)
            return -1;
        r->d[4] = 0u;                                       /* 0x087C70 */
    } else {
        r->d[2] += 0x00000100u;                             /* 0x087C74 */
        push_long(m, r, 0x00087C80u);                       /* 0x087C7A */
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                 /* 0x087C80 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                   /* 0x087C86 */

    if (rd8(m, a4 + 0x65u) != 0u) {                         /* 0x087C8A..0x087C8E */
        /* 0x087C90..0x087CBE (no capture reaches it yet, not counted) */
        return -1;
    }

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                 /* 0x087CC0..0x087CC4 */
        r->a[7] += 4u;                                      /* 0x087CDC rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                          /* 0x087CC6..0x087CCA */
        return Gl_030738(m, r);                             /* 0x087CCA beq.l $30738 */

    r->d[2] = 4u;                                           /* 0x087CD0 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x087CD2 */
    return Gl_03058A(m, r);                                 /* 0x087CD6 jmp $3058a.l */
}
