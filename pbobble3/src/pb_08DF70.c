/* ROM 0x08DF70: title/copyright setup coroutine (palette setup, screen clear, fade, 0x281B2 tile grid, copyright text, object spawn, yields at trap #5, falls into 0x08E000). */
#include "pb_auto.h"

/* Push 68020 format-0 exception frame and branch to trap vector handler. */
static void trap_frame_08DF70(const f3mem_t *m, f3regs_t *r, uint16_t vec_off, uint32_t ret_pc, uint32_t handler_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, vec_off);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = handler_pc;
}

/* Helper 00593C (not counted here): clear all screen/sprite/playfield layers. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;
    r->a[7] += 4u;
    return 0;
}

/* Helper 08A85A (not counted here): draw (D3+1)x(D4+1) tile blocks at 0x613000 via Pb_0053A0. */
static int sub_08A85A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint16_t d4 = (uint16_t)r->d[4];
    uint16_t d5 = (uint16_t)r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d0 = ((uint32_t)d3 << 16) | d1;
    int rc;

    r->d[0] = d0;

    for (;;) {
        d1 = (uint16_t)d0;
        d3 = (uint16_t)(d0 >> 16);
        r->d[1] = set_word(r->d[1], d1);
        r->d[3] = set_word(r->d[3], d3);
        for (;;) {
            uint16_t off;
            uint32_t d1l;
            push_long(m, r, r->d[2]);
            push_long(m, r, r->d[1]);
            push_word(m, r, 0u);
            push_word(m, r, 0u);
            push_word(m, r, 0u);
            push_word(m, r, d5);
            off = (uint16_t)((uint16_t)(d1 << 2) + (uint16_t)(d2 << 7));
            d1l = 0x00613000u + (uint32_t)(int32_t)(int16_t)off;
            r->d[1] = d1l;
            r->d[2] = set_word(r->d[2], (uint16_t)(d2 << 7));
            push_long(m, r, d1l);
            push_long(m, r, r->a[0]);
            push_long(m, r, 0x0008A88Eu);
            if ((rc = Pb_0053A0(m, r)) < 0) return rc;
            r->a[7] += 16u;
            r->d[1] = rd32(m, r->a[7] + 0u);
            r->d[2] = rd32(m, r->a[7] + 4u);
            d1 = (uint16_t)r->d[1];
            d2 = (uint16_t)r->d[2];
            r->a[7] += 8u;
            d1 = (uint16_t)(d1 + (uint16_t)d6);
            r->d[1] = set_word(r->d[1], d1);
            d3 = (uint16_t)(d3 - 1u);
            r->d[3] = set_word(r->d[3], d3);
            if (d3 == 0xFFFFu) break;
        }
        d6 = (d6 << 16) | (d6 >> 16);
        d2 = (uint16_t)(d2 + (uint16_t)d6);
        d6 = (d6 << 16) | (d6 >> 16);
        r->d[2] = set_word(r->d[2], d2);
        d4 = (uint16_t)(d4 - 1u);
        r->d[4] = set_word(r->d[4], d4);
        if (d4 == 0xFFFFu) break;
    }

    r->d[0] = d0;
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[6] = d6;
    r->a[7] += 4u;
    return 0;
}

/* Helper 08A73E (not counted here): tile-grid blit dispatcher (D0.w == 3 -> 0x08A85A). */
static int sub_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_save = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t d6;
    uint16_t w;
    int rc;

    push_long(m, r, a6_save);
    r->a[6] = r->a[7];
    r->a[7] -= 2u;

    w = (uint16_t)((uint16_t)rd8(m, a0 + 1u) + 1u);
    d6 = ((uint32_t)w << 16);
    w = (uint16_t)((uint16_t)rd8(m, a0) + 1u);
    d6 = ((uint32_t)w << 16) | (d6 >> 16);
    r->d[6] = d6;

    if ((uint16_t)r->d[0] != 3u) return -1;
    push_long(m, r, 0x0008A758u);
    if ((rc = sub_08A85A(m, r)) < 0) return rc;

    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    return 0;
}

/* Helper 08E260 (not counted here): clear A5+0x2FCE word and A5+0x2FD0 flag. */
static int sub_08E260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = a5 + 0x2FCEu;
    wr16(m, r->a[0], 0u);
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    wr8(m, a5 + 0x2FD0u, 0u);
    r->a[7] += 4u;
    return 0;
}

int Pb_08DF70(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x0008DF70u: goto L_08DF70;
    case 0x0008DF8Au: goto L_08DF8A;
    case 0x0008DF8Cu: goto L_08DF8C;
    case 0x0008DF94u: goto L_08DF94;
    case 0x0008DFA2u: goto L_08DFA2;
    case 0x0008DFA4u: goto L_08DFA4;
    case 0x0008DFFCu: goto L_08DFFC;
    default: return -1;
    }

L_08DF70:
    push_word(m, r, 0x0001u);                       /* 0x08DF70 move.w #$1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08DF74 move.w #$0, -(a7) */
    push_long(m, r, 0x000032FAu);                   /* 0x08DF78 move.l #$32fa, -(a7) */
    push_long(m, r, 0x0008DF84u);                   /* 0x08DF7E jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x08DF84 lea.l $8(a7), a7 */
    r->sr &= ~0x001Fu;
    trap_frame_08DF70(m, r, 0x0094u, 0x0008DF8Au, 0x00001108u); /* 0x08DF88 trap #$5 */
    return 0;

L_08DF8A:
    trap_frame_08DF70(m, r, 0x0094u, 0x0008DF8Cu, 0x00001108u); /* 0x08DF8A trap #$5 */
    return 0;

L_08DF8C:
    push_long(m, r, 0x0008DF92u);                   /* 0x08DF8C jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    r->sr = (r->sr & ~0x000Fu) | 0x0004u;
    trap_frame_08DF70(m, r, 0x0094u, 0x0008DF94u, 0x00001108u); /* 0x08DF92 trap #$5 */
    return 0;

L_08DF94:
    r->a[0] = 0x0008E308u;                          /* 0x08DF94 lea.l $8e308(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0006u);           /* 0x08DF98 move.w #$6, d0 */
    push_long(m, r, 0x0008DFA0u);                   /* 0x08DF9C bsr.w $8ac0c */
    if ((rc = Pb_08AC0C(m, r)) < 0) return rc;
    r->sr = (r->sr & ~0x001Fu) | 0x0004u;
    trap_frame_08DF70(m, r, 0x0094u, 0x0008DFA2u, 0x00001108u); /* 0x08DFA0 trap #$5 */
    return 0;

L_08DFA2:
    trap_frame_08DF70(m, r, 0x0094u, 0x0008DFA4u, 0x00001108u); /* 0x08DFA2 trap #$5 */
    return 0;

L_08DFA4:
    push_word(m, r, 0x0001u);                       /* 0x08DFA4 move.w #$1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08DFA8 move.w #$0, -(a7) */
    push_long(m, r, 0x000031FAu);                   /* 0x08DFAC move.l #$31fa, -(a7) */
    push_long(m, r, 0x0008DFB8u);                   /* 0x08DFB2 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x08DFB8 lea.l $8(a7), a7 */

    r->d[0] = 3u;                                   /* 0x08DFBC moveq #$3, d0 */
    r->d[1] = 0u;                                   /* 0x08DFBE moveq #$0, d1 */
    r->d[2] = 0u;                                   /* 0x08DFC0 moveq #$0, d2 */
    r->d[3] = 3u;                                   /* 0x08DFC2 moveq #$3, d3 */
    r->d[4] = 4u;                                   /* 0x08DFC4 moveq #$4, d4 */
    r->d[5] = set_word(r->d[5], 0x0020u);           /* 0x08DFC6 move.w #$20, d5 */
    r->a[0] = 0x000281B2u;                          /* 0x08DFCA lea.l $281b2.l, a0 */
    push_long(m, r, 0x0008DFD6u);                   /* 0x08DFD0 jsr $8a73e.l */
    if ((rc = sub_08A73E(m, r)) < 0) return rc;

    push_long(m, r, 0x0008DFDAu);                   /* 0x08DFD6 bsr.w $8e12a */
    if ((rc = Pb_08E12A(m, r)) < 0) return rc;
    push_long(m, r, 0x0008DFE0u);                   /* 0x08DFDA jsr $8a480.l */
    if ((rc = Pb_08A480(m, r)) < 0) return rc;

    push_long(m, r, 0x0008E1F4u);                   /* 0x08DFE0 move.l #$8e1f4, -(a7) */
    push_long(m, r, 0x0008DFECu);                   /* 0x08DFE6 jsr $8a49c.l */
    if ((rc = Pb_08A49C(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x08DFEC addq.w #$4, a7 */

    push_long(m, r, 0x0008DFF2u);                   /* 0x08DFEE bsr.w $8e260 */
    if ((rc = sub_08E260(m, r)) < 0) return rc;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0xFFu;      /* 0x08DFF2 st.b d6 */
    r->d[7] = set_word(r->d[7], 0x003Fu);           /* 0x08DFF4 move.w #$3f, d7 */
    r->sr &= ~0x001Fu;
    push_long(m, r, 0x0008DFFCu);                   /* 0x08DFF8 bsr.w $8e068 */
    r->pc = 0x0008E068u;
    return Pb_08E068(m, r);

L_08DFFC:
    push_word(m, r, 0x0069u);                       /* 0x08DFFC move.w #$69, -(a7) */
    r->pc = 0x0008E000u;
    return Pb_08E000(m, r);
}
