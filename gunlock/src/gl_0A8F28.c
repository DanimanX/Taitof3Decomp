/* ROM 0x0A8F28: ending/credits screen setup, HUD update loop across yields, and exit fade.
 * ROM 0x0A8F94: Ghidra's separate entry at the return point of the jsr $b562a
 * (addq.l #$2,a7 and the HUD loop) is translated here, inline. */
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
        wr16(m, a2, 0x058Fu);
        a2 += 2u;
        wr8(m, a2++, rd8(m, a0));
        wr8(m, a2++, rd8(m, a0 + 2u));
        wr8(m, a2++, cur);
        r->a[2] = a2;
        push_long(m, r, 0x000B577Eu);
        sGl_0B55EA(m, r);
    }

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Du);
    a2 += 2u;
    wr8(m, a2++, rd8(m, a0));
    wr8(m, a2++, rd8(m, a0 + 2u));
    wr8(m, a2++, rd8(m, a0 + 3u));
    wr8(m, a2++, rd8(m, a0 + 4u));
    r->a[2] = a2;
    push_long(m, r, 0x000B5798u);
    sGl_0B55EA(m, r);

    a2 = a5 + 0x7122u;
    wr16(m, a2, 0x068Eu);
    a2 += 2u;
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

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) {
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    sp = r->a[7];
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
    if ((uint32_t)(0x000B568Eu + (int32_t)off) == 0x000B574Eu) {
        sGl_0B574E(m, r);
    } else {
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

int Gl_0A8F28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2;
    uint32_t d0;

    wr16(m, a5 - 0x292Eu, 0x0300u);                      /* 0x0A8F28 move.w #$300,-$292e(a5) */
    wr16(m, a5 - 0x292Au, 0x0000u);                      /* 0x0A8F2E move.w #$0,-$292a(a5) */
    push_long(m, r, 0x000A8F3Au);                        /* 0x0A8F34 jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;

    r->a[2] = 0x000AA1B8u;                               /* 0x0A8F3A lea.l $aa1b8.l,a2 */
    r->a[3] = 0x00612000u;                               /* 0x0A8F40 lea.l $612000.l,a3 */
    push_long(m, r, 0x000A8F4Cu);                        /* 0x0A8F46 jsr $13090.l */
    if (Gl_013090(m, r) < 0)
        return -1;

    /* 0x0A8F4C link.w a2,#$ffee */
    push_long(m, r, r->a[2]);
    a2 = r->a[7];
    r->a[7] -= 0x12u;

    /* 0x0A8F50 movem.l a2,-(a7) */
    push_long(m, r, a2);

    d0 = 0u;                                             /* 0x0A8F54 moveq #$0,d0 */
    r->d[0] = d0;
    for (int i = 0; i < 4; ++i) {                        /* 0x0A8F56..0A8F5C move.l d0,-(a2) */
        a2 -= 4u;
        wr32(m, a2, d0);
    }
    a2 -= 2u;                                            /* 0x0A8F5E move.w d0,-(a2) */
    wr16(m, a2, (uint16_t)d0);
    r->a[2] = a2;

    wr16(m, a2 + 0x04u, 0x0040u);                        /* 0x0A8F60 move.w #$40,$4(a2) */
    wr16(m, a2 + 0x06u, 0xFFC0u);                        /* 0x0A8F66 move.w #$ffc0,$6(a2) */
    wr16(m, a2 + 0x08u, 0xFFEAu);                        /* 0x0A8F6C move.w #$ffea,$8(a2) */
    wr16(m, a2 + 0x0Au, 0xFFF6u);                        /* 0x0A8F72 move.w #$fff6,$a(a2) */
    wr16(m, a2 + 0x0Cu, 0xFFEEu);                        /* 0x0A8F78 move.w #$ffee,$c(a2) */
    wr16(m, a2 + 0x0Eu, 0xFFF1u);                        /* 0x0A8F7E move.w #$fff1,$e(a2) */
    wr16(m, a2 + 0x10u, 0x00E1u);                        /* 0x0A8F84 move.w #$e1,$10(a2) */

    push_word(m, r, 0x0040u);                            /* 0x0A8F8A move.w #$40,-(a7) */
    push_long(m, r, 0x000A8F94u);                        /* 0x0A8F8E jsr $b562a.l */
    if (sGl_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                       /* 0x0A8F94 addq.l #$2,a7 */

    do {
        push_long(m, r, 0x000A8F9Cu);                    /* 0x0A8F96 jsr $a8ff6.l */
        if (Gl_0A8FF6(m, r) < 0)
            return -1;
        push_long(m, r, 0x000A8FA2u);                    /* 0x0A8F9C jsr $a9056.l */
        if (Gl_0A9056(m, r) < 0)
            return -1;
        push_long(m, r, 0x000A8FA8u);                    /* 0x0A8FA2 jsr $a9790.l */
        if (Gl_0A9790(m, r) < 0)
            return -1;
        push_word(m, r, 1u);                             /* 0x0A8FA8 move.w #$1,-(a7) */
        push_long(m, r, 0x000A8FB2u);                    /* 0x0A8FAC jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0 || r->pc != 0x000A8FB2u)
            return -1;
        r->a[7] += 2u;                                   /* 0x0A8FB2 addq.l #$2,a7 */
    } while (rd16(m, 0x0040F04Cu) < 0x0488u);            /* 0x0A8FB4 cmpi.w #$488,$40f04c.l ; 0x0A8FBC bcs.b $a8f96 */

    /* 0x0A8FBE movem.l (a7)+,a2 */
    a2 = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x0A8FC2 unlk a2 */
    r->a[7] = a2;
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    wr32(m, 0x004000B4u, 0x01400000u);                   /* 0x0A8FC4 move.l #$1400000,$4000b4.l */
    wr16(m, a5 - 0x292Eu, 0x0120u);                      /* 0x0A8FCE move.w #$120,-$292e(a5) */
    wr16(m, a5 - 0x292Au, 0x03F8u);                      /* 0x0A8FD4 move.w #$3f8,-$292a(a5) */
    push_long(m, r, 0x000A8FE0u);                        /* 0x0A8FDA jsr $2e3ac.l */
    if (Gl_02E3AC(m, r) < 0)
        return -1;
    wr32(m, 0x004000C4u, 0x00E00000u);                   /* 0x0A8FE0 move.l #$e00000,$4000c4.l */
    wr32(m, 0x004000C0u, 0x00D00000u);                   /* 0x0A8FEA move.l #$d00000,$4000c0.l */
    r->a[7] += 4u;                                       /* 0x0A8FF4 rts */
    return 0;
}
