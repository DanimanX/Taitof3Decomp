/* ROM 0x002640: clear all playfield/tilemap/line/text VRAM layers via 0x00262A and 0x001FC4. */
#include "kk_auto.h"

/* ROM 0x001FC6: fill D1/2 words at A0 with D0.w. */
static int sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t fill = (uint16_t)(r->d[0] & 0xFFFFu);
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);                /* 0x001FC8 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];

    for (;;) {
        wr16(m, a0, fill);                                         /* 0x001FCA move.w d0,(a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x001FCC dbra d1,$1fca */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x001FD0 rts */
    return 0;
}

/* ROM 0x001FC4: clear D1 bytes (D1/2 words) at A0. */
static int sKk_001FC4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;                                        /* 0x001FC4 clr.w d0 */
    return sKk_001FC6(m, r);
}

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;                                       /* 0x0025CA move.w #$fe00,d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x0025CE lsr.l #$1,d1 */
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);                /* 0x0025D0 subq.w #$1,d1 */
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));               /* 0x0025D2 and.w d0,(a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0025D4 dbra d1,$25d2 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
    return 0;
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and line scroll 0 (0x62A000). */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f,d0 */
    return sKk_001FC6(m, r);                                       /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear playfield 1 (0x611000) and line scroll 1 (0x62A200). */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea.l $611000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000,d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea.l $62a200.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f,d0 */
    return sKk_001FC6(m, r);                                       /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear playfield 2 (0x612000), line scroll 2 (0x62A400), and line RAM (0x624400/0x628400). */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea.l $612000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000,d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea.l $62a400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f,d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    sKk_001FC6(m, r);
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea.l $624400.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200,d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628400 + (int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80,d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0,d1 */
    return sKk_001FC6(m, r);                                       /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x002578: clear playfield 3 (0x613000), line scroll 3 (0x62A600), and line RAM (0x624600/0x628600). */
static int sKk_002578(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00613000u;                                         /* 0x002578 lea.l $613000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00257E move.l #$1000,d1 */
    push_long(m, r, 0x0000258Au);                                  /* 0x002584 jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A600u;                                         /* 0x00258A lea.l $62a600.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002590 move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002596 move.w #$3f,d0 */
    push_long(m, r, 0x000025A0u);                                  /* 0x00259A jsr $1fc6.l */
    sKk_001FC6(m, r);
    r->a[0] = 0x00624600u;                                         /* 0x0025A0 lea.l $624600.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0025A6 move.l #$200,d1 */
    push_long(m, r, 0x000025B0u);                                  /* 0x0025AC jsr $25ca(pc) */
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628600 + (int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x0025B0..0x0025B6 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x0025BA move.w #$80,d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x0025BE move.l #$1c0,d1 */
    return sKk_001FC6(m, r);                                       /* 0x0025C4 jmp $1fc6.l */
}

/* ROM 0x00262A: clear playfields 0..3 and text layer. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);                                  /* 0x00262A jsr $24d6(pc) */
    sKk_0024D6(m, r);
    push_long(m, r, 0x00002632u);                                  /* 0x00262E jsr $24fe(pc) */
    sKk_0024FE(m, r);
    push_long(m, r, 0x00002636u);                                  /* 0x002632 jsr $2526(pc) */
    sKk_002526(m, r);
    push_long(m, r, 0x0000263Au);                                  /* 0x002636 jsr $2578(pc) */
    sKk_002578(m, r);
    push_long(m, r, 0x0000263Eu);                                  /* 0x00263A jsr $25da(pc) */
    Kk_0025DA(m, r);
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c ; 0x00265C rts */
    return 0;
}

int Kk_002640(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0000265Au) {                                    /* 0x00265A nop: padding, nothing goes there; then 0x00265C rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, 0x00002644u);                                  /* 0x002640 jsr $262a(pc) */
    sKk_00262A(m, r);
    r->a[0] = 0x0061C000u;                                         /* 0x002644 lea.l $61c000.l,a0 */
    r->d[1] = 0x00002000u;                                         /* 0x00264A move.l #$2000,d1 */
    push_long(m, r, 0x00002656u);                                  /* 0x002650 jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[7] += 4u;                                                 /* 0x002656 bra.w $265c ; 0x00265C rts */
    return 0;
}
