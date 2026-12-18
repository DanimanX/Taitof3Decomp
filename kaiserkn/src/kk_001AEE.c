/* ROM 0x001AEE: mask interrupts (SR |= 0x700), reset playfields/sprites/line RAM via Kk_002640/Kk_0026BA/0x00041A, clear credit/coin lockout flags, and load initial palettes via Kk_00032E. */
#include "kk_auto.h"

/* ROM 0x000478: fill 0xE0 words at (A1)+ with D0.w and skip 0x40 bytes. */
static void sKk_000478(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t cnt = 0x00DFu;                                        /* 0x000478 move.w #$df, d1 */

    for (;;) {
        wr16(m, r->a[1], d0w);                                     /* 0x00047C move.w d0, (a1)+ */
        r->a[1] += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x00047E dbra d1, $47c */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = set_word(r->d[1], cnt);
    r->a[1] += 0x40u;                                              /* 0x000482 lea.l $40(a1), a1 */
    r->a[7] += 4u;                                                 /* 0x000486 rts */
}

/* ROM 0x00041A: initialize line RAM (0x624000) from ROM table 0x000488, text/tile RAM (0x620000), and 0x626000. */
static void sKk_00041A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 2u;                                              /* 0x000426 moveq #$2, d0 */
    uint16_t d3w = 7u;                                             /* 0x000424 moveq #$7, d3 */

    r->a[0] = 0x00000488u;                                         /* 0x00041A lea.l $488(pc), a0 */
    r->a[1] = 0x00624000u;                                         /* 0x00041E movea.l #$624000, a1 */
    if (rd8(m, a5 - 0x7EFAu) == 0u) {                              /* 0x000428..0x00042C tst.b -$7efa(a5) ; bne.b $430 */
        d0 = 0x3Eu;                                                /* 0x00042E moveq #$3e, d0 */
    }
    r->a[1] += d0;                                                 /* 0x000430 adda.l d0, a1 */
    wr16(m, a5 - 0x7EF8u, (uint16_t)d0);                           /* 0x000432 move.w d0, -$7ef8(a5) */

    for (;;) {
        r->d[0] = set_word(d0, rd16(m, r->a[0]));                 /* 0x000436 move.w (a0)+, d0 */
        r->a[0] += 2u;
        push_long(m, r, 0x0000043Au);                              /* 0x000438 bsr.b $478 */
        sKk_000478(m, r);

        r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));            /* 0x00043A move.w (a0)+, d0 */
        r->a[0] += 2u;
        push_long(m, r, 0x0000043Eu);                              /* 0x00043C bsr.b $478 */
        sKk_000478(m, r);

        r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));            /* 0x00043E move.w (a0)+, d0 */
        r->a[0] += 2u;
        push_long(m, r, 0x00000442u);                              /* 0x000440 bsr.b $478 */
        sKk_000478(m, r);

        r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));            /* 0x000442 move.w (a0)+, d0 */
        r->a[0] += 2u;
        push_long(m, r, 0x00000446u);                              /* 0x000444 bsr.b $478 */
        sKk_000478(m, r);

        d0 = r->d[0];
        r->a[1] += 0x0800u;                                        /* 0x000446 lea.l $800(a1), a1 */
        d3w = (uint16_t)(d3w - 1u);                                /* 0x00044A dbra d3, $436 */
        if (d3w == 0xFFFFu) {
            break;
        }
    }

    r->a[1] = 0x00620000u;                                         /* 0x00044E movea.l #$620000, a1 */
    d3w = 7u;                                                      /* 0x000454 moveq #$7, d3 */
    d0 = set_word(d0, 0x100Fu);                                    /* 0x000456 move.w #$100f, d0 */
    for (;;) {
        uint16_t d1w = 0x00FFu;                                    /* 0x00045A move.w #$ff, d1 */
        for (;;) {
            wr16(m, r->a[1], (uint16_t)d0);                        /* 0x00045E move.w d0, (a1)+ */
            r->a[1] += 2u;
            d1w = (uint16_t)(d1w - 1u);                            /* 0x000460 dbra d1, $45e */
            if (d1w == 0xFFFFu) {
                break;
            }
        }
        r->d[2] = (r->d[2] >> 4) | (r->d[2] << 28);                /* 0x000464 ror.l #$4, d2 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0400u));     /* 0x000466 addi.w #$400, d0 */
        d3w = (uint16_t)(d3w - 1u);                                /* 0x00046A dbra d3, $45a */
        if (d3w == 0xFFFFu) {
            r->d[1] = set_word(r->d[1], d1w);
            break;
        }
    }

    r->d[0] = d0;
    r->d[3] = set_word(0u, d3w);
    wr16(m, 0x00626000u, 0x0800u);                                 /* 0x00046E move.w #$800, $626000.l */
    r->a[7] += 4u;                                                 /* 0x000476 rts */
}

/* ROM 0x0018F2: clear bits 0 and 1 of coin-counter output shadow (A5-0x1E7A). */
static void sKk_0018F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x1E7Au;

    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x01u));                /* 0x0018F2 bclr.b #$0, -$1e7a(a5) */
    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x02u));                /* 0x0018F8 bclr.b #$1, -$1e7a(a5) */
    r->a[7] += 4u;                                                 /* 0x0018FE rts */
}

/* ROM 0x001914: clear bits 0 and 1 of coin-lockout output shadow (A5-0x1E79). */
static void sKk_001914(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x1E79u;

    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x01u));                /* 0x001914 bclr.b #$0, -$1e79(a5) */
    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x02u));                /* 0x00191A bclr.b #$1, -$1e79(a5) */
    r->a[7] += 4u;                                                 /* 0x001920 rts */
}

/* ROM 0x001942: clear bits 0..1 of coin/lockout I/O ports 0x4A0004 and 0x4A0014. */
static void sKk_001942(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, 0x004A0004u, (uint8_t)(rd8(m, 0x004A0004u) & 0xFCu));   /* 0x001942 andi.b #$fc, $4a0004.l */
    wr8(m, 0x004A0014u, (uint8_t)(rd8(m, 0x004A0014u) & 0xFCu));   /* 0x00194A andi.b #$fc, $4a0014.l */
    r->a[7] += 4u;                                                 /* 0x001952 rts */
}

int Kk_001AEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->sr |= 0x0700u;                                              /* 0x001AEE ori.w #$700, sr */

    push_long(m, r, 0x00001AF8u);                                  /* 0x001AF2 jsr $2640.l */
    if (Kk_002640(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00001AFEu);                                  /* 0x001AF8 jsr $26ba.l */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00001B02u);                                  /* 0x001AFE jsr $41a.w */
    sKk_00041A(m, r);

    wr8(m, a5 + 0x1398u, 0u);                                      /* 0x001B02 sf.b $1398(a5) */
    wr8(m, a5 + 0x13C8u, 0u);                                      /* 0x001B06 sf.b $13c8(a5) */

    push_long(m, r, 0x00001B0Eu);                                  /* 0x001B0A jsr $18f2(pc) */
    sKk_0018F2(m, r);

    push_long(m, r, 0x00001B12u);                                  /* 0x001B0E jsr $1914(pc) */
    sKk_001914(m, r);

    push_long(m, r, 0x00001B16u);                                  /* 0x001B12 jsr $1942(pc) */
    sKk_001942(m, r);

    push_long(m, r, r->a[4]);                                      /* 0x001B16 movem.l d3/a3-a4, -(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->d[3]);
    push_long(m, r, 0x00001B1Eu);                                  /* 0x001B1A jsr $32e.w */
    if (Kk_00032E(m, r) < 0) {
        return -1;
    }
    r->d[3] = rd32(m, r->a[7]);                                    /* 0x001B1E movem.l (a7)+, d3/a3-a4 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                                 /* 0x001B22 rts */
    return 0;
}
