/* ROM 0x026CD8: initialize player ship spawn/launch state, play launch SFX, and run first launch tick. */
#include "gl_auto.h"

/* ROM 0x0B55EA: copy (A5+0x7122)[0] bytes from A5+0x7122 into sound DPRAM ring buffer A1+D1 (mod 0x400). */
static int sGl_0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[5] + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t cnt = rd8(m, a2++);
    uint16_t d0 = (uint16_t)(cnt - 1u);

    wr8(m, a1 + (uint32_t)(int16_t)d1, cnt);
    goto step;
    for (;;) {
        wr8(m, a1 + (uint32_t)(int16_t)d1, rd8(m, a2++));
step:
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
        if (d0-- == 0u)
            break;
    }

    r->d[0] = set_word(0u, 0xFFFFu);
    r->d[1] = set_word(r->d[1], d1);
    r->a[2] = a2;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B574E: queue op-2 sound packet into DPRAM via 0x0B55EA. */
static int sGl_0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t ch = rd8(m, a0);
    uint16_t idx = (uint16_t)((uint16_t)(ch - 1u) << 3);
    uint8_t low = (uint8_t)((uint8_t)idx + rd8(m, a0 + 2u));
    uint16_t off = (uint16_t)((idx & 0xFF00u) | low);
    uint32_t ptr = a5 + 0x7075u + (uint32_t)(int16_t)off;
    uint8_t cur;
    uint32_t a2;

    push_long(m, r, ptr);
    cur = rd8(m, ptr);
    r->d[0] = (uint32_t)cur;
    if (cur != 0u) {
        a2 = a5 + 0x7122u;
        wr16(m, a2, 0x058Fu); a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu); a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 5u));
    wr8(m, a2++, rd8(m, a0 + 1u));
    r->a[2] = a2;
    push_long(m, r, 0x000B57B2u);
    sGl_0B55EA(m, r);

    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {            /* 0x0B562A..0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;                                  /* 0x0B563C rts */
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {            /* 0x0B563E..0x0B5642 */
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];                                           /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    svd0 = r->d[0]; svd1 = r->d[1]; svd2 = r->d[2];
    sva0 = r->a[0]; sva1 = r->a[1]; sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); wr32(m, sp - 20u, svd1); wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0); wr32(m, sp - 8u, sva1); wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u)
        goto out;
    cmd = (int16_t)rd16(m, sp + 4u);
    if (cmd < 0)
        goto out;
    max_cmd = (int16_t)rd16(m, 0x000B5EB4u);
    if (cmd > max_cmd)
        goto out;

    a1 = 0x00C00000u;
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 + 0x709Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4));
    op = rd8(m, a0++);
    off = (int16_t)rd16(m, 0x000B568Eu + (uint32_t)op * 2u);

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000B5682u);
    switch (0x000B568Eu + (int32_t)off) {
    case 0x000B574Eu:
        if (sGl_0B574E(m, r) < 0)
            return -1;
        break;
    default:
        /* 0x0B5698 / 0x0B570A / 0x0B57BA (no capture reaches it yet, not counted) */
        return -1;
    }

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1);
    wr16(m, a1 + 0x480u, d1);

out:
    r->d[0] = svd0; r->d[1] = svd1; r->d[2] = svd2;
    r->a[0] = sva0; r->a[1] = sva1; r->a[2] = sva2;
    r->a[7] = sp + 4u;
    return 0;
}

int Gl_026CD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;

    push_long(m, r, 0x00026CDCu);                          /* 0x026CD8 jsr $26920(pc) */
    if (Gl_026920(m, r) < 0)
        return -1;

    wr8(m, a4 + 0xD2u, 0u);                                /* 0x026CDC clr.b $d2(a4) */
    wr8(m, a4 + 0xD3u, 0u);                                /* 0x026CE0 clr.b $d3(a4) */

    push_long(m, r, 0x00026CE8u);                          /* 0x026CE4 jsr $260e4(pc) */
    if (Gl_0260E4(m, r) < 0)
        return -1;

    if ((rd8(m, a5 - 0x5CE6u) & 0x80u) != 0u) {            /* 0x026CE8..0x026CEC tst.b -$5ce6(a5) ; bpl $26cf8 */
        /* 0x026CEE (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0xC0u, 0x00026220u);
    } else {
        wr32(m, a4 + 0xC0u, 0x000267DCu);                  /* 0x026CF8 move.l #$267dc, $c0(a4) */
        push_word(m, r, 0x001Du);                          /* 0x026D00 move.w #$1d, -(a7) */
        push_long(m, r, 0x00026D0Au);                      /* 0x026D04 jsr $b562a.l */
        if (sGl_0B562A(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                     /* 0x026D0A addq.l #$2, a7 */
    }

    wr8(m, a4 + 0x85u, 0u);                                /* 0x026D0C sf.b $85(a4) */
    wr16(m, a4 + 0xA0u, 0xFFFFu);                          /* 0x026D10 move.w #$ffff, $a0(a4) */
    wr32(m, a4 + 0x88u, 0x00008000u);                      /* 0x026D16 move.l #$8000, $88(a4) */
    wr8(m, a4 + 0x28u, rd8(m, a4 + 0x28u) | 0x40u);        /* 0x026D1E bset.b #$6, $28(a4) */
    wr8(m, a4 + 0x29u, 0xFFu);                             /* 0x026D24 st.b $29(a4) */

    d0 = 0x80008000u;                                      /* 0x026D28 move.l #$80008000, d0 */
    wr32(m, a4 + 0x60u, d0);                               /* 0x026D2E move.l d0, $60(a4) */
    wr32(m, a4 + 0x64u, d0);                               /* 0x026D32 move.l d0, $64(a4) */
    wr32(m, a4 + 0xA4u, 0xFFFFFFFFu);                      /* 0x026D36 move.l #$ffffffff, $a4(a4) */
    wr16(m, a4 + 0xB0u, 0x0300u);                          /* 0x026D3E move.w #$300, $b0(a4) */
    wr8(m, a4 + 0xB2u, 1u);                                /* 0x026D44 move.b #$1, $b2(a4) */
    wr16(m, a4 + 0x9Cu, 0x0059u);                          /* 0x026D4A move.w #$59, $9c(a4) */

    if (rd16(m, a4) == 0u) {                               /* 0x026D50..0x026D73 */
        wr32(m, a4 + 8u, 0xFFFF9800u);                     /* 0x026D50 */
        wr32(m, a4 + 0x88u, 0x00038000u);                  /* 0x026D58 */
    } else {
        /* 0x026D64..0x026D6C (no capture reaches it yet, not counted) */
        wr32(m, a4 + 8u, 0x00006800u);
        wr32(m, a4 + 0x88u, 0xFFFD8000u);
    }

    d0 = rd32(m, a5 - 0x2968u) - rd32(m, a5 - 0x3D20u);    /* 0x026D74..0x026D78 */
    d1 = (uint32_t)((int32_t)d0 >> 2);                     /* 0x026D7C..0x026D7E */
    d0 -= d1;                                              /* 0x026D80 sub.l d1, d0 */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d0);               /* 0x026D82 add.l d0, $8(a4) */
    wr32(m, a4 + 0x0Cu, 0xFFFF5000u);                      /* 0x026D86 move.l #$ffff5000, $c(a4) */
    wr32(m, a4 + 0x10u, 0u);                               /* 0x026D8E clr.l $10(a4) */
    wr32(m, a4 + 0x18u, 0u);                               /* 0x026D92 move.l #$0, $18(a4) */
    wr32(m, a4 + 0x1Cu, 0x00000500u);                      /* 0x026D9A move.l #$500, $1c(a4) */
    wr32(m, a4 + 0x20u, 0x00000400u);                      /* 0x026DA2 move.l #$400, $20(a4) */
    wr32(m, a4 + 4u, 0x00026DB2u);                         /* 0x026DAA move.l #$26db2, $4(a4) */

    /* Fall through into 0x026DB2 (first launch tick; $20(a4) = 0x3E4 >= 0 so bpl 0x026EB4 is always taken) */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + 0x0Au);      /* 0x026DB2 addi.l #$a, $18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - 0x14u);      /* 0x026DBA subi.l #$14, $1c(a4) */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x1Cu);      /* 0x026DC2 subi.l #$1c, $20(a4) */

    push_long(m, r, 0x00026EB8u);                          /* 0x026EB4 jsr $272c6(pc) */
    if (Gl_0272C6(m, r) < 0)
        return -1;

    d0 = rd32(m, a4 + 0x18u);                              /* 0x026EBC / 0x026ED0 movem.l $18(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x1Cu);
    d2 = rd32(m, a4 + 0x20u);
    if (rd16(m, a4) == 0u) {                               /* 0x026EB8..0x026EBA tst.w (a4) ; bne $26ed0 */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);     /* 0x026EC2 add.l d0, $8(a4) */
    } else {
        /* 0x026ED6 (no capture reaches it yet, not counted) */
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) - d0);
    }
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);         /* 0x026EC6 / 0x026EDA */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + d2);         /* 0x026ECA / 0x026EDE */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                         /* 0x026ECE / 0x026EE2 rts */
    return 0;
}
