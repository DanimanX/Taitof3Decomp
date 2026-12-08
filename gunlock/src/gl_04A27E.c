/* ROM 0x04A27E: state of the 0x4A0xx object family that locks the final
 * heading 0xC0: it turns +0x38 toward 0xC0 (0x03A982) or halves the velocity
 * +0x18/+0x1C and checks the dive distance +0x7C, then runs the shared
 * 0x04A2CE velocity/sprite tail (0x04B638, 0x029BD8 / 0x02A12C, 0x02B310)
 * and the 0x04A33A collision tail, which ends in the common sprite tail
 * 0x04A8D4/0x04A990. */
#include "gl_auto.h"

static int s_4A8D4(const f3mem_t *m, f3regs_t *r);
static int s_4A5E0(const f3mem_t *m, f3regs_t *r);
static int s_4A5B8(const f3mem_t *m, f3regs_t *r);
static int s_4A714(const f3mem_t *m, f3regs_t *r);
static int s_4A950(const f3mem_t *m, f3regs_t *r);
static int s_4A990(const f3mem_t *m, f3regs_t *r);
static int s_4A7E4(const f3mem_t *m, f3regs_t *r);
static int s_4A7BA(const f3mem_t *m, f3regs_t *r);
static int s_4A6C6(const f3mem_t *m, f3regs_t *r);
static int sub_49E88(const f3mem_t *m, f3regs_t *r);
static void sub_3A8EA(const f3mem_t *m, f3regs_t *r);

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x04A550: next state of the 0x4A5xx object (0x4A5B8 / 0x4A5D4). */
static int s_4A550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u));         /* 0x04A550 addq.w #$1, $70(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x408000u - 0x5CF0u);   /* 0x04A554 move.w -$5cf0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 3); /* 0x04A558 lsr.w #$3, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 3u); /* 0x04A55A addq.w #$3, d0 */
    if ((uint16_t)r->d[0] <= rd16(m, a4 + 0x70u))                      /* 0x04A55C cmp.w $70(a4), d0 ; 0x04A560 bls.w $4a68a */
        return -1;                                    /* 0x04A68A not translated */

    wr16(m, a4 + 0x60u, 0x001Eu);                                      /* 0x04A564 move.w #$1e, $60(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x408000u - 0x7F0Au);   /* 0x04A56A move.w -$7f0a(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
               | (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x02u));   /* 0x04A56E add.w $2(a4), d0 */
    if ((rd8(m, 0x408000u - 0x7F0Au) & 1u) != 0u) {                    /* 0x04A572 btst.b #$0, -$7f0a(a5) ; 0x04A578 bne.b $4a582 */
        wr8(m, a4 + 0x72u, 0xC0u);                                     /* 0x04A582 move.b #$c0, $72(a4) */
    } else {
        wr8(m, a4 + 0x72u, 0x40u);                                     /* 0x04A57A move.b #$40, $72(a4) */
    }
    wr32(m, a4 + 0x04u, 0x0004A5B8u);                                  /* 0x04A588 move.l #$4a5b8, $4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x02u);           /* 0x04A590 move.w $2(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x000Fu); /* 0x04A594 andi.w #$f, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 2); /* 0x04A598 lsl.w #$2, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
               | (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x70u));   /* 0x04A59A add.w $70(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
               | rd16(m, 0x04A726u + (uint32_t)(uint16_t)r->d[0] * 2u); /* 0x04A59E move.w $186(pc,d0.w*2), d0 */
    if ((int16_t)r->d[0] < 0)                                          /* 0x04A5A4 bmi.b $4a5b8 */
        return s_4A5B8(m, r);
    wr32(m, a4 + 0x78u,
         rd32(m, 0x04A7A6u + (uint32_t)(int16_t)r->d[0] * 4u));         /* 0x04A5A6 move.l $1fe(pc,d0.w*4), $78(a4) */
    wr32(m, a4 + 0x04u, 0x0004A5D4u);                                  /* 0x04A5AE move.l #$4a5d4, $4(a4) */

    /* 0x04A5D4: distance to the offset target +0x78, then the 0x4A5E0 tail */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A5D4 move.l $8(a4), d0 */
    r->d[0] -= rd32(m, 0x408000u - 0x2968u);                           /* 0x04A5D8 sub.l -$2968(a5), d0 */
    r->d[0] -= rd32(m, a4 + 0x78u);                                    /* 0x04A5DC sub.l $78(a4), d0 */
    return s_4A5E0(m, r);                                              /* 0x04A5E0 */
}

/* ROM 0x04A5B8: aim the object at the target record A1 (0x03A8EA), store the
 * target X offset in +0x78 and continue at the 0x04A5E0 approach tail. */
static int s_4A5B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x04A5BEu);                                        /* 0x04A5B8 jsr $3a8ea.l */
    sub_3A8EA(m, r);
    r->d[0] = rd32(m, r->a[1] + 0x08u);                                /* 0x04A5BE move.l $8(a1), d0 */
    r->d[0] -= rd32(m, 0x408000u - 0x2968u);                           /* 0x04A5C2 sub.l -$2968(a5), d0 */
    wr32(m, a4 + 0x78u, r->d[0]);                                      /* 0x04A5C6 move.l d0, $78(a4) */
    r->d[0] = rd32(m, r->a[1] + 0x08u);                                /* 0x04A5CA move.l $8(a1), d0 */
    r->d[0] -= rd32(m, a4 + 0x08u);                                    /* 0x04A5CE sub.l $8(a4), d0 */
    return s_4A5E0(m, r);                                              /* 0x04A5D2 bra.b $4a5e0 */
}

/* ROM 0x03A8EA: seed D0/D1 from the object velocity +0x8/+0xC, select the
 * target record A1 from the A5-0x34EC / A5-0x33EC tables and keep the shorter
 * of the two candidate distances. */
static void sub_3A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x03A8EA movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x408000u - 0x34EEu);    /* 0x03A8F0 move.b -$34ee(a5), d4 */
    if ((uint8_t)r->d[4] == 0u)                                        /* 0x03A8F4 beq.b $3a92a */
        goto l_3A92A;
    if ((r->d[4] & 2u) == 0u)                                          /* 0x03A8F6 btst.b #$1, d4 ; 0x03A8FA beq.b $3a92a */
        goto l_3A92A;
    if ((r->d[4] & 1u) == 0u)                                          /* 0x03A8FC btst.b #$0, d4 ; 0x03A900 beq.b $3a930 */
        goto l_3A930;

    push_long(m, r, r->d[1]);                                          /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[2] = rd32(m, 0x408000u - 0x34E4u);                             /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[3] = rd32(m, 0x408000u - 0x34E0u);
    push_long(m, r, 0x03A912u);                                        /* 0x03A90C jsr $b7b6.l */
    Gl_00B7B6(m, r);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[1];             /* 0x03A912 move.w d1, d4 */
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, 0x408000u - 0x33E4u);                             /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[3] = rd32(m, 0x408000u - 0x33E0u);
    push_long(m, r, 0x03A924u);                                        /* 0x03A91E jsr $b7b6.l */
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= (uint16_t)r->d[4])                        /* 0x03A924 cmp.w d4, d1 ; 0x03A926 bls.b $3a930 */
        goto l_3A930;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[4];             /* 0x03A928 move.w d4, d1 */

l_3A92A:
    r->a[1] = 0x408000u - 0x34ECu;                                     /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                                     /* 0x03A92E rts */
    return;

l_3A930:
    r->a[1] = 0x408000u - 0x33ECu;                                     /* 0x03A930 lea.l -$33ec(a5), a1 */
    r->a[7] += 4u;                                                     /* 0x03A934 rts */
}

/* ROM 0x04B638: D0 = ((D1.w * sin[D0.b]) << 2 >> 16) sign-extended and
 * D1 = ((D3.w * cos[D0.b]) << 2 >> 16) sign-extended. */
static void sub_4B638(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d2b;
    uint16_t d3w;

    d2b = (uint8_t)r->d[0];
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;                           /* 0x04B638 move.b d0, d2 */
    d3w = (uint16_t)r->d[1];                                           /* 0x04B63A move.w d1, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

    push_long(m, r, 0x04B642u);                                        /* 0x04B63C jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu));      /* 0x04B642 muls.w d0, d1 */
    r->d[1] = r->d[1] << 2;                                            /* 0x04B644 asl.l #$2, d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                       /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1];                     /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d2b;                           /* 0x04B64A move.b d2, d0 */
    push_long(m, r, 0x04B652u);                                        /* 0x04B64C jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)d3w);                     /* 0x04B652 muls.w d3, d0 */
    r->d[0] = r->d[0] << 2;                                            /* 0x04B654 asl.l #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x04B658 ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x04B65A rts */
}

/* ROM 0x04A5E0: approach tail of the 0x4A5xx states: hold the distance, then
 * either steer/accelerate with 0x00AFA4/0x03A982/0x04B638 or hand over to
 * the 0x04A66C state. */
static int s_4A5E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if ((int32_t)r->d[0] < 0)                                          /* 0x04A5E0 bpl.b $4a5e4 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                       /* 0x04A5E2 neg.l d0 */
    if ((int16_t)rd16(m, a4 + 0x60u) >= 0) {                           /* 0x04A5E4 tst.w $60(a4) ; 0x04A5E8 bmi.b $4a5f0 */
        w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);                      /* 0x04A5EA subq.w #$1, $60(a4) */
        wr16(m, a4 + 0x60u, w);
        if ((w & 0x8000u) == 0u)                                       /* 0x04A5EE bpl.b $4a5f8 */
            goto l_4A5F8;
    }
    if (r->d[0] <= 0x00001400u)                                        /* 0x04A5F0 cmpi.l #$1400, d0 ; 0x04A5F6 bls.b $4a65e */
        goto l_4A65E;

l_4A5F8:
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A5F8 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x78u);                                     /* 0x04A5FE movem.l $78(a4), d2-d3 */
    r->d[3] = rd32(m, a4 + 0x7Cu);
    r->d[2] += rd32(m, 0x408000u - 0x2968u);                           /* 0x04A604 add.l -$2968(a5), d2 */
    push_long(m, r, 0x04A60Eu);                                        /* 0x04A608 jsr $afa4.l */
    Gl_00AFA4(m, r);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x04A60E move.b d0, d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0180u;                       /* 0x04A610 move.w #$180, d1 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0340u;                       /* 0x04A614 move.w #$340, d4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
               | (uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x72u));     /* 0x04A618 sub.b $72(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x18u); /* 0x04A61C addi.b #$18, d0 */
    if ((uint8_t)r->d[0] > 0x30u) {                                    /* 0x04A620 cmpi.b #$30, d0 ; 0x04A624 bls.b $4a62e */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0600u;                   /* 0x04A626 move.w #$600, d1 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0240u;                   /* 0x04A62A move.w #$240, d4 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x72u);           /* 0x04A62E move.w $72(a4), d0 */
    push_long(m, r, 0x04A638u);                                        /* 0x04A632 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x72u, (uint16_t)r->d[0]);                            /* 0x04A638 move.w d0, $72(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 8); /* 0x04A63C lsr.w #$8, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[4];             /* 0x04A63E move.w d4, d1 */
    push_long(m, r, 0x04A646u);                                        /* 0x04A640 jsr $4b638.l */
    sub_4B638(m, r);
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x04A646 sub.l $18(a4), d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                                    /* 0x04A64A sub.l $1c(a4), d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x04A64E asr.l #$4, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x04A650 asr.l #$4, d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x04A652 add.l d0, $18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                /* 0x04A656 add.l d1, $1c(a4) */
    return s_4A714(m, r);                                              /* 0x04A65A bra.w $4a714 */

l_4A65E:
    wr32(m, a4 + 0x04u, 0x0004A66Cu);                                  /* 0x04A65E move.l #$4a66c, $4(a4) */
    wr16(m, a4 + 0x60u, 0x000Fu);                                      /* 0x04A666 move.w #$f, $60(a4) */

    /* 0x04A66C: the 0x04A66C state body */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);                          /* 0x04A66C subq.w #$1, $60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) != 0u)                                           /* 0x04A670 bmi.w $4a7ba */
        return s_4A7BA(m, r);
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A674 movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);                       /* 0x04A67A asr.l #$3, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x04A67C asr.l #$4, d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]);                /* 0x04A67E sub.l d0, $18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[1]);                /* 0x04A682 sub.l d1, $1c(a4) */
    return s_4A714(m, r);                                              /* 0x04A686 bra.w $4a714 */
}

/* ROM 0x04A714: move the object by its velocity and run the sprite tail. */
static int s_4A714(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A714 movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x04A71A add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);                /* 0x04A71E add.l d1, $c(a4) */
    return s_4A8D4(m, r);                                              /* 0x04A722 bra.w $4a8d4 */
}

/* ROM 0x04A6C6: final approach of the 0x4A5xx object: turn +0x72 toward
 * +0x74 (0x03A982), scale the turn by 0x04B638 and blend it into the
 * velocity +0x18/+0x1C (>>5). */
static int s_4A6C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x72u);           /* 0x04A6C6 move.w $72(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0800u;                       /* 0x04A6CA move.w #$800, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x74u);            /* 0x04A6CE move.b $74(a4), d2 */
    push_long(m, r, 0x04A6D8u);                                        /* 0x04A6D2 jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x72u, (uint16_t)r->d[0]);                            /* 0x04A6D8 move.w d0, $72(a4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0180u;                       /* 0x04A6DC move.w #$180, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x74u);            /* 0x04A6E0 move.b $74(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
               | (uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x72u));     /* 0x04A6E4 sub.b $72(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 2u); /* 0x04A6E8 addi.b #$2, d0 */
    if ((uint8_t)r->d[0] <= 0x04u)                                     /* 0x04A6EC cmpi.b #$4, d0 ; 0x04A6F0 bhi.b $4a6f6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0600u;                   /* 0x04A6F2 move.w #$600, d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x72u);            /* 0x04A6F6 move.b $72(a4), d0 */
    push_long(m, r, 0x04A700u);                                        /* 0x04A6FA jsr $4b638.l */
    sub_4B638(m, r);
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x04A700 sub.l $18(a4), d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                                    /* 0x04A704 sub.l $1c(a4), d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                       /* 0x04A708 asr.l #$5, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                       /* 0x04A70A asr.l #$5, d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x04A70C add.l d0, $18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                /* 0x04A710 add.l d1, $1c(a4) */
    return s_4A714(m, r);                                              /* 0x04A714 */
}

/* ROM 0x04A68A: repeated-phase entry of 0x04A550: switch to the 0x04A6C6
 * approach state with the target X offset +0x78 taken from the random word
 * A5-0x7F0A, the aim +0x74 from 0x00AFA4 and the turn rate +0x72 = 0x40. */
static int s_4A68A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x04u, 0x0004A6C6u);                                  /* 0x04A68A move.l #$4a6c6, $4(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A692 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0u;                                                      /* 0x04A698 moveq #$0, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, 0x408000u - 0x7F0Au);   /* 0x04A69A move.w -$7f0a(a5), d2 */
    r->d[2] = r->d[2] >> 6;                                            /* 0x04A69E lsr.l #$6, d2 */
    r->d[3] = r->d[0];                                                 /* 0x04A6A0 move.l d0, d3 */
    r->d[3] -= rd32(m, 0x408000u - 0x2968u);                           /* 0x04A6A2 sub.l -$2968(a5), d3 */
    if ((int32_t)r->d[3] < 0)                                          /* 0x04A6A6 bpl.b $4a6aa */
        r->d[2] = (uint32_t)(-(int32_t)r->d[2]);                       /* 0x04A6A8 neg.l d2 */
    r->d[2] += r->d[3];                                                /* 0x04A6AA add.l d3, d2 */
    wr32(m, a4 + 0x78u, r->d[2]);                                      /* 0x04A6AC move.l d2, $78(a4) */
    r->d[3] = 0xFFFF4000u;                                             /* 0x04A6B0 move.l #$ffff4000, d3 */
    push_long(m, r, 0x04A6BCu);                                        /* 0x04A6B6 jsr $afa4.l */
    Gl_00AFA4(m, r);
    wr8(m, a4 + 0x74u, (uint8_t)r->d[0]);                              /* 0x04A6BC move.b d0, $74(a4) */
    wr8(m, a4 + 0x72u, 0x40u);                                         /* 0x04A6C0 move.b #$40, $72(a4) */
    return s_4A6C6(m, r);                                              /* 0x04A6C6 */
}

/* ROM 0x049E88: sprite-script tick of the record at A3 (entry from 0x049E7C
 * with D7 = 0): advance the script byte +1, index the 0x49F26 table, and hand
 * the (A0,D3,D5) tuple to 0x02D184 (script 0) or 0x02DD84. */
static int sub_49E88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t w;

    if ((int8_t)rd8(m, a3 + 1u) < 0) {                                 /* 0x049E88 tst.b $1(a3) ; 0x049E8C bmi.b $49e86 */
        r->a[7] += 4u;                                                 /* 0x049E86 rts */
        return 0;
    }
    if (rd8(m, 0x408000u - 0x34EFu) == 0u) {                           /* 0x049E8E tst.b -$34ef(a5) ; 0x049E92 beq.b $49e80 */
        wr16(m, a3 + 1u, 0xFFFFu);                                     /* 0x049E80 move.w #$ffff, $1(a3) */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, 0x408000u - 0x5CE4u) != 0u) {                           /* 0x049E94 tst.b -$5ce4(a5) ; 0x049E98 bne.b $49e80 */
        wr16(m, a3 + 1u, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }
    w = (uint16_t)(rd8(m, a3 + 1u) - 1u);                              /* 0x049E9A subq.b #$1, $1(a3) */
    wr8(m, a3 + 1u, (uint8_t)w);
    if ((w & 0x80u) != 0u) {                                           /* 0x049E9E bmi.b $49e86 */
        r->a[7] += 4u;
        return 0;
    }

    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Cu;                       /* 0x049EA0 moveq #$c, d3 */
    r->d[5] = 0u;                                                      /* 0x049EA2 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 1u);               /* 0x049EA4 move.b $1(a3), d5 */
    if ((uint16_t)r->d[5] > 0x0011u) {                                 /* 0x049EA8 cmpi.w #$11, d5 ; 0x049EAC bls.b $49eb6 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(r->d[5] & 1u);  /* 0x049EAE andi.w #$1, d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + 0x12u); /* 0x049EB2 addi.w #$12, d5 */
    }
    r->d[5] = (r->d[5] & 0xFFFF0000u)
               | rd16(m, 0x049F26u + (uint32_t)(uint16_t)r->d[5] * 2u); /* 0x049EB6 move.w $6e(pc,d5.w*2), d5 */
    r->a[0] = rd32(m, 0x049F1Au + (uint32_t)(uint16_t)r->d[7] * 4u);   /* 0x049EBC movea.l $5c(pc,d7.w*4), a0 */
    w = (uint16_t)(rd16(m, a3 + 2u) + 1u);                             /* 0x049EC2 addq.w #$1, $2(a3) */
    wr16(m, a3 + 2u, w);
    if (w >= 0x000Au)                                                  /* 0x049EC6 cmpi.w #$a, $2(a3) ; 0x049ECC bcs.b $49ed2 */
        wr16(m, a3 + 2u, 0u);                                          /* 0x049ECE clr.w $2(a3) */

    if (rd8(m, a3) != 0u) {                                            /* 0x049ED2 tst.b (a3) ; 0x049ED4 bne.b $49ef8 */
        push_long(m, r, r->d[1]);                                      /* 0x049EF8 movem.l d0-d1, -(a7) */
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x049F02u);                                    /* 0x049EFC jsr $2dd84.l */
        Gl_02DD84(m, r);
        r->d[0] = rd32(m, r->a[7]);                                    /* 0x049F02 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Cu;                   /* 0x049F06 moveq #$c, d3 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 2u);          /* 0x049F08 move.w $2(a3), d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] >> 1); /* 0x049F0C lsr.w #$1, d5 */
        r->a[0] = 0x000C0BF6u;                                         /* 0x049F0E lea.l $c0bf6.l, a0 */
        return Gl_02DD84(m, r);                                        /* 0x049F14 jmp $2dd84.l */
    }
    push_long(m, r, r->d[1]);                                          /* 0x049ED6 movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x049EE0u);                                        /* 0x049EDA jsr $2d184.l */
    Gl_02D184(m, r);
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x049EE0 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Cu;                       /* 0x049EE4 moveq #$c, d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 2u);              /* 0x049EE6 move.w $2(a3), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] >> 1); /* 0x049EEA lsr.w #$1, d5 */
    r->a[0] = 0x000C0BF6u;                                             /* 0x049EEC lea.l $c0bf6.l, a0 */
    return Gl_02D184(m, r);                                            /* 0x049EF2 jmp $2d184.l */
}

/* ROM 0x04A7E4: hold state of the 0x4A5xx object: index the script record at
 * A4+0xB0 (0x049E7C/0x049E88) while the timer runs, or try the record queue
 * 0x049AC0 and drop back to the 0x04A68A approach state. */
static int s_4A7E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);                  /* 0x04A7E4 subq.w #$1, $60(a4) */

    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) == 0u) {                                         /* 0x04A7E8 bmi.b $4a81c */
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x04A7EA movem.l $8(a4), d0-d1 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[0] += 0xFFFFF800u;                                        /* 0x04A7F0 addi.l #$fffff800, d0 */
        r->d[1] += 0xFFFFDC00u;                                        /* 0x04A7F6 addi.l #$ffffdc00, d1 */
        r->a[3] = a4 + 0xB0u;                                          /* 0x04A7FC lea.l $b0(a4), a3 */
        r->d[7] = 0u;                                                  /* 0x049E7C moveq #$0, d7 */
        push_long(m, r, 0x04A806u);                                    /* 0x04A800 jsr $49e7c.l */
        (void)sub_49E88(m, r);
        r->d[0] = rd32(m, a4 + 0x18u);                                 /* 0x04A806 movem.l $18(a4), d0-d1 */
        r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);                   /* 0x04A80C asr.l #$5, d0 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                   /* 0x04A80E asr.l #$5, d1 */
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - r->d[0]);            /* 0x04A810 sub.l d0, $18(a4) */
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - r->d[1]);            /* 0x04A814 sub.l d1, $1c(a4) */
        return s_4A714(m, r);                                          /* 0x04A818 bra.w $4a8c6 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A81C movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[0] += 0xFFFFF800u;                                            /* 0x04A822 addi.l #$fffff800, d0 */
    r->d[1] += 0xFFFFDC00u;                                            /* 0x04A828 addi.l #$ffffdc00, d1 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | 0xC0u;                         /* 0x04A82E move.b #$c0, d5 */
    r->a[0] = a4 + 0x08u;                                              /* 0x04A832 lea.l $8(a4), a0 */
    push_long(m, r, 0x04A83Cu);                                        /* 0x04A836 jsr $49ac0.l */
    {
        int rc = Gl_049AC0(m, r);

        if (rc < 0)
            return -1;                          /* 0x049AC0 hit the untranslated sound driver */
    }
    if (r->d[0] == 0u)                                                 /* 0x04A83C beq.w $4a68a (D0 = 0, queue full) */
        return s_4A68A(m, r);
    wr32(m, a4 + 0x04u, 0x0004A85Au);                                  /* 0x04A840 move.l #$4a85a, $4(a4) */
    wr32(m, a4 + 0x18u, 0u);                                           /* 0x04A848 clr.l $18(a4) */
    wr32(m, a4 + 0x1Cu, 0x00000680u);                                  /* 0x04A84C move.l #$680, $1c(a4) */
    wr8(m, a4 + 0x77u, 0xFFu);                                         /* 0x04A854 st.b $77(a4) */
    return s_4A714(m, r);                                              /* 0x04A858 bra.b $4a8c6 */
}

/* ROM 0x04A7BA: release state of the 0x4A5xx object: reload the timer +0x60
 * from the random word A5-0x7F0A, arm the script record A4+0xB0 and continue
 * in the 0x04A7E4 hold state. */
static int s_4A7BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x04u, 0x0004A7E4u);                                  /* 0x04A7BA move.l #$4a7e4, $4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x408000u - 0x5CF0u);   /* 0x04A7C2 move.w -$5cf0(a5), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]); /* 0x04A7C6 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0x18u); /* 0x04A7C8 addi.w #$18, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, 0x408000u - 0x7F0Au);   /* 0x04A7CC move.w -$7f0a(a5), d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(r->d[1] & 7u);       /* 0x04A7D0 andi.w #$7, d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
               | (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]);     /* 0x04A7D4 add.w d1, d0 */
    wr16(m, a4 + 0x60u, (uint16_t)r->d[0]);                            /* 0x04A7D6 move.w d0, $60(a4) */
    r->a[3] = a4 + 0xB0u;                                              /* 0x04A7DA lea.l $b0(a4), a3 */
    push_long(m, r, 0x04A7E4u);                                        /* 0x04A7DE jsr $49e5c.l */
    wr8(m, r->a[3], 0u);                                               /* 0x049E5C sf.b (a3) */
    wr8(m, r->a[3] + 1u, (uint8_t)r->d[0]);                            /* 0x049E5E move.b d0, $1(a3) */
    wr16(m, r->a[3] + 2u, 0u);                                         /* 0x049E62 clr.w $2(a3) */
    r->a[7] += 4u;                                                     /* 0x049E66 rts */
    return s_4A7E4(m, r);
}

/* ROM 0x04A8D4: shared sprite tail of the 0x4A5xx states: steer the target
 * vector +0x80/+0x84 toward the object, scale it by 0x00A6EA/0x04B638, then
 * the collision tallies (0x025632, 0x030798) and the two sprite records. */
static int s_4A8D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0u;                                                      /* 0x04A8D4 moveq #$0, d0 */
    r->d[1] = 0u;                                                      /* 0x04A8D6 moveq #$0, d1 */
    r->d[2] = rd32(m, a4 + 0x80u);                                     /* 0x04A8D8 move.l $80(a4), d2 */
    r->d[2] -= rd32(m, a4 + 0x08u);                                    /* 0x04A8DC sub.l $8(a4), d2 */
    r->d[3] = rd32(m, a4 + 0x84u);                                     /* 0x04A8E0 move.l $84(a4), d3 */
    r->d[3] -= rd32(m, a4 + 0x0Cu);                                    /* 0x04A8E4 sub.l $c(a4), d3 */
    push_long(m, r, 0x04A8EEu);                                        /* 0x04A8E8 jsr $a6ea.l */
    Gl_00A6EA(m, r);
    if ((uint16_t)r->d[1] <= 0x0100u)                                  /* 0x04A8EE cmpi.w #$100, d1 ; 0x04A8F2 bls.b $4a944 */
        goto l_4A944;

    if (rd8(m, a4 + 0x77u) != 0u) {                                    /* 0x04A8F4 tst.b $77(a4) ; 0x04A8F8 beq.b $4a902 */
        if ((uint16_t)r->d[1] >= 0x0700u)                              /* 0x04A8FA cmpi.w #$700, d1 ; 0x04A8FE bcc.b $4a924 */
            goto l_4A924;
        goto l_4A908;                                                  /* 0x04A900 bra.b $4a908 */
    }
    if ((uint16_t)r->d[1] >= 0x0500u)                                  /* 0x04A902 cmpi.w #$500, d1 ; 0x04A906 bcc.b $4a92a */
        goto l_4A92A;

l_4A908:
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] >> 2); /* 0x04A908 lsr.w #$2, d1 */
    if ((uint16_t)r->d[1] < 0x0080u)                                   /* 0x04A90A cmpi.w #$80, d1 ; 0x04A90E bcc.b $4a914 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0080u;                   /* 0x04A910 move.w #$80, d1 */
    push_long(m, r, 0x04A91Au);                                        /* 0x04A914 jsr $4b638.l */
    sub_4B638(m, r);
    wr32(m, a4 + 0x80u, rd32(m, a4 + 0x80u) - r->d[0]);                /* 0x04A91A sub.l d0, $80(a4) */
    wr32(m, a4 + 0x84u, rd32(m, a4 + 0x84u) - r->d[1]);                /* 0x04A91E sub.l d1, $84(a4) */
    return s_4A950(m, r);                                              /* 0x04A922 bra.b $4a950 */

l_4A924:
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0600u;                       /* 0x04A924 move.w #$600, d1 */
    goto l_4A92E;                                                      /* 0x04A928 bra.b $4a92e */

l_4A92A:
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0400u;                       /* 0x04A92A move.w #$400, d1 */

l_4A92E:
    push_long(m, r, 0x04A934u);                                        /* 0x04A92E jsr $4b638.l */
    sub_4B638(m, r);
    r->d[0] += rd32(m, a4 + 0x08u);                                    /* 0x04A934 add.l $8(a4), d0 */
    r->d[1] += rd32(m, a4 + 0x0Cu);                                    /* 0x04A938 add.l $c(a4), d1 */
    wr32(m, a4 + 0x80u, r->d[0]);                                      /* 0x04A93C movem.l d0-d1, $80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);
    return s_4A950(m, r);                                              /* 0x04A942 bra.b $4a950 */

l_4A944:
    wr32(m, a4 + 0x80u, rd32(m, a4 + 0x08u));                          /* 0x04A944 move.l $8(a4), $80(a4) */
    wr32(m, a4 + 0x84u, rd32(m, a4 + 0x0Cu));                          /* 0x04A94A move.l $c(a4), $84(a4) */
    return s_4A950(m, r);                                              /* 0x04A950 */
}

/* ROM 0x04A950: collision tail of the 0x4A5xx objects: energy from 0x025632
 * and 0x030798, then the two sprite records (0x02B310, 0x02DB44 / 0x029BD8)
 * and the on-screen test 0x04AA0E. */
static int s_4A950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x04A956u);                                        /* 0x04A950 jsr $25632.l */
    Gl_025632(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1];             /* 0x04A956 move.w d1, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                     /* 0x04A958 beq.b $4a972 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x3FFFu); /* 0x04A95A andi.w #$3fff, d0 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);       /* 0x04A95E sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                     /* 0x04A962 bmi.w $4aa26 */
            /* 0x04AA26: move.l #$300, d0 ; jsr $1f24 ; jsr $30880 (not
             * translated) */
            r->d[0] = 0x00000300u;
            push_long(m, r, 0x04AA32u);
            Gl_001F24(m, r);
            return -1;                        /* 0x04AA32 jsr $30880 not translated */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                          /* 0x04A966 tst.w $3a(a4) ; 0x04A96A bpl.b $4a972 */
            wr16(m, a4 + 0x3Au, 1u);                                   /* 0x04A96C move.w #$1, $3a(a4) */
    }

    push_long(m, r, 0x04A978u);                                        /* 0x04A972 jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                                     /* 0x04A978 beq.w $4a990 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);       /* 0x04A97C sub.w d1, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                     /* 0x04A980 bmi.w $4aa3e */
            /* 0x04AA3E: move.l #$300, d0 ; jsr $308b8 (not translated) */
            r->d[0] = 0x00000300u;
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                          /* 0x04A984 tst.w $3a(a4) ; 0x04A988 bpl.b $4a990 */
            wr16(m, a4 + 0x3Au, 1u);                                   /* 0x04A98A move.w #$1, $3a(a4) */
    }

    return s_4A990(m, r);                                              /* 0x04A990 falls into the sprite tail */
}

/* ROM 0x04A990: sprite records of the 0x4A5xx objects: the first one at
 * 0xC1078 (0x02B310), the projected position via 0x02DB44, the second record
 * at 0xC10D8 (0x029BD8 / 0x02DB44) and the on-screen test 0x04AA0E. */
static int s_4A990(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[5] = 0u;                                                      /* 0x04A990 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x04A992 move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x04A996 addi.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] >> 4); /* 0x04A99A lsr.w #$4, d5 */
    r->a[0] = 0x000C1078u;                                             /* 0x04A99C lea.l $c1078.l, a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A9A2 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x04A9A8 move.w $46(a4), d3 */
    push_long(m, r, 0x04A9B2u);                                        /* 0x04A9AC jsr $2b310.l */
    Gl_02B310(m, r);

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);           /* 0x04A9B2 move.w $46(a4), d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                           /* 0x04A9B6 tst.w $3a(a4) ; 0x04A9BA bmi.b $4a9c4 */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);                      /* 0x04A9BC subq.w #$1, $3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u)                                       /* 0x04A9C0 bmi.b $4a9c4 */
            r->d[3] = 2u;                                              /* 0x04A9C2 moveq #$2, d3 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A9C4 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x04A9D0u);                                        /* 0x04A9CA jsr $2db44.l */
    Gl_02DB44(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x04A9D0 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    r->a[0] = 0x000C10D8u;                                             /* 0x04A9D6 lea.l $c10d8.l, a0 */
    r->d[0] = rd32(m, a4 + 0x80u);                                     /* 0x04A9DC movem.l $80(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[2] = rd32(m, a4 + 0x88u);
    if (r->d[2] == 0u) {                                               /* 0x04A9E2 tst.l d2 ; 0x04A9E4 bne.b $4a9ee */
        push_long(m, r, 0x04A9ECu);                                    /* 0x04A9E6 jsr $2db44.l */
        Gl_02DB44(m, r);
    } else {
        push_long(m, r, 0x04A9F4u);                                    /* 0x04A9EE jsr $29bd8.l */
        Gl_029BD8(m, r);
    }

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);         /* 0x04A9F4 movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    {   uint16_t t;

        t = (uint16_t)((uint16_t)r->d[0] + 0x0120u);                   /* 0x04A9FA addi.w #$120, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
        if (t > 0x0240u) {                                             /* 0x04A9FE cmpi.w #$240, d0 ; 0x04AA02 bhi.b $4aa0e */
            r->d[0] = 0x00000100u;            /* 0x04AA0E jsr $30880 (not translated) */
            return -1;
        }
        t = (uint16_t)((uint16_t)r->d[1] + 0x0110u);                   /* 0x04AA04 addi.w #$110, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | t;
        if (t > 0x0220u) {                                             /* 0x04AA08 cmpi.w #$220, d1 ; 0x04AA0C bls.b $4aa18 */
            r->d[0] = 0x00000100u;            /* 0x04AA0E jsr $30880 (not translated) */
            return -1;
        }
    }

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                            /* 0x04AA18 tst.w $36(a4) ; 0x04AA1C bmi.b $4aa24 */
        r->a[7] += 4u;                                                 /* 0x04AA24 rts */
        return 0;
    }
    return Gl_030738(m, r);                                            /* 0x04AA1E jmp $30738.l */
}


/* divs.w: 32-bit dividend / 16-bit divisor -> quotient in the low word, remainder
 * in the high word; the register is unchanged on overflow or by zero. */
static uint32_t divs_w32(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1))
        return dividend;
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return dividend;
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02A12C: perspective-divide D0 and (D1 - A5-0x4100) by the scale
 * A5-0x40FC and look the palette class D4 up in 0x2EE74 + scale. */
static void sub_2A12C(const f3mem_t *m, f3regs_t *r)
{
    int16_t d2 = (int16_t)rd16(m, 0x408000u - 0x40FCu);                /* 0x02A12C move.w -$40fc(a5), d2 */

    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2;
    r->d[0] = divs_w32(r->d[0], d2);                                   /* 0x02A130 divs.w d2, d0 */
    r->d[1] -= rd32(m, 0x408000u - 0x4100u);                           /* 0x02A132 sub.l -$4100(a5), d1 */
    r->d[1] = divs_w32(r->d[1], d2);                                   /* 0x02A136 divs.w d2, d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u)
               | rd8(m, 0x0002EE74u + (uint32_t)(int32_t)d2);          /* 0x02A138 move.b $4d3a(a16,d2.w), d4 */
    r->a[7] += 4u;                                                     /* 0x02A13E rts */
}

/* ROM 0x04A33A: common tail of the 0x4A0xx states: collision tally (0x030798),
 * energy +0x36, the two sprites around 0xC1078/0xC10D8, the hit test 0x03058A
 * and the "hit" byte +0x76. */
static int tail_4A33A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x04A340u);                                        /* 0x04A33A jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {                                     /* 0x04A340 beq.b $4a356 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);       /* 0x04A342 sub.w d1, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {                                     /* 0x04A346 bmi.w $4a46a */
            /* 0x04A46A: death tail (0x0308B8 / 0x0B562A / 0x03A606 not
             * translated) */
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                          /* 0x04A34A tst.w $3a(a4) ; 0x04A34E bpl.b $4a356 */
            wr16(m, a4 + 0x3Au, 1u);                                   /* 0x04A350 move.w #$1, $3a(a4) */
    }

    r->d[5] = 0u;                                                      /* 0x04A356 moveq #$0, d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u);            /* 0x04A358 move.b $38(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[5] + 8u); /* 0x04A35C addi.b #$8, d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
               | (uint16_t)((uint16_t)r->d[5] >> 4);                   /* 0x04A360 lsr.w #$4, d5 */
    r->a[0] = 0x000C1078u;                                             /* 0x04A362 lea.l $c1078.l, a0 */

    if (rd32(m, a4 + 0x10u) != 0x00008000u) {                          /* 0x04A368 cmpi.l #$8000, $10(a4) ; 0x04A370 beq.b $4a382 */
        r->d[0] = rd32(m, a4 + 0x08u);                                 /* 0x04A372 movem.l $8(a4), d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x002Cu;                   /* 0x04A378 move.w #$2c, d3 */
        push_long(m, r, 0x04A382u);                                    /* 0x04A37C jsr $2b310.l */
        Gl_02B310(m, r);
    }

    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x002Cu;                       /* 0x04A382 move.w #$2c, d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                           /* 0x04A386 tst.w $3a(a4) ; 0x04A38A bmi.b $4a394 */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);                      /* 0x04A38C subq.w #$1, $3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u)                                       /* 0x04A390 bmi.b $4a394 */
            r->d[3] = 2u;                                              /* 0x04A392 moveq #$2, d3 */
    }

    if (rd32(m, a4 + 0x10u) == 0x00008000u)                            /* 0x04A394 cmpi.l #$8000, $10(a4) ; 0x04A39C beq.b $4a3ce */
        goto l_4A3CE;

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A39E movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x04A3AAu);                                        /* 0x04A3A4 jsr $29bd8.l */
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x04A3AA movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                              /* 0x04A3B0 move.b d4, $44(a4) */

    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A3B4 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[2] += 0x00000100u;                                            /* 0x04A3BA addi.l #$100, d2 */
    r->a[0] = 0x000C10D8u;                                             /* 0x04A3C0 lea.l $c10d8.l, a0 */
    push_long(m, r, 0x04A3CCu);                                        /* 0x04A3C6 jsr $29bd8.l */
    Gl_029BD8(m, r);
    goto l_4A438;                                                      /* 0x04A3CC bra.b $4a438 */

l_4A3CE:
    /* 0x04A3CE: alternate projection from the world Y +0x14 (0x02A12C). */
    r->d[0] = rd32(m, a4 + 0x14u);                                     /* 0x04A3CE move.l $14(a4), d0 */
    r->d[0] -= rd32(m, 0x408000u - 0x2964u);                           /* 0x04A3D2 sub.l -$2964(a5), d0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                                      /* 0x04A3D6 move.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                                     /* 0x04A3DA move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                                     /* 0x04A3DE move.l $14(a4), d1 */
    push_long(m, r, 0x04A3E8u);                                        /* 0x04A3E2 jsr $2a12c.l */
    sub_2A12C(m, r);
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);                            /* 0x04A3E8 movem.w d0-d1, $48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                              /* 0x04A3EE move.b d4, $44(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);         /* 0x04A3F2 movem.w $48(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);            /* 0x04A3F8 move.b $44(a4), d4 */
    push_long(m, r, 0x04A402u);                                        /* 0x04A3FC jsr $2aa14.l */
    Gl_02AA14(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                            /* 0x04A402 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);         /* 0x04A408 movem.w $48(a4), d0-d2 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Cu);
    r->a[0] = 0x000C10D8u;                                             /* 0x04A40E lea.l $c10d8.l, a0 */
    push_long(m, r, 0x04A41Au);                                        /* 0x04A414 jsr $2aa14.l */
    Gl_02AA14(m, r);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u);         /* 0x04A41A movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    {   uint16_t t;

        t = (uint16_t)((uint16_t)r->d[0] + 0x0110u);                   /* 0x04A420 addi.w #$110, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
        if (t > 0x0220u)                                               /* 0x04A424 cmpi.w #$220, d0 ; 0x04A428 bhi.w $4aa0e */
            return -1;                            /* 0x04AA0E not translated */
        t = (uint16_t)((uint16_t)r->d[1] + 0x00E0u);                   /* 0x04A42C addi.w #$e0, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | t;
        if (t > 0x01C0u)                                               /* 0x04A430 cmpi.w #$1c0, d1 ; 0x04A434 bhi.w $4aa0e */
            return -1;                            /* 0x04AA0E not translated */
    }

l_4A438:
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                            /* 0x04A438 tst.w $36(a4) ; 0x04A43C bmi.b $4a468 */
        r->a[7] += 4u;                                                 /* 0x04A468 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u) {                                   /* 0x04A43E tst.l $10(a4) ; 0x04A442 bne.b $4a44a */
        return Gl_030738(m, r);                                        /* 0x04A444 jmp $30738.l */
    }
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u);            /* 0x04A44A move.b $44(a4), d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 5u;                            /* 0x04A44E move.w #$5, d2 */
    push_long(m, r, 0x04A458u);                                        /* 0x04A452 jsr $3058a.l */
    Gl_03058A(m, r);
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0x0F000F00u;                       /* 0x04A458..0x04A45C andi.l #$f000f00, d0 */
    if (r->d[0] != 0u)                                                 /* 0x04A462 beq.b $4a468 */
        wr8(m, a4 + 0x76u, 0xFFu);                                     /* 0x04A464 st.b $76(a4) */
    r->a[7] += 4u;                                                     /* 0x04A468 rts */
    return 0;
}

/* ROM 0x04A2CE: velocity integration, position update and the vertical speed
 * +0x10 (clamped to 0x80..0x2C0), then the 0x04A33A tail. */
static int s_4A2CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x72u);            /* 0x04A2CE move.b $72(a4), d0 */
    push_long(m, r, 0x04A2D8u);                                        /* 0x04A2D2 jsr $4b638.l */
    sub_4B638(m, r);

    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x04A2D8 sub.l $18(a4), d0 */
    r->d[1] -= rd32(m, a4 + 0x1Cu);                                    /* 0x04A2DC sub.l $1c(a4), d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x04A2E0 asr.l #$4, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                       /* 0x04A2E2 asr.l #$4, d1 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x04A2E4 add.l d0, $18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);                /* 0x04A2E8 add.l d1, $1c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A2EC movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x04A2F2 add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);                /* 0x04A2F6 add.l d1, $c(a4) */

    r->d[0] = rd32(m, a4 + 0x10u);                                     /* 0x04A2FA move.l $10(a4), d0 */
    if (r->d[0] == 0u)                                                 /* 0x04A2FE beq.w $4a8d4 */
        return s_4A8D4(m, r);

    r->d[2] = r->d[2] >> 5;                                            /* 0x04A302 lsr.l #$5, d2 */
    if (r->d[0] > 0x000002C0u) {                                       /* 0x04A304 cmpi.l #$2c0, d0 ; 0x04A30A bls.b $4a314 */
        r->d[0] = 0x000002C0u;                                         /* 0x04A30C move.l #$2c0, d0 */
    } else if (r->d[0] < 0x00000080u) {                                /* 0x04A314 cmpi.l #$80, d0 ; 0x04A31A bcc.b $4a322 */
        r->d[0] = 0x00000080u;                                         /* 0x04A31C move.l #$80, d0 */
    }
    r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                           /* 0x04A322 neg.l d0 */
    wr32(m, a4 + 0x20u, r->d[0]);                                      /* 0x04A324 move.l d0, $20(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);                /* 0x04A328 add.l d0, $10(a4) */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0)                             /* 0x04A32C bpl.b $4a33a */
        return tail_4A33A(m, r);

    wr32(m, a4 + 0x10u, 0u);                                           /* 0x04A32E clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                                           /* 0x04A332 clr.l $20(a4) */
    return s_4A8D4(m, r);                                              /* 0x04A336 bra.w $4a8d4 */
}


int Gl_04A27E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xC0u;                         /* 0x04A27E move.b #$c0, d2 */
    if ((uint8_t)r->d[2] != rd8(m, a4 + 0x38u)) {                      /* 0x04A282 cmp.b $38(a4), d2 ; 0x04A286 beq.b $4a2a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x38u);       /* 0x04A288 move.w $38(a4), d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0300u;                   /* 0x04A28C move.w #$300, d1 */
        push_long(m, r, 0x04A296u);                                    /* 0x04A290 jsr $3a982.l */
        Gl_03A982(m, r);
        wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                        /* 0x04A296 move.w d0, $38(a4) */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x01C0u;                   /* 0x04A29A move.w #$1c0, d1 */
        return s_4A2CE(m, r);                                          /* 0x04A29E bra.b $4a2ce */
    }

    wr32(m, a4 + 0x04u, 0x0004A2B8u);                                  /* 0x04A2A0 move.l #$4a2b8, $4(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x04A2A8 movem.l $18(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);                       /* 0x04A2AE asr.l #$1, d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);                       /* 0x04A2B0 asr.l #$1, d1 */
    wr32(m, a4 + 0x18u, r->d[0]);                                      /* 0x04A2B2 movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x1Cu, r->d[1]);

    r->d[0] = rd32(m, a4 + 0x7Cu);                                     /* 0x04A2B8 move.l $7c(a4), d0 */
    r->d[0] += 0x00000800u;                                            /* 0x04A2BC addi.l #$800, d0 */
    if ((int32_t)r->d[0] <= (int32_t)rd32(m, a4 + 0x0Cu))              /* 0x04A2C2 cmp.l $c(a4), d0 ; 0x04A2C6 ble.w $4a54a */
        return -1;                                /* 0x04A54A not translated */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0400u;                       /* 0x04A2CA move.w #$400, d1 */
    return s_4A2CE(m, r);                                              /* 0x04A2CE */
}
