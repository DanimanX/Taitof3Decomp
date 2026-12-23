/* ROM 0x01708C: hit reaction: play the voice, pick the animation (grounded or airborne) and run it to the first frame wait. */
#include "kk_auto.h"

/* 0x005BF0 / 0x005CD6: common start of the reaction animation (A4 from 0x0066D0). */
static int reset_motion(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    wr32(m, a2 + 0x34u, 0u);                                     /* 0x005BF8 */
    wr32(m, a2 + 0x38u, 0u);
    wr32(m, a2 + 0x3Cu, 0u);
    wr32(m, a2 + 0x40u, 0u);
    wr16(m, a2 + 0x62u, 0u);                                     /* 0x005C08 */
    wr16(m, a2 + 0x10u, 0x000Bu);                                /* 0x005C0C */
    wr16(m, a2 + 0x54u, 0u);                                     /* 0x005C12 */
    return 0;
}

/* 0x005C4C: the reaction was interrupted, go on at the address in $78(A2) */
static int end_reaction(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xDFu);                    /* 0x005C4C bclr.b #$5, $1(a2) */
    wr16(m, a2 + 0x9Au, (rd8(m, a2) & 0x40u) ? 0x32u : 0u);      /* 0x005C52 clr.w $9a(a2) ; 0x005C56 btst.b #$6, $0(a2) ; 0x005C5C beq.b $5c64 ; 0x005C5E move.w #$32, $9a(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                     /* 0x005C64 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                               /* 0x005C68 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                             /* 0x005C6C jmp (a0) */
    return 0;
}

int Kk_01708C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const int airborne = (rd8(m, a2) & 0x80u) != 0u;             /* 0x01708C, 0x01708E */

    if (!airborne) {
        push_long(m, r, 0x016D72u);                              /* 0x016D6E */
        if (Kk_006A32(m, r) < 0) return -1;
        if (rd8(m, a2 + 1u) & 0x20u) {                           /* 0x016D72 */
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) & 0xDFu);            /* 0x016D7A bclr.b #$5, $1(a2) */
            r->pc = 0x016B3Eu;                                   /* 0x016D80 bra.w $16b3e */
            return 0;
        }
    }
    push_long(m, r, r->d[0]);                                    /* 0x017092 / 0x016D84 */
    r->d[0] = set_word(r->d[0], 0x00ABu);                              /* 0x017096 / 0x016D88 move.w #$ab, d0 */
    push_long(m, r, airborne ? 0x0170A0u : 0x016D92u);                 /* 0x01709A / 0x016D8C jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                  /* 0x0170A0 / 0x016D92 */
    r->a[7] += 4u;

    if (airborne) {
        wr16(m, a2 + 0x5Au, rd32(m, a2 + 0x34u) ? 0x003Du : 0x0033u);  /* 0x0170A4..0x0170AA, 0x0170B0, 0x0170B4..0x0170BA */
        /* 0x005C9A btst #7 is set here, so bra $5cd6 */
        push_long(m, r, 0x005CDAu);                              /* 0x005CD6 */
        if (Kk_0066D0(m, r) < 0) return -1;
        wr8(m, a2 + 3u, rd8(m, a2 + 3u) & 0xFBu);                /* 0x005CDA */
        wr16(m, a2 + 0x62u, 0u);                                 /* 0x005CE0 */
        wr16(m, a2 + 0x10u, 0x000Bu);                            /* 0x005CE4 */
        wr16(m, a2 + 0x54u, 0u);                                 /* 0x005CEA */
        push_long(m, r, 0x005D0Au);                              /* 0x005D06 */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x005D0A */
        return Kk_01558E(m, r);              /* the script is finished: the loop goes on at 0x005D0A, in 01558E */
    }

    push_long(m, r, 0x016D9Au);                                  /* 0x016D96 */
    if (Kk_0076F0(m, r) < 0) return -1;
    push_long(m, r, 0x016D9Eu);                                  /* 0x016D9A */
    if (Kk_007722(m, r) < 0) return -1;
    wr16(m, a2 + 0x5Au, (int16_t)r->d[0] <= 0x46 ? 0x0015u : 0x001Fu); /* 0x016D9E..0x016DAE */

    push_long(m, r, 0x005BF4u);                                  /* 0x005BF0 */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x005BF8u);                                  /* 0x005BF4 */
    if (Kk_0076F0(m, r) < 0) return -1;
    reset_motion(m, r);
    r->d[7] = rd32(m, a2 + 0x66u) & 0x70700707u;                 /* 0x005C16, 0x005C1A */
    if (rd16(m, a2 + 0x5Eu) != 0u)                               /* 0x005C20 */
        return end_reaction(m, r);
    if ((uint16_t)r->d[6] == 0u &&                               /* 0x005C26 */
        rd32(m, r->a[4] + 0x0Cu) == 0u &&                        /* 0x005C2A */
        (int16_t)rd16(m, a2 + 0x62u) < 2) {                      /* 0x005C30 */
        push_long(m, r, r->d[7]);                                /* 0x005C38 */
        push_long(m, r, 0x005C40u);                              /* 0x005C3C */
        if (Kk_006A32(m, r) < 0) return -1;
        r->d[7] = rd32(m, r->a[7]);                              /* 0x005C40 */
        r->a[7] += 4u;
        if (rd8(m, a2 + 1u) & 0x20u)                             /* 0x005C44 */
            return end_reaction(m, r);
    }
    push_long(m, r, 0x005C72u);                                  /* 0x005C6E */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x005C72 */
    return Kk_005BF0(m, r);              /* the script is finished: the loop goes on at 0x005C72, in 005BF0 */
}
