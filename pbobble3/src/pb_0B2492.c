/* ROM 0x0B2492: step falling/arcing slot at A0 (wait timer in +1/+3, then apply Y velocity table and 0x0B4E1C). */
#include "pb_auto.h"

/* ROM 0x0B4E1C: integrate fixed-point 4-bit fractional X (+8/+9 -> +0xC) and Y (+0xA/+0xB -> +0xE) velocities. */
static int sub_0B4E1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0;
    uint32_t d1;
    uint8_t vx = rd8(m, a0 + 8u);
    uint8_t vy;

    d0 = (uint32_t)(vx & 0x7Fu);                    /* 0x0B4E26..0x0B4E2E / 0x0B4E4A..0x0B4E52 */
    d1 = (uint32_t)rd8(m, a0 + 9u);                 /* 0x0B4E32 / 0x0B4E56 */
    if ((vx & 0x80u) == 0u) {                       /* 0x0B4E1C..0x0B4E22 btst.b #$7, $8(a0) ; bne.w $b4e4a */
        d1 = (uint16_t)(d0 + d1);                   /* 0x0B4E36 add.w d0, d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0x0Fu);     /* 0x0B4E38..0x0B4E3A move.b d1, d0 ; andi.b #$f, d0 */
        wr8(m, a0 + 9u, (uint8_t)d0);               /* 0x0B4E3E move.b d0, $9(a0) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4); /* 0x0B4E42 lsr.w #$4, d1 */
        wr16(m, a0 + 12u, (uint16_t)(rd16(m, a0 + 12u) + (uint16_t)d1)); /* 0x0B4E44 add.w d1, $c(a0) */
    } else {
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d1 + d0); /* 0x0B4E5A add.w d1, d0 */
        d1 = (d1 & 0xFFFFFF00u) | (d0 & 0xFFu);     /* 0x0B4E5C move.b d0, d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d0 & 0x0Fu);     /* 0x0B4E5E andi.b #$f, d0 */
        wr8(m, a0 + 9u, (uint8_t)d0);               /* 0x0B4E62 move.b d0, $9(a0) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4); /* 0x0B4E66 lsr.w #$4, d1 */
        wr16(m, a0 + 12u, (uint16_t)(rd16(m, a0 + 12u) - (uint16_t)d1)); /* 0x0B4E68 sub.w d1, $c(a0) */
    }

    vy = rd8(m, a0 + 10u);
    d0 = (uint32_t)(vy & 0x7Fu);                    /* 0x0B4E76..0x0B4E7E / 0x0B4E9A..0x0B4EA2 */
    d1 = (uint32_t)rd8(m, a0 + 11u);                /* 0x0B4E82 / 0x0B4EA6 */
    if ((vy & 0x80u) == 0u) {                       /* 0x0B4E6C..0x0B4E72 btst.b #$7, $a(a0) ; bne.w $b4e9a */
        d1 = (uint16_t)(d0 + d1);                   /* 0x0B4E86 add.w d0, d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0x0Fu);     /* 0x0B4E88..0x0B4E8A move.b d1, d0 ; andi.b #$f, d0 */
        wr8(m, a0 + 11u, (uint8_t)d0);              /* 0x0B4E8E move.b d0, $b(a0) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4); /* 0x0B4E92 lsr.w #$4, d1 */
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) + (uint16_t)d1)); /* 0x0B4E94 add.w d1, $e(a0) */
    } else {
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d1 + d0); /* 0x0B4EAA add.w d1, d0 */
        d1 = (d1 & 0xFFFFFF00u) | (d0 & 0xFFu);     /* 0x0B4EAC move.b d0, d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d0 & 0x0Fu);     /* 0x0B4EAE andi.b #$f, d0 */
        wr8(m, a0 + 11u, (uint8_t)d0);              /* 0x0B4EB2 move.b d0, $b(a0) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 >> 4); /* 0x0B4EB6 lsr.w #$4, d1 */
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) - (uint16_t)d1)); /* 0x0B4EB8 sub.w d1, $e(a0) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                  /* 0x0B4EBC rts */
    return 0;
}

int Pb_0B2492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint8_t t;

    if (rd8(m, a0 + 2u) == 0x20u) {                 /* 0x0B2492..0x0B2498 cmpi.b #$20, $2(a0) ; beq.w $b250e */
        r->a[7] += 4u;
        return 0;
    }

    if ((rd8(m, a0 + 0u) & 0x40u) == 0u) {          /* 0x0B249C..0x0B24A0 btst.b #$6, (a0) ; bne.b $b24ca */
        uint8_t lo = (uint8_t)(rd8(m, a0 + 1u) & 0x0Fu); /* 0x0B24A2..0x0B24A6 */
        d0 = (d0 & 0xFFFFFF00u) | lo;
        if (lo != 0u || rd8(m, a0 + 3u) != 0u) {    /* 0x0B24AA..0x0B24B0 */
            t = rd8(m, a0 + 3u);
            wr8(m, a0 + 3u, (uint8_t)(t - 1u));     /* 0x0B24B2 subq.b #$1, $3(a0) */
            if (t == 0u) {                          /* 0x0B24B6 bcc.b $b250e */
                d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((d0 & 0xFFu) - 1u); /* 0x0B24B8 subq.b #$1, d0 */
                wr8(m, a0 + 1u, (uint8_t)((rd8(m, a0 + 1u) & 0xF0u) | (d0 & 0xFFu))); /* 0x0B24BA..0x0B24C0 */
            }
            r->d[0] = d0;
            r->a[7] += 4u;                          /* 0x0B250E rts */
            return 0;
        }
        wr8(m, a0 + 0u, (uint8_t)(rd8(m, a0 + 0u) | 0x40u)); /* 0x0B24C6 bset.b #$6, (a0) */
    }

    r->a[1] = 0x000B2510u;                          /* 0x0B24CA lea.l $b2510.l, a1 */
    t = rd8(m, a0 + 3u);                            /* 0x0B24D0..0x0B24D2 moveq #$0, d0 ; move.b $3(a0), d0 */
    wr8(m, a0 + 10u, rd8(m, 0x000B2510u + t));      /* 0x0B24D6 move.b (a1, d0.w), $a(a0) */
    t = (uint8_t)(t + 1u);                          /* 0x0B24DC addi.b #$1, $3(a0) */
    if (t >= 0x3Fu) {                               /* 0x0B24E2..0x0B24E8 cmpi.b #$3f, $3(a0) ; bcs.b $b24f0 */
        t = 0x3Fu;                                  /* 0x0B24EA move.b #$3f, $3(a0) */
    }
    wr8(m, a0 + 3u, t);
    wr8(m, a0 + 8u, 0u);                            /* 0x0B24F0 move.b #$0, $8(a0) */

    r->d[0] = t;
    push_long(m, r, 0x000B24FCu);                   /* 0x0B24F6 jsr $b4e1c.l */
    sub_0B4E1C(m, r);

    if (rd16(m, a0 + 14u) >= 0x00E0u) {             /* 0x0B24FC..0x0B2502 cmpi.w #$e0, $e(a0) ; bcs.b $b250e */
        wr8(m, a0 + 0u, 0u);                        /* 0x0B2504 clr.b (a0) */
        wr8(m, a0 + 1u, 0u);                        /* 0x0B2506 clr.b $1(a0) */
        wr8(m, a0 + 2u, 0u);                        /* 0x0B250A clr.b $2(a0) */
    }

    r->a[7] += 4u;                                  /* 0x0B250E rts */
    return 0;
}
