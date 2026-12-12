/* ROM 0x006420: Initialize the service menu and handle cursor repeat and option selection. */
#include "gl_auto.h"

/* DATA 0x00658A-0x0065AF: 19 signed word displacements indexed at 0x00657E. */

int Gl_006420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d;
    switch (r->pc) {
    case 0x006446u: goto L006446;
    case 0x006456u: goto L006456;
    case 0x006448u: goto L006448;
    default: break;
    }
    push_long(m, r, a[6]);                                 /* 0x006420 */
    push_long(m, r, a[6]);                                 /* 0x006422 */
    a[6] = a[7];
    a[7] -= 16;
    wr16(m, a[6] - 0x10u, 0);                              /* 0x006426 */
    wr16(m, a[6] - 0xEu, 0);                               /* 0x00642A */
    wr16(m, a[6] - 0xCu, 0);                               /* 0x00642E */
    wr8(m, a[5] - 0x5CDFu, rd8(m, a[5] - 0x5D51u));        /* 0x006432 */
    push_long(m, r, 0x00643Cu);                            /* 0x006438 */
    if (Gl_005B42(m, r)) return -1;
    push_word(m, r, 1u);                                   /* 0x00643C */
    push_long(m, r, 0x006446u);                            /* 0x006440 */
    return Gl_0014F2(m, r);

L006446:
    a[7] = a[7] + 2u;                                      /* 0x006446 */

L006448:
    push_long(m, r, 0x00644Cu);                            /* 0x006448 */
    if (Gl_006ED0(m, r)) return -1;
    push_word(m, r, 1u);                                   /* 0x00644C */
    push_long(m, r, 0x006456u);                            /* 0x006450 */
    return Gl_0014F2(m, r);

L006456:
    a[7] = a[7] + 2u;                                      /* 0x006456 */
    /* 0x006458 cmpi.w #$2, $ffffe.l */
    if ((uint16_t)rd16(m, 0x0FFFFEu) != (uint16_t)2u) goto L00646C; /* 0x006460 */
    /* 0x006462 cmpi.w #$11, -$10(a6) */
    if ((uint16_t)rd16(m, a[6] - 0x10u) != (uint16_t)0x11u) goto L006482; /* 0x006468 */
    goto L006474;                                          /* 0x00646A */

L00646C:
    /* 0x00646C cmpi.w #$12, -$10(a6) */
    if ((uint16_t)rd16(m, a[6] - 0x10u) != (uint16_t)0x12u) goto L006482; /* 0x006472 */

L006474:
    d[0] = (d[0] & ~255u) | (uint8_t)(rd8(m, a[5] - 0x7F64u)); /* 0x006474 */
    d[0] = (d[0] & ~255u) | (uint8_t)(~d[0]);              /* 0x006478 */
    d[0] = (d[0] & ~255u) | (uint8_t)(d[0] & 0x80u);       /* 0x00647A */
    if ((uint8_t)d[0] != 0) goto L006F08;                  /* 0x00647E */

L006482:
    d[0] = (d[0] & ~255u) | (uint8_t)(rd8(m, a[5] - 0x7F67u)); /* 0x006482 */
    /* 0x006486 btst.b #$0, d0 */
    if ((uint32_t)(d[0] & 1u) == 0) goto L006496;          /* 0x00648A */
    /* 0x00648C btst.b #$1, d0 */
    if ((uint32_t)(d[0] & 2u) == 0) goto L0064E6;          /* 0x006490 */
    goto L00653C;                                          /* 0x006492 */

L006496:
    /* 0x006496 btst.b #$0, -$7f64(a5) */
    if ((uint32_t)(rd8(m, a[5] - 0x7F64u) & 1u) == 0) goto L0064BC; /* 0x00649C */
    wr16(m, a[6] - 0xEu, rd16(m, a[6] - 0xEu) + 1u);       /* 0x00649E */
    d[0] = set_word(d[0], rd16(m, a[6] - 0xEu));           /* 0x0064A2 */
    /* 0x0064A6 cmpi.w #$c, d0 */
    if ((uint16_t)d[0] < (uint16_t)0xCu) goto L00653C;     /* 0x0064AA */
    /* 0x0064AE cmpi.w #$12, d0 */
    if ((uint16_t)d[0] < (uint16_t)0x12u) goto L00653C;    /* 0x0064B2 */
    wr16(m, a[6] - 0xEu, rd16(m, a[6] - 0xEu) - 6u);       /* 0x0064B6 */
    goto L0064C0;                                          /* 0x0064BA */

L0064BC:
    wr16(m, a[6] - 0xEu, 0);                               /* 0x0064BC */

L0064C0:
    wr16(m, a[6] - 0xCu, 0);                               /* 0x0064C0 */
    push_long(m, r, 0x0064C8u);                            /* 0x0064C4 */
    if (Gl_006EEC(m, r)) return -1;
    d[0] = set_word(d[0], rd16(m, a[6] - 0x10u));          /* 0x0064C8 */
    d[0] = set_word(d[0], d[0] - 1u);                      /* 0x0064CC */
    if ((int16_t)d[0] >= 0) goto L0064DE;                  /* 0x0064CE */
    d[0] = 0x12u;                                          /* 0x0064D0 */
    /* 0x0064D2 cmpi.w #$2, $ffffe.l */
    if ((uint16_t)rd16(m, 0x0FFFFEu) != (uint16_t)2u) goto L0064DE; /* 0x0064DA */
    d[0] = 0x11u;                                          /* 0x0064DC */

L0064DE:
    wr16(m, a[6] - 0x10u, d[0]);                           /* 0x0064DE */
    goto L00653C;                                          /* 0x0064E2 */

L0064E6:
    /* 0x0064E6 btst.b #$1, -$7f64(a5) */
    if ((uint32_t)(rd8(m, a[5] - 0x7F64u) & 2u) == 0) goto L00650C; /* 0x0064EC */
    wr16(m, a[6] - 0xEu, rd16(m, a[6] - 0xEu) + 1u);       /* 0x0064EE */
    d[0] = set_word(d[0], rd16(m, a[6] - 0xEu));           /* 0x0064F2 */
    /* 0x0064F6 cmpi.w #$c, d0 */
    if ((uint16_t)d[0] < (uint16_t)0xCu) goto L00653C;     /* 0x0064FA */
    /* 0x0064FE cmpi.w #$12, d0 */
    if ((uint16_t)d[0] < (uint16_t)0x12u) goto L00653C;    /* 0x006502 */
    wr16(m, a[6] - 0xEu, rd16(m, a[6] - 0xEu) - 6u);       /* 0x006506 */
    goto L006510;                                          /* 0x00650A */

L00650C:
    wr16(m, a[6] - 0xEu, 0);                               /* 0x00650C */

L006510:
    wr16(m, a[6] - 0xCu, 0);                               /* 0x006510 */
    push_long(m, r, 0x006518u);                            /* 0x006514 */
    if (Gl_006EEC(m, r)) return -1;
    d[0] = set_word(d[0], rd16(m, a[6] - 0x10u));          /* 0x006518 */
    d[0] = set_word(d[0], d[0] + 1u);                      /* 0x00651C */
    /* 0x00651E cmpi.w #$2, $ffffe.l */
    if ((uint16_t)rd16(m, 0x0FFFFEu) != (uint16_t)2u) goto L006532; /* 0x006526 */
    /* 0x006528 cmpi.w #$12, d0 */
    if ((uint16_t)d[0] < (uint16_t)0x12u) goto L0064DE;    /* 0x00652C */
    d[0] = 0u;                                             /* 0x00652E */
    goto L0064DE;                                          /* 0x006530 */

L006532:
    /* 0x006532 cmpi.w #$13, d0 */
    if ((uint16_t)d[0] < (uint16_t)0x13u) goto L0064DE;    /* 0x006536 */
    d[0] = 0u;                                             /* 0x006538 */
    goto L0064DE;                                          /* 0x00653A */

L00653C:
    d[0] = (d[0] & ~255u) | (uint8_t)(rd8(m, a[5] - 0x7F67u)); /* 0x00653C */
    /* 0x006540 btst.b #$2, d0 */
    if ((uint32_t)(d[0] & 4u) == 0) goto L006550;          /* 0x006544 */
    /* 0x006546 btst.b #$3, d0 */
    if ((uint32_t)(d[0] & 8u) == 0) goto L0065B0;          /* 0x00654A */
    goto L006874;                                          /* 0x00654C */

L006550:
    /* 0x006550 btst.b #$2, -$7f64(a5) */
    if ((uint32_t)(rd8(m, a[5] - 0x7F64u) & 4u) == 0) goto L006576; /* 0x006556 */
    wr16(m, a[6] - 0xCu, rd16(m, a[6] - 0xCu) + 1u);       /* 0x006558 */
    d[0] = set_word(d[0], rd16(m, a[6] - 0xCu));           /* 0x00655C */
    /* 0x006560 cmpi.w #$c, d0 */
    if ((uint16_t)d[0] < (uint16_t)0xCu) goto L006874;     /* 0x006564 */
    /* 0x006568 cmpi.w #$12, d0 */
    if ((uint16_t)d[0] < (uint16_t)0x12u) goto L006874;    /* 0x00656C */
    wr16(m, a[6] - 0xCu, rd16(m, a[6] - 0xCu) - 6u);       /* 0x006570 */
    goto L00657A;                                          /* 0x006574 */

L006576:
    wr16(m, a[6] - 0xCu, 0);                               /* 0x006576 */

L00657A:
    d[0] = set_word(d[0], rd16(m, a[6] - 0x10u));          /* 0x00657A */
    d[0] = set_word(d[0], rd16(m, 0x00658Au + 2*(int16_t)d[0])); /* 0x00657E */
    /* 0x006582 nop  */
    /* 0x006584 nop  */
    r->pc = 0x00658Au + (int16_t)d[0];                     /* 0x006586 */
    return 0;

L0065B0:
    /* 0x0065B0 btst.b #$3, -$7f64(a5) */
    if ((uint32_t)(rd8(m, a[5] - 0x7F64u) & 8u) == 0) goto L0065D6; /* 0x0065B6 */
    wr16(m, a[6] - 0xCu, rd16(m, a[6] - 0xCu) + 1u);       /* 0x0065B8 */
    d[0] = set_word(d[0], rd16(m, a[6] - 0xCu));           /* 0x0065BC */
    /* 0x0065C0 cmpi.w #$c, d0 */
    if ((uint16_t)d[0] < (uint16_t)0xCu) goto L006874;     /* 0x0065C4 */
    /* 0x0065C8 cmpi.w #$12, d0 */
    if ((uint16_t)d[0] < (uint16_t)0x12u) goto L006874;    /* 0x0065CC */
    wr16(m, a[6] - 0xCu, rd16(m, a[6] - 0xCu) - 6u);       /* 0x0065D0 */
    goto L0065DA;                                          /* 0x0065D4 */

L0065D6:
    wr16(m, a[6] - 0xCu, 0);                               /* 0x0065D6 */

L0065DA:
    d[0] = set_word(d[0], rd16(m, a[6] - 0x10u));          /* 0x0065DA */
    d[0] = set_word(d[0], rd16(m, 0x0065EAu + 2*(int16_t)d[0])); /* 0x0065DE */
    /* 0x0065E2 nop  */
    /* 0x0065E4 nop  */
    r->pc = 0x0065EAu + (int16_t)d[0];                     /* 0x0065E6 */
    return 0;

L006874:
    r->pc = 0x006874u;
    return 0;

L006F08:
    r->pc = 0x006F08u;
    return 0;
}
