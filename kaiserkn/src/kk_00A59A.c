/* ROM 0x00A59A: attract/game-loop startup task; kills tasks 0x47/0x09, resets state, runs 0x025E6A up to its frame yield at 0x025E84 (jsr 0x000A86). */
#include "kk_auto.h"

/* ROM 0x001FC4: clear D1.l bytes (D1.l/2 words) starting at A0. */
static void sKk_001FC4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 0u;                                             /* 0x001FC4 clr.w d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #1, d1 */
    uint16_t cnt = (uint16_t)((uint16_t)d1 - 1u);                  /* 0x001FC8 subq.w #1, d1 */
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], d0w);
    for (;;) {
        wr16(m, a0, d0w);                                          /* 0x001FCA move.w d0, (a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x001FCC dbra d1, $1fca */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = set_word(d1, cnt);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x001FD0 rts */
}

/* ROM 0x001FC6: fill D1.l bytes (D1.l/2 words) at A0 with D0.w. */
static void sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x001FC6 lsr.l #1, d1 */
    uint16_t cnt = (uint16_t)((uint16_t)d1 - 1u);                  /* 0x001FC8 subq.w #1, d1 */
    uint32_t a0 = r->a[0];

    for (;;) {
        wr16(m, a0, d0w);                                          /* 0x001FCA move.w d0, (a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x001FCC dbra d1, $1fca */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = set_word(d1, cnt);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x001FD0 rts */
}

/* ROM 0x0025CA: mask D1.l bytes (D1.l/2 words) at A0 with 0xFE00. */
static void sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 0xFE00u;                                        /* 0x0025CA move.w #$fe00, d0 */
    uint32_t d1 = r->d[1] >> 1;                                    /* 0x0025CE lsr.l #1, d1 */
    uint16_t cnt = (uint16_t)((uint16_t)d1 - 1u);                  /* 0x0025D0 subq.w #1, d1 */
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], d0w);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & d0w));                /* 0x0025D2 and.w d0, (a0)+ */
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x0025D4 dbra d1, $25d2 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->d[1] = set_word(d1, cnt);
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
}

/* ROM 0x0024D6: clear PF0 layer (0x610000, 0x1000) and line table (0x62A000, 0x200). */
static void sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 */
    sKk_001FC6(m, r);                                              /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear PF1 layer (0x611000, 0x1000) and line table (0x62A200, 0x200). */
static void sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                         /* 0x0024FE */
    r->d[1] = 0x00001000u;                                         /* 0x002504 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A200u;                                         /* 0x002510 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C */
    sKk_001FC6(m, r);                                              /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear PF2 layer (0x612000, 0x1000) and scroll/line tables. */
static void sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                         /* 0x002526 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A400u;                                         /* 0x002538 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    sKk_001FC6(m, r);
    r->a[0] = 0x00624400u;                                         /* 0x00254E */
    r->d[1] = 0x00000200u;                                         /* 0x002554 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    sKk_0025CA(m, r);
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C */
    sKk_001FC6(m, r);                                              /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x002578: clear PF3 layer (0x613000), line table (0x62A600), mask 0x624600 via 0x0025CA, and fill 0x628600. */
static void sKk_002578(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00613000u;                                         /* 0x002578 lea.l $613000.l, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00257E move.l #$1000, d1 */
    push_long(m, r, 0x0000258Au);                                  /* 0x002584 jsr $1fc4.l */
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A600u;                                         /* 0x00258A lea.l $62a600.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002590 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002596 move.w #$3f, d0 */
    push_long(m, r, 0x000025A0u);                                  /* 0x00259A jsr $1fc6.l */
    sKk_001FC6(m, r);
    r->a[0] = 0x00624600u;                                         /* 0x0025A0 lea.l $624600.l, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0025A6 move.l #$200, d1 */
    push_long(m, r, 0x000025B0u);                                  /* 0x0025AC jsr $25ca(pc) */
    sKk_0025CA(m, r);
    r->a[0] = 0x00628600u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x0025B0..0x0025B6 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x0025BA move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x0025BE move.l #$1c0, d1 */
    sKk_001FC6(m, r);                                              /* 0x0025C4 jmp $1fc6.l */
}

/* ROM 0x00262A: clear PF0..PF4 playfield and line/scroll RAM. */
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
    if (Kk_0025DA(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x00263E bra.b $265c ; 0x00265C rts */
    return 0;
}

int Kk_00A59A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b;

    switch (r->pc) {
    case 0x00A5CAu: goto L_00A5CA;
    case 0x00A5C4u: goto L_00A5C4;
    case 0x00A5D0u: goto L_A5D0;
    case 0x00A5DEu: goto L_A5DE;
    case 0x00A608u: goto L_A608;
    case 0x00A610u: goto L_A610;
    default: break;                                                /* (old captures carry no PC) */
    }

    push_word(m, r, 0x0047u);                                      /* 0x00A59A move.w #$47, -(a7) */
    push_long(m, r, 0x0000A5A2u);                                  /* 0x00A59E jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x00A5A2 addq.l #2, a7 */

    push_word(m, r, 0x0009u);                                      /* 0x00A5A4 move.w #$9, -(a7) */
    push_long(m, r, 0x0000A5ACu);                                  /* 0x00A5A8 jsr $cd2.w */
    if (Kk_000CD2(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x00A5AC addq.l #2, a7 */

    push_long(m, r, 0x0000A5B4u);                                  /* 0x00A5AE jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) {
        return -1;
    }

    d0b = (uint8_t)(rd8(m, r->a[5] + 0x30C0u) & 0x03u);            /* 0x00A5B4..0x00A5B8 move.b $30c0(a5),d0 ; andi.b #3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0u) {                                               /* 0x00A5BC bne.b $a5c4 */
        push_long(m, r, 0x0000A5C4u);                              /* 0x00A5BE jsr $29bae.l */
        r->pc = 0x00029BAEu;
        if (Kk_029BAE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x00000A86u) {                                /* 0x029BCA yielded to 0x000A86 */
            return 0;
        }
    }

L_00A5C4:
    push_long(m, r, 0x0000A5CAu);                                  /* 0x00A5C4 jsr $29cb6.l */
    if (rd16(m, 0x001FFFFEu) != 0x0002u) {                         /* 0x029CB6..0x029CBE cmpi.w #2,$1ffffe.l ; bne.w $29da6 */
        r->a[7] += 4u;                                             /* 0x029DA6 rts */
    } else {
        /* 0x029CC2 (not counted: impossible, the region word of this ROM is 3) */
        return -1;
    }

L_00A5CA:
    push_long(m, r, 0x0000A5D0u);                                  /* 0x00A5CA jsr $25e6a.l */
    push_long(m, r, 0x00025E6Eu);                                  /* 0x025E6A jsr $26ba.w */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00025E72u);                                  /* 0x025E6E jsr $262a.w */
    if (sKk_00262A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00025E76u);                                  /* 0x025E72 jsr $268e.w */
    if (Kk_00268E(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00025E7Au);                                  /* 0x025E76 jsr $3d2.w */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }
    r->d[3] = 0x0000FFFFu;                                         /* 0x000454 moveq #$7, d3 (clears high word; kk_0003D2.c leaves it) */
    push_long(m, r, 0x00025E80u);                                  /* 0x025E7A jsr $276a.l */
    if (Kk_00276A(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x025E80 move.w #$1, -(a7) */
    push_long(m, r, 0x00025E88u);                                  /* 0x025E84 jsr $a86.w (frame yield) */
    r->pc = 0x00000A86u;
    return 0;

L_A5D0:                                                            /* 0x025E6A returned */
    push_long(m, r, 0x0000A5D6u);                                  /* 0x00A5D0 jsr $55d4.l */
    if (Kk_0055D4(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x00A5D6 move.w #$1, -(a7) */
    push_long(m, r, 0x0000A5DEu);                                  /* 0x00A5DA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_A5DE:
    r->a[7] += 2u;                                                 /* 0x00A5DE addq.l #2, a7 */
    push_long(m, r, 0x0000A650u);                                  /* 0x00A5E0 move.l #$a650, -(a7): INSERT COIN overlay */
    push_word(m, r, 0x0003u);                                      /* 0x00A5E6 move.w #$3, -(a7) */
    push_long(m, r, 0x0000A5EEu);                                  /* 0x00A5EA jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00A5EE addq.l #6, a7 */
    push_long(m, r, 0x0000A82Cu);                                  /* 0x00A5F0 move.l #$a82c, -(a7) */
    push_word(m, r, 0x0003u);                                      /* 0x00A5F6 move.w #$3, -(a7) */
    push_long(m, r, 0x0000A5FEu);                                  /* 0x00A5FA jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x00A5FE addq.l #6, a7 */
    push_word(m, r, 0x0001u);                                      /* 0x00A600 move.w #$1, -(a7) */
    push_long(m, r, 0x0000A608u);                                  /* 0x00A604 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_A608:
    r->a[7] += 2u;                                                 /* 0x00A608 addq.l #2, a7 */
    push_long(m, r, 0x0000A610u);                                  /* 0x00A60A jsr $25b08.l: the demo fight, yields inside */
    r->pc = 0x00025B08u;
    return Kk_025B08(m, r);

L_A610:
    r->d[0] = 0x1080001Fu;                                         /* 0x00A610 move.l #$1080001f, d0 */
    push_long(m, r, 0x0000A61Au);                                  /* 0x00A616 jsr $27b4.w */
    if (Kk_0027B4(m, r) < 0) {
        return -1;
    }
    d0b = (uint8_t)(rd8(m, r->a[5] + 0x30C0u) & 0x03u);            /* 0x00A61A..0x00A61E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                               /* 0x00A622 bne.w $a634 */
        r->pc = 0x0000A634u;                                       /* (see 0x00A62C) */
        return 0;
    }
    push_long(m, r, 0x0000A62Cu);                                  /* 0x00A626 jsr $6f826.l: attract screen, yields inside */
    r->pc = 0x0006F826u;
    return Kk_06F826(m, r);
}
