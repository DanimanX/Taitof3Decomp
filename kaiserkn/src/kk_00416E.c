/* ROM 0x00416E: set transition flag A5+0x13C8, set fade counters D7=0xB3/D6=0x3B, and call 0x004F78 to display counter hex byte in text VRAM via 0x002362 and yield 1 frame via jsr $A86. */
#include "kk_auto.h"

/* ROM 0x002362: write 2 ASCII hex digits of D0.b (with high byte of D6.w) backwards to -(A0). */
static void sKk_002362(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d5w = 1u;                                             /* 0x002366 move.w #$1, d5 */
    uint32_t d4 = r->d[0];                                         /* 0x00236A move.l d0, d4 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];

    r->a[7] -= 8u;                                                 /* 0x002362 movem.l d4-d5, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);

    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(((d4 & 0xFFFFu) << 8) | ((d4 & 0xFFFFu) >> 8)); /* 0x00236C..0x00236E rol.w #$8, d4 ; bra.b $237a */
    for (;;) {
        uint16_t d4w = (uint16_t)d4;
        uint8_t ch;
        d4w = (uint16_t)((d4w << 4) | (d4w >> 12));                /* 0x00237A rol.w #$4, d4 */
        d4 = (d4 & 0xFFFF0000u) | d4w;
        ch = (uint8_t)((d4w & 0x0Fu) + 0x30u);                     /* 0x00237C..0x002382 */
        if (ch >= 0x3Au) {                                         /* 0x002386..0x00238C cmpi.b #$3a, d6 ; bcs.b $238e ; addq.b #$7, d6 */
            ch = (uint8_t)(ch + 7u);
        }
        d6 = (d6 & 0xFFFFFF00u) | ch;
        a0 -= 2u;                                                  /* 0x00238E move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
        d5w = (uint16_t)(d5w - 1u);                                /* 0x002390 dbra d5, $237a */
        if (d5w == 0xFFFFu) {
            break;
        }
    }

    r->d[6] = d6;
    r->a[0] = a0;
    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002394 movem.l (a7)+, d4-d5 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                                 /* 0x002398 rts */
}

/* ROM 0x004F78: first iteration of fade wait loop (optionally calling Kk_00A878), writes (D7+D6+2).b as 2 hex digits at 0x61C39A, then yields 1 frame via jsr $A86. */
static int sKk_004F78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    if (rd16(m, a5 - 0x1E8Cu) != 0u) {                             /* 0x004F78..0x004F7C tst.w -$1e8c(a5) ; beq.b $4f84 */
        push_long(m, r, 0x00004F84u);                              /* 0x004F7E jsr $a878.l */
        if (Kk_00A878(m, r) < 0) {
            return -1;
        }
    }

    d0w = (uint16_t)((uint16_t)r->d[7] + (uint16_t)r->d[6] + 2u);  /* 0x004F84..0x004F88 */
    r->d[0] = set_word(r->d[0], d0w);

    r->a[7] -= 8u;                                                 /* 0x004F8A movem.l d6/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[6]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    r->d[6] = set_word(r->d[6], 0x8F00u);                          /* 0x004F8E move.w #$8f00, d6 */
    r->a[0] = 0x0061C39Au;                                         /* 0x004F92 lea.l $61c39a.l, a0 */
    push_long(m, r, 0x00004F9Cu);                                  /* 0x004F98 jsr $2362.w */
    sKk_002362(m, r);

    r->d[6] = rd32(m, r->a[7] + 0u);                               /* 0x004F9C movem.l (a7)+, d6/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    push_word(m, r, 0x0001u);                                      /* 0x004FA0 move.w #$1, -(a7) */
    push_long(m, r, 0x00004FA8u);                                  /* 0x004FA4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* helper copies from kk_00054E.c */
/* 0x004F66: clamp D0.b (signed) into [0, 0x3F]; moveq clears high bits. */
static void sKk_004F66(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b = (uint8_t)r->d[0];
    (void)m;

    if ((int8_t)b < 0)                             /* 0x004F66..0x004F68 */
        r->d[0] = 0u;                              /* 0x004F74 */
    else if (b > 0x3Fu)                            /* 0x004F6A..0x004F6E */
        r->d[0] = 0x3Fu;                           /* 0x004F70 */
    r->a[7] += 4u;                                 /* 0x004F72 rts */
}

/* 0x004F36: write attenuated volume bytes to sound DPRAM 0xC007F8..0xC007FB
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

/* 0x096D22: enqueue a sound command into DPRAM 0xC00000 ring buffer. */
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
                return -1;                         /* other kinds: not used by the ids 0, 0x213 and 0x214 */ /* not counted: impossible, every sound id this file plays is of a kind handled above */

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

static int play(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t next)
{
    push_word(m, r, id);
    push_long(m, r, next);
    if (sKk_096D22(m, r) < 0) return -1;
    r->a[7] += 2u;
    return 0;
}

/* Entries: 0x00416E, 0x004FA8 (after the yield inside 0x004F78), 0x00417E and 0x0041A4 (where 0x004F78
 * returns to) and 0x0041C6 (idle loop). Exits: r->pc = 0x000A86, or 0x004224 (next part of the task). */
int Kk_00416E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x004FA8u: goto L_004FA8;
    case 0x00417Eu: goto L_00417E;
    case 0x0041A4u: goto L_0041A4;
    case 0x0041C6u: goto L_0041C6;
    default: break;
    }

    wr8(m, a5 + 0x13C8u, 0xFFu);                                   /* 0x00416E st.b $13c8(a5) */
    r->d[7] = set_word(r->d[7], 0x00B3u);                          /* 0x004172 move.w #$b3, d7 */
    r->d[6] = set_word(r->d[6], 0x003Bu);                          /* 0x004176 move.w #$3b, d6 */
    push_long(m, r, 0x00417Eu);                                    /* 0x00417A jsr $4f78(pc) */
    return sKk_004F78(m, r);

L_004FA8:
    r->a[7] += 2u;                                                 /* 0x004FA8 addq.l #$2,a7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    if ((uint16_t)r->d[7] != 0xFFFFu)                              /* 0x004FAA dbra d7,$4f78 */
        return sKk_004F78(m, r);
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x004FAE rts */
    if (r->pc == 0x0041A4u) goto L_0041A4;
    if (r->pc != 0x00417Eu) return -1;

L_00417E:
    push_long(m, r, 0x004182u);                                    /* 0x00417E jsr $4f36(pc): sound volume */
    sKk_004F36(m, r);
    if (play(m, r, 0u, 0x00418Cu) < 0) return -1;                  /* 0x004182, 0x004186, 0x00418C */
    if (play(m, r, 0x213u, 0x004198u) < 0) return -1;              /* 0x00418E, 0x004192, 0x004198 */
    r->d[6] = 0xFFFFFFFFu;                                         /* 0x00419A moveq #$ff,d6 */
    r->d[7] = set_word(r->d[7], 0x3Bu);                            /* 0x00419C move.w #$3b,d7 */
    push_long(m, r, 0x0041A4u);                                    /* 0x0041A0 jsr $4f78(pc) */
    return sKk_004F78(m, r);

L_0041A4:
    if (play(m, r, 0x214u, 0x0041AEu) < 0) return -1;              /* 0x0041A4, 0x0041A8, 0x0041AE */
    if (rd8(m, a5 + 0x314Au) != 0u) {                              /* 0x0041B0, 0x0041B4 */
        push_long(m, r, 0x0041BAu);                                /* 0x0041B6 jsr $2640.w */
        if (Kk_002640(m, r) < 0) return -1;
        wr8(m, a5 + 0x13C8u, 0u);                                  /* 0x0041BA sf.b $13c8(a5) */
        goto L_0041BE;
    }
    wr8(m, a5 + 0x1398u, 1u);                                      /* 0x0041CA move.b #$1,$1398(a5) */
    wr8(m, a5 + 0x13C8u, 0u);                                      /* 0x0041D0 sf.b $13c8(a5) */
    push_long(m, r, 0x0041D8u);                                    /* 0x0041D4 jsr $2640.w */
    if (Kk_002640(m, r) < 0) return -1;
    wr8(m, a5 + 0x1399u, 0u);                                      /* 0x0041D8 sf.b $1399(a5) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3156u) & 3u);       /* 0x0041DC, 0x0041E0 */
    wr16(m, a5 + 0x13BCu, (uint16_t)r->d[0]);                      /* 0x0041E4 move.w d0,$13bc(a5) */
    wr16(m, a5 + 0x13BEu, 0u);                                     /* 0x0041E8 clr.w $13be(a5) */
    wr16(m, a5 + 0x13C0u, 0u);                                     /* 0x0041EC clr.w $13c0(a5) */
    wr8(m, a5 + 0x139Bu, 0u);                                      /* 0x0041F0 sf.b $139b(a5) */
    wr8(m, a5 + 0x139Cu, 0u);                                      /* 0x0041F4 sf.b $139c(a5) */
    wr16(m, a5 + 0x139Eu, 0u);                                     /* 0x0041F8 clr.w $139e(a5) */
    wr16(m, a5 + 0x13A0u, 0u);                                     /* 0x0041FC clr.w $13a0(a5) */
    wr8(m, a5 + 0x45B0u, 0u);                                      /* 0x004200 sf.b $45b0(a5) */
    wr8(m, a5 + 0x45B2u, 0u);                                      /* 0x004204 sf.b $45b2(a5) */
    wr8(m, a5 + 0x13CFu, 0u);                                      /* 0x004208 sf.b $13cf(a5) */
    wr32(m, a5 + 0x13C2u, 0u);                                     /* 0x00420C clr.l $13c2(a5) */
    wr16(m, 0x4130C0u, 0u);                                        /* 0x004210 clr.w $4130c0.l */
    wr32(m, a5 + 0x13B0u, 0x000186A0u);                            /* 0x004216 move.l #$186a0,$13b0(a5): high score 100000 */
    push_long(m, r, 0x004224u);                                    /* 0x00421E jsr $6f6b4.l */
    if (Kk_06F6B4(m, r) < 0) return -1;
    r->pc = 0x004224u;
    return 0;

L_0041C6:
    r->a[7] += 2u;                                                 /* 0x0041C6, 0x0041C8 */
L_0041BE:
    push_word(m, r, 1u);                                           /* 0x0041BE move.w #$1,-(a7) */
    push_long(m, r, 0x0041C6u);                                    /* 0x0041C2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
