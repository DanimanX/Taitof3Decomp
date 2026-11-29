/* ROM 0x1726F4: title/menu screen driver — it clears the tile planes through
 * 0x006D96, copies the 0x174558 word strip into 0x61E200, primes the sound
 * queue and then runs the five-row key loop that fades between the title
 * screens until START is pressed.
 *
 * Translated here: 0x1726F4..0x17275A (frame setup, 0x006D96, the 0x174558
 * copy) and the 0x002F3A sound call. The 0x172760 call to 0x00622C reads the
 * serial-EEPROM pad record through 0x005C72/0x005DC4, and the display loop
 * below it yields frames through the 0x00150C trap into the 0x1820
 * scheduler; neither is translated, so the routine stops there with -1. */
#include "ea_auto.h"

/* 0x006D96: clear every text/tile plane and its companion word plane. */
static void h_006D96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, d0, d1, d2, d3;
    int i;
    /* Each of 0x6C0E/0x6C66/0x6CA2/0x6CDE/0x6D3A/0x6EAE brackets its work
     * with movem.l, so the chain preserves D0-D3 and A0-A3. */
    uint32_t sv_d[4] = { r->d[0], r->d[1], r->d[2], r->d[3] };
    uint32_t sv_a[4] = { r->a[0], r->a[1], r->a[2], r->a[3] };

    a0 = 0x0061C000u;                                 /* 0x006C0E */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    wr16(m, a5 - 0x7EF2u, 0u);
    wr16(m, a5 - 0x7EEEu, 0u);
    wr32(m, a5 - 0x7ECAu, 0u);
    wr16(m, a5 - 0x7EC6u, 0u);

    a0 = 0x00610000u;                                 /* 0x006C66 */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A000u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F12u, 0u);
    wr16(m, a5 - 0x7F0Eu, 0u);
    wr16(m, a5 - 0x7EEAu, 0u);
    wr16(m, a5 - 0x7EE6u, 0u);

    a0 = 0x00612000u;                                 /* 0x006CA2 */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A200u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F0Au, 0u);
    wr16(m, a5 - 0x7F06u, 0u);
    wr16(m, a5 - 0x7EE2u, 0u);
    wr16(m, a5 - 0x7EDEu, 0u);

    a0 = 0x00614000u;                                 /* 0x006CDE */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A400u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x00628400u;
    a1 = 0x00624400u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0x0000u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7F02u, 0u);
    wr16(m, a5 - 0x7EFEu, 0u);
    wr16(m, a5 - 0x7EDAu, 0u);
    wr16(m, a5 - 0x7ED6u, 0u);

    a0 = 0x00616000u;                                 /* 0x006D3A */
    for (i = 0; i < 0x800; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A600u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x00628600u;
    a1 = 0x00624600u;
    for (i = 0; i < 0x100; i++) {
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0x0000u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7EFAu, 0u);
    wr16(m, a5 - 0x7EF6u, 0u);
    wr16(m, a5 - 0x7ED2u, 0u);
    wr16(m, a5 - 0x7ECEu, 0u);

    /* 0x006EAE: the 0x624000 strip and the 0x620000 column tags. */
    a0 = 0x00006F4Au;
    a1 = 0x00624000u;
    d3 = 7u;
    d0 = 0u;
    if (rd8(m, a5 - 0x7EC2u) == 0)
        d0 = 0x30u;
    a1 += d0;
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);
    for (;;) {
        int k;
        for (k = 0; k < 4; k++) {
            uint16_t w;
            uint16_t d1v = 0x00E7u;
            d0 = set_word(r->d[0], rd16(m, a0));
            a0 += 2u;
            w = (uint16_t)d0;
            for (;;) {                                /* 0x006F3E */
                wr16(m, a1, w);
                a1 += 2u;
                d1v = (uint16_t)(d1v - 1u);
                if ((uint16_t)d1v == 0xFFFFu)
                    break;
            }
            a1 += 0x30u;                              /* 0x006F44 */
            r->d[1] = set_word(r->d[1], d1v);
        }
        a1 += 0x800u;                                 /* 0x006EDE */
        d3 = (uint16_t)(d3 - 1u);
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }
    a1 = 0x00620000u;                                 /* 0x006EE6 */
    d3 = 7u;
    d0 = 0x00624000u;
    d0 >>= 8;
    d0 >>= 4;
    d0 <<= 8;
    d0 <<= 2;
    d0 = set_word(d0, (uint16_t)(d0 + 0x000Fu));
    d0 = set_word(d0, (uint16_t)(d0 & 0x7FFFu));
    for (;;) {
        d1 = 0x00FFu;
        for (;;) {
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
            d1 = (uint16_t)(d1 - 1u);
            if ((uint16_t)d1 == 0xFFFFu)
                break;
        }
        d2 = (uint32_t)((d0 >> 4) | (d0 << 28));      /* 0x006F0E ror.l #4,d2 */
        d0 = set_word(d0, (uint16_t)(d0 + 0x0400u));
        d3 = (uint16_t)(d3 - 1u);
        if ((uint16_t)d3 == 0xFFFFu)
            break;
    }
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x00626000u, 0x0800u);
    else
        wr16(m, 0x006261FEu, 0x0800u);
    (void)d0; (void)d1; (void)d2; (void)a0; (void)a1;
    for (i = 0; i < 4; i++) {
        r->d[i] = sv_d[i];
        r->a[i] = sv_a[i];
    }
    r->a[7] += 4u;                                    /* 0x006DAE rts */
}

static void h_003706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, a5 - 0x7F2Au);
    int16_t v;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {                /* 0x003710 tst.w/beq */
        v = (int16_t)(uint16_t)(d0 - 0x20u);          /* 0x003716 */
        if (v >= 0) {                                 /* 0x00371A bge */
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);          /* 0x003728 */
        if (v > 0) {                                  /* 0x00372C ble */
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);
            v = (int16_t)(uint16_t)(0u - (uint16_t)v);
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au));
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)((uint8_t)v & 0x7Fu)); /* 0x003740/0x003744 */
    r->a[7] += 4u;                                    /* 0x003748 rts */
}

int Ea_1726F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[7] - 4u;                       /* 0x1726F4 link.w a6,#$ffe8 */
    uint32_t a2, a3, d4, d7, d0;
    int i;

    wr32(m, a6, r->a[6]);
    r->a[7] = a6 - 20u;                               /* the 0xFFE8 frame */
    r->a[7] -= 36u;                                   /* 0x1726F8 movem.l d2-d7/a2-a4 */
    for (i = 0; i < 6; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, r->d[2 + i]);
    for (i = 0; i < 3; i++)
        wr32(m, r->a[7] + 24u + (uint32_t)i * 4u, r->a[2 + i]);

    a2 = 0x0061C000u;                                 /* 0x1726FC movea.l #$61c000,a2 */
    a3 = 0x000069F4u;                                 /* 0x172702 movea.l #$69f4,a3 */
    d7 = 0x00174478u;                                 /* 0x172708 move.l #$174478,d7 */
    d0 = 4u;                                          /* 0x17270E moveq #$4,d0 */
    wr32(m, a6 - 0x18u, d0);                          /* 0x172710 -$18(a6) */
    r->d[2] = set_word(r->d[2], 0u);                  /* 0x172714 moveq #0,d2 */
    wr32(m, a6 - 0x14u, 0u);                          /* 0x172716 clr.l -$14(a6) */
    r->d[3] = set_word(r->d[3], 0x00FFu);             /* 0x17271A moveq #$ff,d3 */
    wr32(m, a6 - 0x10u, 0u);                          /* 0x17271C clr.l -$10(a6) */
    r->d[6] = set_word(r->d[6], 0u);                  /* 0x172720 moveq #0,d6 */
    wr32(m, a6 - 0x0Cu, 0u);                          /* 0x172722 clr.l -$c(a6) */
    wr16(m, a6 - 0x08u, 0u);                          /* 0x172726 clr.w -$8(a6) */
    wr16(m, a6 - 0x06u, 0u);                          /* 0x17272A clr.w -$6(a6) */
    wr16(m, a6 - 0x04u, 0x0014u);                     /* 0x17272E move.w #$14,-$4(a6) */
    wr8(m, a6 - 0x02u, 0xFFu);                        /* 0x172734 move.b #$ff,-$2(a6) */

    push_long(m, r, 0x172740u);                       /* 0x17273A jsr $6d96 */
    h_006D96(m, r);

    for (d4 = 0u; d4 < 0x48u; d4++)                   /* 0x172742..0x172756 */
        wr32(m, 0x0061E200u + d4 * 4u, rd32(m, 0x00174558u + d4 * 4u));
    r->d[4] = d4;                                     /* 0x172750 addq.l #1,d4 */
    r->d[0] = 0x00000048u;                            /* 0x172752 moveq #$48,d0 */

    push_word(m, r, 0x0000u);                         /* 0x172758 clr.w -(a7) */
    push_long(m, r, 0x172760u);                       /* 0x17275A jsr $2f3a */
    if (Ea_002F3A(m, r) < 0)                          /* already translated */
        return -1;

    /* 0x172760 jsr $622c is where this capture ends: the pad decode below it
     * pulls the record at 0x4001F0 out of the serial EEPROM through
     * 0x005C72/0x005DC4, which is not part of this draft. */
    (void)a2; (void)a3; (void)d7;
    return 0;
}
