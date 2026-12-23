/* ROM 0x025F66: initialize attract-mode line controls and update them each frame. */
#include "kk_auto.h"

static int fill_alpha(const f3mem_t *m, f3regs_t *r, uint32_t table,
                      uint16_t alpha, uint32_t return_pc)
{
    r->a[0] = table;
    r->d[0] = set_word(r->d[0], alpha);
    push_long(m, r, return_pc);
    return Kk_029DA8(m, r);
}

int Kk_025F66(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t base = r->a[5];
    uint32_t table;
    uint8_t mask;

    switch (r->pc) {
    case 0x025F66u: break;
    case 0x0260A4u: goto resume_0260A4;
    default: return -1;
    }

    wr32(m, base + 0x40C8u, 0x00800080u);                       /* 0x025F66 */
    wr32(m, base + 0x40CCu, 0x00800080u);                       /* 0x025F6E */
    wr32(m, base + 0x40D0u, 0x00800080u);                       /* 0x025F76 */
    wr32(m, base + 0x40D4u, 0x00800080u);                       /* 0x025F7E */
    wr8(m, base + 0x40D8u, 0x0Fu);                             /* 0x025F86 */
    wr16(m, base + 0x40DAu, 0x0255u);                          /* 0x025F8C */
    wr16(m, base + 0x40DCu, 0x00F0u);                          /* 0x025F92 */
    wr16(m, base + 0x40DEu, 0x300Fu);                          /* 0x025F98 */
    wr16(m, base + 0x40E0u, 0x0300u);                          /* 0x025F9E */
    wr16(m, base + 0x40E2u, 0x9999u);                          /* 0x025FA4 */
    wr16(m, base + 0x40E4u, 0x7002u);                          /* 0x025FAA */
    wr16(m, base + 0x40E6u, 0x7004u);                          /* 0x025FB0 */
    wr16(m, base + 0x40E8u, 0x7006u);                          /* 0x025FB6 */
    wr16(m, base + 0x40EAu, 0x7008u);                          /* 0x025FBC */

    if (fill_alpha(m, r, 0x620400u, 3u, 0x025FD2u) < 0 ||      /* 0x025FC2, 0x025FC8, 0x025FCC */
        fill_alpha(m, r, 0x620600u, 0xEu, 0x025FE2u) < 0 ||    /* 0x025FD2, 0x025FD8, 0x025FDC */
        fill_alpha(m, r, 0x620800u, 0xFu, 0x025FF2u) < 0 ||    /* 0x025FE2, 0x025FE8, 0x025FEC */
        fill_alpha(m, r, 0x620E00u, 0xFu, 0x026002u) < 0)      /* 0x025FF2, 0x025FF8, 0x025FFC */
        return -1; /* passes on the failure of a callee */

    r->d[5] = 0x3Eu;                                           /* 0x026002 */
    if (rd8(m, base - 0x7EFAu) != 0u)                          /* 0x026004, 0x026008 */
        r->d[5] = 0x1C0u;                                     /* 0x02600A */
    goto update_lines;

resume_0260A4:
    r->a[7] += 2u;                                             /* 0x0260A4, 0x0260A6 */

update_lines:
    table = 0x626000u + (int16_t)r->d[5];                      /* 0x02600E, 0x026014 */
    wr16(m, table, rd16(m, base + 0x40DAu));                    /* 0x026016 */
    wr16(m, table + 0x0200u, rd16(m, base + 0x40DCu));          /* 0x02601A */
    wr16(m, table + 0x1200u, rd16(m, base + 0x40DEu));          /* 0x026020 */
    wr16(m, table + 0x1400u, rd16(m, base + 0x40E0u));          /* 0x026026 */
    wr16(m, table + 0x1600u, rd16(m, base + 0x40E2u));          /* 0x02602C */
    wr16(m, table + 0x5000u, rd16(m, base + 0x40E4u));          /* 0x026032 */
    wr16(m, table + 0x5200u, rd16(m, base + 0x40E6u));          /* 0x026038 */
    wr16(m, table + 0x5400u, rd16(m, base + 0x40E8u));          /* 0x02603E */
    wr16(m, table + 0x5600u, rd16(m, base + 0x40EAu));          /* 0x026044 */

    r->a[0] = 0x628000u + (int16_t)r->d[5];                    /* 0x02604A, 0x026050 */
    mask = rd8(m, base + 0x40D8u);                              /* 0x026052 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | mask;
    if (mask & 1u)                                            /* 0x026056, 0x02605A */
        wr16(m, r->a[0], rd16(m, base + 0x40D0u));              /* 0x02605C */
    if (mask & 2u)                                            /* 0x026060, 0x026064 */
        wr16(m, r->a[0] + 0x200u, rd16(m, base + 0x40D2u));     /* 0x026066 */
    if (mask & 4u)                                            /* 0x02606C, 0x026070 */
        wr16(m, r->a[0] + 0x400u, rd16(m, base + 0x40D4u));     /* 0x026072 */
    if (mask & 8u)                                            /* 0x026078, 0x02607C */
        wr16(m, r->a[0] + 0x600u, rd16(m, base + 0x40D6u));     /* 0x02607E */

    wr16(m, base + 0x40D0u, rd16(m, base + 0x40C8u));           /* 0x026084 */
    wr16(m, base + 0x40D2u, rd16(m, base + 0x40CAu));           /* 0x02608A */
    wr16(m, base + 0x40D4u, rd16(m, base + 0x40CCu));           /* 0x026090 */
    wr16(m, base + 0x40D6u, rd16(m, base + 0x40CEu));           /* 0x026096 */
    push_word(m, r, 1u);                                       /* 0x02609C */
    push_long(m, r, 0x0260A4u);                                /* 0x0260A0 */
    r->pc = 0x000A86u;
    return 0;
}
