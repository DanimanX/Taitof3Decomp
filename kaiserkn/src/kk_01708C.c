/* ROM 0x01708C: hit reaction: play the voice, pick the animation (grounded or airborne) and run it to the first frame wait. */
#include "kk_auto.h"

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

    r->pc = 0x005BF0u;                                           /* the common reaction loop */
    return Kk_005BF0(m, r);
}
