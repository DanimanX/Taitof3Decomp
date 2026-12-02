/* ROM 0x018FBE: step player A6's vertical motion (0x01BD44[A5+0x266[p]])
 * and, when dying (bit 7 of +2), count down respawn timer A5+0x272[p]; on
 * expiry record score/life info, send coin/score packet via 0x0F4CEC, reset
 * state, and respawn via 0x0177BC and 0x017A26. */
#include "bb_auto.h"

/* 0x0F4F30 (no capture reaches it yet, not counted): format SP+8 (length SP+12 words as ASCII BCD via 0x0F4FB4)
 * and pack pairs of digits into bytes sent to 0x0F4F8A. */
static int h_0F4F30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sv_a6 = r->a[6], frame;
    uint32_t sv_d2 = r->d[2], a0;
    uint16_t d0, d2;

    push_long(m, r, sv_a6);                    /* 0x0F4F30 link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    push_long(m, r, sv_d2);                    /* 0x0F4F34 movem.l d2,-(a7) */

    d0 = (uint16_t)(rd16(m, frame + 0x0Cu) << 1); /* 0x0F4F38-0x0F4F3C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, d0);                       /* 0x0F4F3E */
    push_word(m, r, 0x30u);                    /* 0x0F4F40 */
    push_long(m, r, a5 - 0x7226u);             /* 0x0F4F44 pea -$7226(a5) */
    push_long(m, r, rd32(m, frame + 8u));      /* 0x0F4F48 move.l $8(a6),-(a7) */
    push_long(m, r, 0x000F4F50u);              /* 0x0F4F4C bsr.w 0x0F4FB4 */
    if (Bb_0F4FB4(m, r) < 0)
        return -1;
    r->a[7] += 0x0Cu;                          /* 0x0F4F50 lea $c(a7),a7 */

    a0 = a5 - 0x7226u;                         /* 0x0F4F54 lea -$7226(a5),a0 */
    d2 = (uint16_t)(rd16(m, frame + 0x0Cu) - 1u); /* 0x0F4F58-0x0F4F5C */
    for (;;) {
        uint8_t hi = (uint8_t)((uint8_t)(rd8(m, a0++) - 0x30u) << 4); /* 0x0F4F5E-0x0F4F64 */
        uint8_t lo = (uint8_t)(rd8(m, a0++) - 0x30u); /* 0x0F4F66-0x0F4F68 */
        uint8_t b = (uint8_t)(hi | lo);        /* 0x0F4F6C or.b d1,d0 */

        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | lo;
        push_long(m, r, a0);                   /* 0x0F4F6E movem.l a0,-(a7) */
        r->a[7] -= 2u;                         /* 0x0F4F72 move.b d0,-(a7) */
        wr8(m, r->a[7], b);
        push_long(m, r, 0x000F4F78u);          /* 0x0F4F74 bsr.w 0x0F4F8A */
        if (Bb_0F4F8A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0F4F78 addq.l #2,a7 */
        a0 = rd32(m, r->a[7]);                 /* 0x0F4F7A movem.l (a7)+,a0 */
        r->a[7] += 4u;
        r->a[0] = a0;
        if (d2-- == 0u)                        /* 0x0F4F7E dbra d2 */
            break;
    }
    r->d[2] = sv_d2;                           /* 0x0F4F82 movem.l (a7)+,d2 */
    r->a[7] = frame;                           /* 0x0F4F86 unlk a6 */
    r->a[6] = sv_a6;
    r->a[7] += 8u;                             /* unlk pop + 0x0F4F88 rts */
    return 0;
}

/* 0x0F4CEC (no capture reaches it yet, not counted): send byte SP+4|0xB8, 5-digit long SP+6, 2-digit word SP+10,
 * and 0xFF trailer through 0x0F4F8A / 0x0F4F30. */
static int h_0F4CEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_a6 = r->a[6], frame;
    uint8_t b;
    int32_t w;

    push_long(m, r, sv_a6);                    /* 0x0F4CEC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;

    b = (uint8_t)(rd8(m, frame + 8u) | 0xB8u); /* 0x0F4CF0-0x0F4CF4 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->a[7] -= 2u;                             /* 0x0F4CF8 move.b d0,-(a7) */
    wr8(m, r->a[7], b);
    push_long(m, r, 0x000F4CFEu);              /* 0x0F4CFA bsr.w 0x0F4F8A */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0F4CFE addq.l #2,a7 */

    push_word(m, r, 5u);                       /* 0x0F4D00 */
    push_long(m, r, rd32(m, frame + 0x0Au));   /* 0x0F4D04 */
    push_long(m, r, 0x000F4D0Cu);              /* 0x0F4D08 bsr.w 0x0F4F30 */
    if (h_0F4F30(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0F4D0C addq.l #6,a7 */

    w = (int32_t)(int16_t)rd16(m, frame + 0x0Eu); /* 0x0F4D0E-0x0F4D12 ext.l d0 */
    r->d[0] = (uint32_t)w;
    push_word(m, r, 2u);                       /* 0x0F4D14 */
    push_long(m, r, (uint32_t)w);              /* 0x0F4D18 */
    push_long(m, r, 0x000F4D1Eu);              /* 0x0F4D1A bsr.w 0x0F4F30 */
    if (h_0F4F30(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0F4D1E addq.l #6,a7 */

    r->a[7] -= 2u;                             /* 0x0F4D20 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4D28u);              /* 0x0F4D24 bsr.w 0x0F4F8A */
    if (Bb_0F4F8A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                             /* 0x0F4D28 addq.l #2,a7 */

    r->a[7] = frame;                           /* 0x0F4D2A unlk a6 */
    r->a[6] = sv_a6;
    r->a[7] += 8u;                             /* unlk pop + 0x0F4D2C rts */
    return 0;
}

/* 0x019714 (no capture reaches it yet, not counted): if the count of live unhit enemies in state 1 is != 1, clear
 * bit 4 of +1 and long +0x40 on all live enemies (A5-0x3EB8, 16 x 0x80). */
static void h_019714(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = a5 - 0x3EB8u;
    uint32_t d1 = 0u;
    uint16_t d0;

    for (d0 = 0x0Fu; ; d0--) {                 /* 0x019718-0x01973E */
        if ((rd8(m, a0) & 0x80u) && rd16(m, a0 + 0x3Eu) == 0u &&
            rd16(m, a0 + 0x58u) == 1u)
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

/* 0x0AA0FC (no capture reaches it yet, not counted): look up spawn params by stage A5+0xF6 and player arg SP+4,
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
    a1 = 0x000AA17Eu + ((uint32_t)(rd16(m, a5 + 0xF6u) - 1u) << 3); /* 0x0AA120-0x0AA12E */
    d1 = rd16(m, a1 + (uint32_t)(int32_t)(int16_t)d3 * 4u); /* 0x0AA130 */
    d2 = rd16(m, a1 + 2u + (uint32_t)(int32_t)(int16_t)d3 * 4u); /* 0x0AA134 */

    r->d[0] = (sv_d0 & 0xFFFF0000u) | d0;
    r->d[1] = (uint32_t)d1;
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

/* 0x0177BC (no capture reaches it yet, not counted): respawn player A6 at spawn coordinates 0x017860[+0x7A],
 * reset state/timers, clear held enemies (0x019714), and trigger stage
 * bonus check (0x0AA0FC). */
static int h_0177BC(const f3mem_t *m, f3regs_t *r)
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

/* 0x017A26 (no capture reaches it yet, not counted): trigger continue/game-over timer and palette fade when
 * appropriate on player respawn. */
static int h_017A26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 + 0xF8u);         /* 0x017A26 move.w $f8(a5),d0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != rd16(m, a5 + 0x1E2u) &&          /* 0x017A2A-0x017A2E */
        rd16(m, a5 + 0x1B0u) == 0u &&          /* 0x017A30-0x017A34 */
        rd8(m, a5 + 0x1F9u) == 0u) {           /* 0x017A36-0x017A3A */
        if (rd8(m, a5 + 0x20Cu) != 0u) {       /* 0x017A3C-0x017A40 */
            if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x017A42-0x017A4E */
                wr16(m, a5 + 0x20C8u, rd16(m, a5 + 0x1E6u)); /* 0x017A50 */
                push_long(m, r, 0x00017A5Cu);  /* 0x017A56 jsr 0x045B5C */
                if (Bb_045B5C(m, r) < 0)
                    return -1;
            }
        }
        wr16(m, a5 + 0x2286u, 4u);            /* 0x017A5C */
        wr16(m, a5 + 0x2284u, rd16(m, a5 + 0x1ECu)); /* 0x017A62 */
    }
    wr8(m, a5 + 0x20Cu, 0u);                  /* 0x017A68 clr.b $20c(a5) */
    r->a[7] += 4u;                             /* 0x017A6C rts */
    return 0;
}

int Bb_018FBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0 = rd16(m, a6 + 0x7Au);        /* 0x018FBE move.w $7a(a6),d0 */
    uint8_t idx = rd8(m, a5 + 0x266u + (uint32_t)(int32_t)(int16_t)d0); /* 0x018FC2 */
    uint32_t dy = rd32(m, 0x0001BD44u + (uint32_t)idx * 4u); /* 0x018FC8-0x018FCC */

    r->d[0] = dy;
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + dy); /* 0x018FD4 add.l d0,$a(a6) */
    if (rd8(m, a6 + 2u) & 0x80u) {             /* 0x018FD8-0x018FDE btst #7,$2(a6) ; beq */
        uint32_t timer_addr;
        uint8_t timer;

        d0 = rd16(m, a6 + 0x7Au);              /* 0x018FE2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        timer_addr = a5 + 0x272u + (uint32_t)(int32_t)(int16_t)d0;
        timer = rd8(m, timer_addr);
        wr8(m, timer_addr, (uint8_t)(timer - 1u)); /* 0x018FE6 subq.b #1 */
        if (timer == 0u) {                     /* 0x018FEC bcc */
            uint32_t sv[15], d1;
            int i;

            wr16(m, a5 + 0x6DB0u + (uint32_t)(int32_t)(int16_t)d0 * 2u, rd16(m, a5 + 0xF6u)); /* 0x018FEE */
            wr16(m, a5 + 0x6DB4u + (uint32_t)(int32_t)(int16_t)d0 * 2u, rd16(m, a5 + 0xF8u)); /* 0x018FF6 */
            d0 = rd16(m, a6 + 0x7Au);          /* 0x018FFE */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            wr32(m, a5 + 0x164u + (uint32_t)(int32_t)(int16_t)d0 * 4u, 0u); /* 0x019002 */

            for (i = 0; i < 8; i++)            /* 0x019008 movem.l d0-d7/a0-a6,-(a7) */
                sv[i] = r->d[i];
            for (i = 0; i < 7; i++)
                sv[8 + i] = r->a[i];
            r->a[7] -= 60u;
            for (i = 0; i < 15; i++)
                wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

            push_word(m, r, rd16(m, a5 + 0xF4u)); /* 0x01900C */
            push_long(m, r, rd32(m, 0x00408230u + (uint32_t)(int32_t)(int16_t)d0 * 4u)); /* 0x019010 */
            r->a[7] -= 2u;                     /* 0x019018 move.b d0,-(a7) */
            wr8(m, r->a[7], (uint8_t)d0);
            push_long(m, r, 0x00019020u);      /* 0x01901A jsr 0x0F4CEC */
            if (h_0F4CEC(m, r) < 0)
                return -1;
            r->a[7] += 8u;                     /* 0x019020 addq.l #8,a7 */

            for (i = 0; i < 8; i++)            /* 0x019022 movem.l (a7)+,d0-d7/a0-a6 */
                r->d[i] = sv[i];
            for (i = 0; i < 7; i++)
                r->a[i] = sv[8 + i];
            r->a[7] += 60u;

            wr8(m, a5 + 0x200u, 3u);           /* 0x019026 */
            wr16(m, a6 + 4u, 0u);              /* 0x01902C */
            wr8(m, a5 + 0x6A64u, 0u);          /* 0x019032 */
            d1 = (rd8(m, a5 - 0x7E56u) & 0x20u) ? 0xFFFFFFFFu : 0u; /* 0x019038 bfexts */
            r->d[1] = d1;
            wr16(m, a5 + 0x184u + (uint32_t)(int32_t)(int16_t)d0 * 2u,
                 rd16(m, 0x0001905Au + (uint32_t)(int32_t)(int16_t)d1 * 2)); /* 0x01903E */
            wr8(m, a5 - 0x3280u + (uint32_t)(int32_t)(int16_t)d0,
                rd8(m, 0x0001905Du + (int32_t)(int16_t)d1)); /* 0x019046 */
        }
        push_long(m, r, 0x00019052u);          /* 0x01904E bsr.w 0x0177BC */
        if (h_0177BC(m, r) < 0)
            return -1;
        push_long(m, r, 0x00019056u);          /* 0x019052 bsr.w 0x017A26 */
        if (h_017A26(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                             /* 0x019056 rts */
    return 0;
}
