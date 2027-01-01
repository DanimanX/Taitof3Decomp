/* ROM 0x09999C: draw 4-quadrant continue-frame sprite (table 0x099A76[frame/3]), spawning 64 burst particles at frame 6 via 0x09985E, and advance state to 0x099A56 or clear (A6) on table end. */
#include "pb_auto.h"

/* partial 0x000F1E: advance LCG PRNG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped long in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);                     /* 0x000F1E move.l -$250a(a5), d0 */

    d0 = (uint32_t)((int32_t)d0 * 7);               /* 0x000F22 muls.l #$7, d0 */
    d0 += 5u;                                       /* 0x000F2A addq.l #$5, d0 */
    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 << 16) | (d0 >> 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0998F6: initialize radial burst particle object A4 from speed D0.w, pos (D1.w, D2.w), angle D3.b, sprite ptr A0. */
static int sub_0998F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = 0x0000A65Cu;
    uint16_t d0w = (uint16_t)((uint16_t)r->d[0] + 3u); /* 0x0998F6 addq.w #$3, d0 */
    int32_t d0s = (int32_t)(int16_t)d0w;            /* 0x0998F8 ext.l d0 */
    uint16_t d3w = (uint16_t)(int16_t)(int8_t)r->d[3]; /* 0x0998FA ext.w d3 */
    uint16_t d4w;
    uint32_t d3, d4;

    d3w = (uint16_t)(d3w << 2);                     /* 0x0998FC..0x0998FE add.w d3, d3 ; add.w d3, d3 */
    d4w = (uint16_t)(d3w - 0x0100u);                /* 0x099900..0x099902 move.w d3, d4 ; subi.w #$100, d4 */

    d4 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d4w); /* 0x099906..0x09990C lea $a65c.l,a1 ; move.l (a1,d4.w),d4 */
    d3 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d3w); /* 0x099910 move.l (a1,d3.w),d3 */
    d3 = (uint32_t)((int32_t)d3 * d0s);             /* 0x099914 muls.l d0, d3 */
    d4 = (uint32_t)((int32_t)d4 * d0s);             /* 0x099918 muls.l d0, d4 */

    wr16(m, a4 + 0x08u, (uint16_t)r->d[1]);         /* 0x09991C move.w d1, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[2]);         /* 0x099920 move.w d2, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x099924 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x099928 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, d3);                        /* 0x09992C move.l d3, $10(a4) */
    wr32(m, a4 + 0x14u, d4);                        /* 0x099930 move.l d4, $14(a4) */
    wr32(m, a4 + 0x1Cu, r->a[0]);                   /* 0x099934 move.l a0, $1c(a4) */
    wr32(m, r->a[6], 0x00099940u);                  /* 0x099938 move.l #$99940, (a6) */

    r->d[0] = (uint32_t)d0s;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x09993E rts */
    return 0;
}

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke sub_0998F6. */
static int sub_08A49C_0998F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (target == 0x000998F6u) {
                sub_0998F6(m, r);
            } else {
                return -1;                          /* (no capture reaches it yet, not counted) */
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;                                  /* (no capture reaches it yet, not counted) */
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

/* ROM 0x09985E: spawn 64 radial burst particle objects (0x0998F6) using PRNG 0x000F1E and sin/cos table 0x00A65C. */
static int sub_09985E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = 0x003Fu;                         /* 0x09985E move.w #$3f, d7 */

    r->d[7] = set_word(r->d[7], d7w);

    for (;;) {
        uint16_t d1w = (uint16_t)(d7w << 4);        /* 0x099862..0x099864 move.w d7, d1 ; lsl.w #$4, d1 */
        uint16_t d0w, d2w;
        uint32_t d0, d1, d2;
        uint32_t a0;

        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x0009986Cu);               /* 0x099866 jsr $f1e.l */
        sub_000F1E(m, r);

        d0w = (uint16_t)(((uint16_t)r->d[0] & 7u) - 4u); /* 0x09986C..0x099870 andi.w #$7, d0 ; subq.w #$4, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d1w = (uint16_t)(d1w + d0w);                /* 0x099872 add.w d0, d1 */
        r->d[3] = set_word(r->d[3], d1w);           /* 0x099874 move.w d1, d3 */

        d1w = (uint16_t)(int16_t)(int8_t)d1w;       /* 0x099876 ext.w d1 */
        d1w = (uint16_t)(d1w << 2);                 /* 0x099878..0x09987A add.w d1, d1 ; add.w d1, d1 */
        d2w = (uint16_t)(d1w - 0x0100u);            /* 0x09987C..0x09987E move.w d1, d2 ; subi.w #$100, d2 */

        a0 = 0x0000A65Cu;                           /* 0x099882 lea.l $a65c.l, a0 */
        d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x099888 move.l (a0, d2.w), d2 */
        d1 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x09988C move.l (a0, d1.w), d1 */
        r->a[0] = a0;
        r->d[1] = d1;
        r->d[2] = d2;

        push_long(m, r, 0x00099896u);               /* 0x099890 jsr $f1e.l */
        sub_000F1E(m, r);
        d0w = (uint16_t)(r->d[0] & 0x1Fu);          /* 0x099896 andi.w #$1f, d0 */
        d0 = (uint32_t)(int32_t)(int16_t)d0w;       /* 0x09989A ext.l d0 */
        d0w = (uint16_t)(d0w + 0x10u);              /* 0x09989C addi.w #$10, d0 */
        d0 = set_word(d0, d0w);
        r->d[0] = d0;
        d1 = (uint32_t)((int32_t)d1 * (int32_t)d0); /* 0x0998A0 muls.l d0, d1 */
        r->d[1] = d1;

        push_long(m, r, 0x000998AAu);               /* 0x0998A4 jsr $f1e.l */
        sub_000F1E(m, r);
        d0w = (uint16_t)(r->d[0] & 0x1Fu);          /* 0x0998AA andi.w #$1f, d0 */
        d0 = (uint32_t)(int32_t)(int16_t)d0w;       /* 0x0998AE ext.l d0 */
        r->d[0] = d0;
        d2 = (uint32_t)((int32_t)d2 * (int32_t)d0); /* 0x0998B0 muls.l d0, d2 */

        d1 = (d1 << 16) | (d1 >> 16);               /* 0x0998B4 swap d1 */
        d2 = (d2 << 16) | (d2 >> 16);               /* 0x0998B6 swap d2 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x00A0u)); /* 0x0998B8 addi.w #$a0, d1 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x0074u)); /* 0x0998BC addi.w #$74, d2 */
        r->d[1] = d1;
        r->d[2] = d2;

        push_long(m, r, 0x000998C6u);               /* 0x0998C0 jsr $f1e.l */
        sub_000F1E(m, r);
        d0w = (uint16_t)(r->d[0] & 3u);             /* 0x0998C6 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = rd32(m, 0x000998E6u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0998CA..0x0998D0 movea.l $998e6(pc,d0.w*4),a0 ; nop ; nop */

        push_long(m, r, 0x000998F6u);               /* 0x0998D2 move.l #$998f6, -(a7) */
        push_long(m, r, 0x000998DEu);               /* 0x0998D8 jsr $8a49c.l */
        sub_08A49C_0998F6(m, r);
        r->a[7] += 4u;                              /* 0x0998DE addq.w #$4, a7 */

        d7w = (uint16_t)(d7w - 1u);                 /* 0x0998E0 dbra d7, $99862 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x0998E4 rts */
    return 0;
}

int Pb_09999C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0;
    uint16_t q, rem;
    int rc;

    switch (r->pc) {
    case 0x000999A2u:
        goto L_0999A2;
    default:
        break;
    }

    wr16(m, a4 + 0x28u, 0xFFFFu);                   /* 0x09999C move.w #$ffff, $28(a4) */
L_0999A2:
    wr16(m, a4 + 0x28u, (uint16_t)(rd16(m, a4 + 0x28u) + 1u)); /* 0x0999A2 addq.w #$1, $28(a4) */
    d0 = rd16(m, a4 + 0x28u);                       /* 0x0999A6..0x0999A8 moveq #$0, d0 ; move.w $28(a4), d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 == 6u) {                       /* 0x0999AC..0x0999B0 cmpi.w #$6, d0 ; bne.b $999be */
        push_long(m, r, d0);                        /* 0x0999B2 movem.l d0, -(a7) */
        push_long(m, r, 0x000999BAu);               /* 0x0999B6 bsr.w $9985e */
        sub_09985E(m, r);
        d0 = rd32(m, r->a[7]);                      /* 0x0999BA movem.l (a7)+, d0 */
        r->a[7] += 4u;
        r->d[0] = d0;
    }

    q = (uint16_t)(d0 / 3u);                        /* 0x0999BE divu.w #$3, d0 */
    rem = (uint16_t)(d0 % 3u);
    d0 = ((uint32_t)rem << 16) | q;
    r->a[0] = 0x00099A76u;                          /* 0x0999C2 lea.l $99a76(pc), a0 */
    d0 = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)q * 4u); /* 0x0999C6 move.l (a0, d0.w * 4), d0 */
    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x0999CA beq.w $99a5e */
        /* partial 0x099A56: tail 0x099A5E..0x099A74 */
        push_long(m, r, d0);                        /* 0x099A5E movem.l d0, -(a7) */
        wr32(m, a5 - 0x03EEu, rd32(m, a5 - 0x03EEu) | 0x00000010u); /* 0x099A62..0x099A6A move.l -$3ee(a5),d0 ; bset.b #4,d0 ; move.l d0,-$3ee(a5) */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x099A6E movem.l (a7)+, d0 */
        r->a[7] += 4u;
        wr32(m, a6, 0u);                            /* 0x099A72 clr.l (a6) */
        r->pc = rd32(m, r->a[7]);                   /* 0x099A74 rts */
        r->a[7] += 4u;
        return 0;
    }

    {
        static const struct { uint16_t flg, pal, y, x; uint32_t ret; } quads[4] = {
            { 0u, 0x01A2u, 0x0054u, 0x0060u, 0x000999EAu },
            { 2u, 0x01A2u, 0x0074u, 0x0060u, 0x00099A0Au },
            { 1u, 0x01A2u, 0x0054u, 0x00A0u, 0x00099A2Au },
            { 3u, 0x01A2u, 0x0074u, 0x00A0u, 0x00099A4Au },
        };
        int i;
        for (i = 0; i < 4; i++) {                   /* 0x0999CE..0x099A4A */
            push_word(m, r, quads[i].flg);
            push_word(m, r, quads[i].pal);
            push_word(m, r, quads[i].y);
            push_word(m, r, quads[i].x);
            push_word(m, r, 0u);
            push_long(m, r, d0);
            push_long(m, r, quads[i].ret);
            if ((rc = Pb_002A70(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 0x0Eu;
        }
    }

    wr32(m, a6, 0x00099A56u);                       /* 0x099A4E move.l #$99a56, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x099A54 rts */
    r->a[7] += 4u;
    return 0;
}
