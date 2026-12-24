/* ROM 0x0535D2: task-body cleanup/init routine setting flag bit at A5+0x6316, clearing A5-0x1E96, clearing tilemaps (0x00262A), calling Kk_0026BA/0003D2/0055D4/056C6C/04817C, yielding 1 frame via jsr $A86, then reaching rts at 0x05360E. */
#include "kk_auto.h"

/* ROM 0x0025CA: mask (D1.l / 2) words at (A0)+ with 0xFE00. */
static void helper_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t cnt = (uint16_t)((r->d[1] >> 1) - 1u);                /* 0x0025CE..0x0025D0 lsr.l #1, d1 ; subq.w #1, d1 */

    r->d[0] = set_word(r->d[0], 0xFE00u);                          /* 0x0025CA move.w #$fe00, d0 */
    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & 0xFE00u));            /* 0x0025D2 and.w d0, (a0)+ */
        a0 += 2u;
    } while (cnt-- != 0u);                                         /* 0x0025D4 dbra d1, $25d2 */
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                                 /* 0x0025D8 rts */
}

/* ROM 0x00262A: clear playfield/line/text tilemap layers (0x0024D6, 0x0024FE, 0x002526, 0x002578, 0x0025DA). */
static void helper_00262A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x00262A jsr $24d6(pc) */
    push_long(m, r, 0x0000262Eu);
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea $610000, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    Kk_001FC4(m, r);
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea $62a000, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f, d0 */
    Kk_001FC6(m, r);                                               /* 0x0024F8 jmp $1fc6.l */

    /* 0x00262E jsr $24fe(pc) */
    push_long(m, r, 0x00002632u);
    r->a[0] = 0x00611000u;                                         /* 0x0024FE lea $611000, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                  /* 0x00250A jsr $1fc4.l */
    Kk_001FC4(m, r);
    r->a[0] = 0x0062A200u;                                         /* 0x002510 lea $62a200, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x00251C move.w #$3f, d0 */
    Kk_001FC6(m, r);                                               /* 0x002520 jmp $1fc6.l */

    /* 0x002632 jsr $2526(pc) */
    push_long(m, r, 0x00002636u);
    r->a[0] = 0x00612000u;                                         /* 0x002526 lea $612000, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00252C move.l #$1000, d1 */
    push_long(m, r, 0x00002538u);                                  /* 0x002532 jsr $1fc4.l */
    Kk_001FC4(m, r);
    r->a[0] = 0x0062A400u;                                         /* 0x002538 lea $62a400, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x00253E move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002544 move.w #$3f, d0 */
    push_long(m, r, 0x0000254Eu);                                  /* 0x002548 jsr $1fc6.l */
    Kk_001FC6(m, r);
    r->a[0] = 0x00624400u;                                         /* 0x00254E lea $624400, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002554 move.l #$200, d1 */
    push_long(m, r, 0x0000255Eu);                                  /* 0x00255A jsr $25ca(pc) */
    helper_0025CA(m, r);
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x002568 move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x00256C move.l #$1c0, d1 */
    Kk_001FC6(m, r);                                               /* 0x002572 jmp $1fc6.l */

    /* 0x002636 jsr $2578(pc) */
    push_long(m, r, 0x0000263Au);
    r->a[0] = 0x00613000u;                                         /* 0x002578 lea $613000, a0 */
    r->d[1] = 0x00001000u;                                         /* 0x00257E move.l #$1000, d1 */
    push_long(m, r, 0x0000258Au);                                  /* 0x002584 jsr $1fc4.l */
    Kk_001FC4(m, r);
    r->a[0] = 0x0062A600u;                                         /* 0x00258A lea $62a600, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x002590 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x002596 move.w #$3f, d0 */
    push_long(m, r, 0x000025A0u);                                  /* 0x00259A jsr $1fc6.l */
    Kk_001FC6(m, r);
    r->a[0] = 0x00624600u;                                         /* 0x0025A0 lea $624600, a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0025A6 move.l #$200, d1 */
    push_long(m, r, 0x000025B0u);                                  /* 0x0025AC jsr $25ca(pc) */
    helper_0025CA(m, r);
    r->a[0] = 0x00628600u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x0025B0..0x0025B6 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x0025BA move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                         /* 0x0025BE move.l #$1c0, d1 */
    Kk_001FC6(m, r);                                               /* 0x0025C4 jmp $1fc6.l */

    /* 0x00263A jsr $25da(pc) */
    push_long(m, r, 0x0000263Eu);
    Kk_0025DA(m, r);
    /* 0x00263E bra.b $265c ; 0x00265C rts */
    r->a[7] += 4u;
}

int Kk_0535D2(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x05360Eu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x05360E rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0535DAu: goto L_0535DA;
    case 0x000535D2u: goto L_0535D2;
    case 0x0005360Cu: goto L_05360C;
    default: return -1;
    }

L_0535D2:
    r->a[7] += 2u;                                                 /* 0x0535D2 addq.l #$2, a7 */
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) | 0x02u)); /* 0x0535D4 bset.b #$1, $6316(a5) */
L_0535DA:
    wr16(m, a5 - 0x1E96u, 0x0000u);                                /* 0x0535DA clr.w -$1e96(a5) */

    push_long(m, r, 0x000535E4u);                                  /* 0x0535DE jsr $262a.l */
    helper_00262A(m, r);

    push_long(m, r, 0x000535EAu);                                  /* 0x0535E4 jsr $26ba.l */
    if (Kk_0026BA(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000535F0u);                                  /* 0x0535EA jsr $3d2.l */
    if (Kk_0003D2(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000535F6u);                                  /* 0x0535F0 jsr $55d4.l */
    if (Kk_0055D4(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000535FAu);                                  /* 0x0535F6 jsr $56c6c(pc) */
    if (Kk_056C6C(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x6360u));            /* 0x0535FA move.w $6360(a5), d0 */
    push_long(m, r, 0x00053604u);                                  /* 0x0535FE jsr $4817c.l */
    if (Kk_04817C(m, r) < 0) {
        return -1;
    }

    push_word(m, r, 0x0001u);                                      /* 0x053604 move.w #$1, -(a7) */
    push_long(m, r, 0x0005360Cu);                                  /* 0x053608 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_05360C:
    r->a[7] += 2u;                                                 /* 0x05360C addq.l #$2, a7 */
    r->pc = 0x0005360Eu;                                           /* Stop before the return instruction. */
    return 0;
}
