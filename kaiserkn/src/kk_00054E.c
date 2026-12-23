/* ROM 0x00054E: step the sound/DPRAM reset-and-fade sequence controlled by
 * A5+0x13C6 / A5+0x13C7 (A5 = 0x410000). */
#include "kk_auto.h"

/* ROM 0x004F66: clamp D0.b (signed) into [0, 0x3F]; moveq clears high bits. */
static void sKk_004F66(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b = (uint8_t)r->d[0];
    (void)m;

    if ((int8_t)b < 0)                             /* 0x004F66..0x004F68 */
        r->d[0] = 0u;                              /* 0x004F74 */
    else if (b > 0x3Fu)                            /* 0x004F6A..0x004F6E */
        r->d[0] = 0x3Fu;                           /* 0x004F70 */
    r->a[7] += 4u;                                 /* 0x004F72 / 0x004F76 rts */
}

/* ROM 0x004F36: write attenuated volume bytes to sound DPRAM 0xC007F8..0xC007FB
 * from 0x41315A..0x41315B. */
static void sKk_004F36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x0041315Au;                     /* 0x004F36 */
    uint8_t v0 = rd8(m, a2++);                     /* 0x004F3C */
    uint32_t a0 = 0x00C007F8u;                     /* 0x004F3E */
    int16_t s0, s1;
    int32_t prod;
    uint32_t d1;

    wr8(m, a0++, v0);                              /* 0x004F44 */
    wr8(m, a0++, v0);                              /* 0x004F46 */
    s0 = (int16_t)(int8_t)v0;                      /* 0x004F48 ext.w d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)s0);
    s1 = (int16_t)(int8_t)rd8(m, a2);              /* 0x004F4A..0x004F4C */
    prod = (int32_t)s0 * (int32_t)s1;              /* 0x004F4E muls.w d0,d1 */
    {
        int16_t q = (int16_t)(prod / 63);          /* 0x004F50 divs.w #$3f,d1 */
        int16_t rem = (int16_t)(prod % 63);
        d1 = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - (uint8_t)d1); /* 0x004F54 */
    push_long(m, r, 0x00004F58u);                  /* 0x004F56 bsr.b $4f66 */
    sKk_004F66(m, r);
    wr8(m, a0++, (uint8_t)r->d[0]);                /* 0x004F58 */

    d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d1 + rd8(m, a2 - 1u)); /* 0x004F5A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)d1; /* 0x004F5E */
    push_long(m, r, 0x00004F62u);                  /* 0x004F60 bsr.b $4f66 */
    sKk_004F66(m, r);
    wr8(m, a0++, (uint8_t)r->d[0]);                /* 0x004F62 */

    r->d[1] = d1;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x004F64 rts */
}

/* ROM 0x096D22: enqueue a sound command into DPRAM 0xC00000 ring buffer. */
static int sKk_096D22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    int16_t id;

    r->a[7] = sp - 24u;                            /* 0x096D22 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);
    wr32(m, r->a[7] + 20u, a2);

    if (rd8(m, a5 + 0x7620u) == 0u) {              /* 0x096D26..0x096D2A */
        id = (int16_t)rd16(m, r->a[7] + 0x1Cu);    /* 0x096D2C */
        if (id >= 0 && id <= (int16_t)rd16(m, 0x0010DCB8u)) { /* 0x096D30..0x096D3A */
            uint32_t tbl = rd32(m, a5 + 0x761Cu);  /* 0x096D48 */
            uint32_t cmd = rd32(m, tbl + (uint32_t)id * 4u); /* 0x096D4C */
            uint8_t kind = rd8(m, cmd++);          /* 0x096D52 */
            uint16_t ring = (uint16_t)(rd16(m, 0x00C00480u) >> 1); /* 0x096D3C..0x096D46 */

            if (kind != 3u)
                return -1;                         /* 0x096D5C other kinds not reached */ /* impossible, every sound id this file plays is of a kind handled above */

            push_long(m, r, 0x00096D60u);          /* 0x096D5C jsr 0x096EBC */
            {
                uint16_t cnt = rd8(m, cmd++);      /* 0x096EBC..0x096EBE */
                for (uint16_t i = 0u; i < cnt; i++) { /* 0x096EC0..0x096ECC */
                    wr8(m, 0x00C00000u + ring, rd8(m, cmd++));
                    ring = (uint16_t)((ring + 1u) & 0x03FFu);
                }
            }
            r->a[7] += 4u;                         /* 0x096ED0 rts */
            wr16(m, 0x00C00480u, (uint16_t)(ring << 1)); /* 0x096D60..0x096D62 */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x096D66 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                             /* 0x096D6A rts */
    return 0;
}

int Kk_00054E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t step;

    if (rd8(m, a5 + 0x13C6u) == 0u) {              /* 0x00054E..0x000552 */
        wr8(m, a5 + 0x13C7u, 0u);                                  /* 0x000554 sf.b $13c7(a5) */
        r->a[7] += 4u;                                             /* 0x000558 rts */
        return 0;
    }

    step = rd8(m, a5 + 0x13C7u);                   /* 0x00055A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | step;

    if (step == 0u) {                              /* 0x00055E */
        push_word(m, r, 0x0215u);                  /* 0x000560 */
        push_long(m, r, 0x0000056Au);              /* 0x000564 */
        if (sKk_096D22(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x00056A ; 0x00056C bra.b $5de */
    } else if (step == 2u) {                       /* 0x00056E..0x000572 */
        uint32_t a0;
        wr8(m, 0x00C00488u, 0u);                   /* 0x000574..0x00057A */
        wr32(m, 0x00C00480u, 0u);                  /* 0x00057C..0x000582 */
        a0 = 0x00C00000u;                          /* 0x000584 */
        for (uint32_t i = 0u; i < 256u; i++) {     /* 0x00058A..0x000590 */
            wr32(m, a0, 0u);
            a0 += 4u;
        }
        r->d[0] = set_word(r->d[0], 0xFFFFu);
        r->a[0] = 0x00C007F8u;                     /* 0x000594 */
        wr32(m, 0x00C007F8u, 0u);                  /* 0x00059A ; 0x00059C bra.b $5de */
    } else if (step == 0xB6u) {                    /* 0x00059E..0x0005A2 */
        push_long(m, r, 0x000005A8u);              /* 0x0005A4 */
        sKk_004F36(m, r);
        push_word(m, r, 0x0000u);                  /* 0x0005A8 */
        push_long(m, r, 0x000005B2u);              /* 0x0005AC */
        if (sKk_096D22(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x0005B2 */
        push_word(m, r, 0x0213u);                  /* 0x0005B4 */
        push_long(m, r, 0x000005BEu);              /* 0x0005B8 */
        if (sKk_096D22(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x0005BE ; 0x0005C0 bra.b $5de */
    } else if (step == 0xF2u) {                    /* 0x0005C2..0x0005C6 */
        push_word(m, r, 0x0214u);                  /* 0x0005C8 */
        push_long(m, r, 0x000005D2u);              /* 0x0005CC */
        if (sKk_096D22(m, r) < 0)
            return -1;
        r->a[7] += 2u;                             /* 0x0005D2 */
        wr8(m, a5 + 0x13C6u, 0u);                  /* 0x0005D4 */
        wr8(m, a5 + 0x13C7u, 0u);                  /* 0x0005D8 */
        r->a[7] += 4u;                             /* 0x0005DC rts */
        return 0;
    }

    wr8(m, a5 + 0x13C7u, (uint8_t)(step + 1u));    /* 0x0005DE */
    r->a[7] += 4u;                                 /* 0x0005E2 rts */
    return 0;
}
