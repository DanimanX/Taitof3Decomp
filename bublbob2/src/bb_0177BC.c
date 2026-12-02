/* ROM 0x0177BC: respawn player A6 and reset per-player state. */
#include "bb_auto.h"

/* ROM 0x019714: if the count of live enemies in a nonzero mode or with action +0x58 = 1 is != 1, clear
 * bit 4 of +1 and long +0x40 on all live enemies (A5-0x3EB8, 16 x 0x80). */
static void h_019714(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = a5 - 0x3EB8u;
    uint32_t d1 = 0u;
    uint16_t d0;

    for (d0 = 0x0Fu; ; d0--) {                 /* 0x019718-0x01973E */
        if ((rd8(m, a0) & 0x80u) && (rd16(m, a0 + 0x3Eu) != 0u ||
            rd16(m, a0 + 0x58u) == 1u))
            d1++;
        a0 += 0x80u;
        if (d0 == 0u)
            break;
    }
    if ((uint16_t)d1 != 1u) {                  /* 0x019742-0x019746 */
        a0 = a5 - 0x3EB8u;
        for (d0 = 0x0Fu; ; d0--) {             /* 0x019748-0x019768 */
            if (rd8(m, a0) & 0x80u) {
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u)); /* 0x019756 */
                wr32(m, a0 + 0x40u, 0u);       /* 0x01975C */
            }
            a0 += 0x80u;
            if (d0 == 0u)
                break;
        }
    }
    r->a[7] += 4u;                             /* 0x019770 rts */
}

/* ROM 0x0AA0FC: look up spawn params by stage A5+0xF6 and player arg SP+4,
 * and call 0x0AFC24. */
static int h_0AA0FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_a1 = r->a[1], a1;
    uint16_t d3 = rd16(m, sp + 4u);            /* 0x0AA100 move.w $18(a7),d3 */
    uint16_t d1 = (uint16_t)(rd16(m, a5 + 0xF6u) - 1u); /* 0x0AA104-0x0AA108 */
    uint16_t d0 = rd16(m, 0x000AA14Eu + (uint32_t)(int32_t)(int16_t)d1 * 2u); /* 0x0AA10A */
    uint16_t d2;

    r->a[7] = sp - 20u;                        /* 0x0AA0FC movem.l d0-d3/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    wr32(m, r->a[7] + 12u, sv_d3);
    wr32(m, r->a[7] + 16u, sv_a1);

    if (d1 == 0x0Fu && rd8(m, a5 + 0x6CF2u) != 0u) /* 0x0AA110-0x0AA11A */
        d0 = 0xF6u;                            /* 0x0AA11C */
    uint32_t stage_offset = (uint32_t)(uint16_t)(rd16(m, a5 + 0xF6u) - 1u) << 3;
    a1 = 0x000AA17Eu + (uint32_t)(int32_t)(int16_t)stage_offset; /* 0x0AA120-0x0AA12E */
    d1 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d3 * 4u); /* 0x0AA130 */
    d2 = rd16(m, a1 + 2u + (uint32_t)(int32_t)(int16_t)d3 * 4u); /* 0x0AA134 */

    r->d[0] = (sv_d0 & 0xFFFF0000u) | d0;
    r->d[1] = set_word(stage_offset, d1);
    r->d[2] = (sv_d2 & 0xFFFF0000u) | d2;
    r->d[3] = (sv_d3 & 0xFFFF0000u) | d3;
    r->a[1] = a1;

    push_word(m, r, d0);                       /* 0x0AA138 */
    push_word(m, r, d1);                       /* 0x0AA13A */
    push_word(m, r, d2);                       /* 0x0AA13C */
    push_long(m, r, 0x000AA144u);              /* 0x0AA13E jsr 0x0AFC24 */
    if (Bb_0AFC24(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0AA144 lea $6(a7),a7 */

    r->d[0] = sv_d0; r->d[1] = sv_d1; r->d[2] = sv_d2; r->d[3] = sv_d3; /* 0x0AA148 */
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                         /* 0x0AA14C rts */
    return 0;
}

int Bb_0177BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0, d1;

    push_long(m, r, a6);                       /* 0x0177BC pea (a6) */
    push_word(m, r, 1u);                       /* 0x0177BE move.w #1,-(a7) */
    push_long(m, r, 0x000177C8u);              /* 0x0177C2 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0177C8 adda.w #6,a7 */

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0177CC */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u)); /* 0x0177D2 */
    d0 = rd16(m, a6 + 0x7Au);                  /* 0x0177D8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a6 + 6u, rd16(m, 0x00017860u + (uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x0177DC */
    wr16(m, a6 + 0x0Au, rd16(m, 0x00017862u + (uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x0177E4 */
    wr32(m, a6 + 0x1Au, rd32(m, a6 + 6u));     /* 0x0177EC */
    wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x0Au));  /* 0x0177F2 */
    wr8(m, a5 + 0x26Eu + (uint32_t)(int32_t)(int16_t)d0, 0xB4u); /* 0x0177F8 */

    push_long(m, r, 0x00017804u);              /* 0x017800 bsr.w 0x019714 */
    h_019714(m, r);

    d1 = rd16(m, a5 + 0xF8u);                  /* 0x017804 move.w $f8(a5),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 == rd16(m, a5 + 0x1E2u)) {          /* 0x017808-0x01780C */
        push_word(m, r, d0);                   /* 0x01780E */
        push_long(m, r, 0x00017816u);          /* 0x017810 jsr 0x0AA0FC */
        if (h_0AA0FC(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x017816 adda.w #2,a7 */
    }
    if (rd8(m, a5 + 0x203u) == 0u) {           /* 0x01781A-0x01781E */
        d1 = (uint16_t)(rd16(m, a6 + 0x6Eu) + rd16(m, a6 + 0x66u)); /* 0x017820-0x017824 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        wr16(m, a6 + 0x6Cu, rd16(m, 0x0001779Cu + (uint32_t)(int32_t)(int16_t)d1 * 2u)); /* 0x017828 */
    }
    wr8(m, a5 + 0x24Au + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x017832 */
    wr8(m, a5 + 0x252u + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x01783A */
    wr8(m, a5 + 0x25Au + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x017842 */
    wr8(m, a5 + 0x262u + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x01784A */
    wr8(m, a5 + 0x276u + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x017852 */
    wr8(m, a5 + 0x6A62u, (uint8_t)(rd8(m, a5 + 0x6A62u) & ~(1u << (d0 & 7u)))); /* 0x01785A */
    r->a[7] += 4u;                             /* 0x01785E rts */
    return 0;
}
