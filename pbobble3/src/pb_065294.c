/* ROM 0x065294: compile 8 priority sprite buckets into flat hardware sprite entries at *(A5+0x1DE6). */
#include "pb_auto.h"

static inline uint32_t pb_swap32(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

static inline uint32_t pb_ror32(uint32_t v, unsigned n)
{
    return (v >> n) | (v << (32u - n));
}

static inline uint32_t pb_rol32(uint32_t v, unsigned n)
{
    return (v << n) | (v >> (32u - n));
}

static void pb_0653E6_sub(const f3mem_t *m, uint32_t a0, uint32_t *a4p, uint32_t *a6p,
                          uint32_t *d0p, uint32_t *d1p)
{
    uint32_t a4 = *a4p, a6 = *a6p;
    uint32_t d1 = rd32(m, a0);                      /* 0x0653E6 move.l (a0), d1 */
    uint32_t d0;

    wr16(m, a6, (uint16_t)d1);                      /* 0x0653E8 */
    a6 += 2u;
    d0 = rd32(m, a4);                               /* 0x0653EA */
    a4 += 4u;
    d0 = set_word(d0, (uint16_t)(d0 << 8));         /* 0x0653EC */
    d0 >>= 8u;                                      /* 0x0653EE */
    wr16(m, a6, (uint16_t)d0);                      /* 0x0653F0 */
    a6 += 2u;
    d0 = set_word(d0, (uint16_t)(rd16(m, a4) & 0x0FFFu)); /* 0x0653F2..0x0653F4 */
    a4 += 2u;
    wr16(m, a6, (uint16_t)d0);                      /* 0x0653F8 */
    a6 += 2u;
    d0 = set_word(d0, (uint16_t)(rd16(m, a4) & 0x0FFFu)); /* 0x0653FA..0x0653FC */
    a4 += 2u;
    wr16(m, a6, (uint16_t)d0);                      /* 0x065400 */
    a6 += 2u;

    d0 = set_word(d0, rd16(m, a4));                 /* 0x065402 */
    a4 += 2u;
    d0 = pb_ror32(d0, 8u);                          /* 0x065404 */
    d0 = set_word(d0, rd16(m, a4));                 /* 0x065406 */
    a4 += 2u;
    d0 = pb_ror32(d0, 1u);                          /* 0x065408 */
    d0 = set_word(d0, rd16(m, a4));                 /* 0x06540A */
    a4 += 2u;
    d0 = pb_rol32(d0, 1u);                          /* 0x06540C */
    d0 = pb_rol32(d0, 8u);                          /* 0x06540E */
    d0 = set_word(d0, (uint16_t)(d0 & 0x03FFu));    /* 0x065410 */
    d1 = pb_swap32(d1);                             /* 0x065414 */
    d0 = set_word(d0, (uint16_t)(d0 ^ d1));         /* 0x065416 */
    wr16(m, a6, (uint16_t)d0);                      /* 0x065418 */
    a6 += 8u;                                       /* 0x06541A addq.w #$6, a6; 0x06541C rts */

    *a4p = a4;
    *a6p = a6;
    *d0p = d0;
    *d1p = d1;
}

static void pb_06541E_sub(const f3mem_t *m, f3regs_t *r, uint32_t *a0p, uint32_t *a1p,
                          uint32_t *a2p, uint32_t *a3p, uint32_t *a4p, uint32_t *a6p,
                          uint32_t *d0p, uint32_t *d1p, uint32_t *d2p, uint32_t *d3p,
                          uint32_t *d4p, uint32_t *d5p, uint32_t *d6p, uint32_t *d7p)
{
    uint32_t a0 = *a0p, a1 = *a1p, a2 = *a2p, a3 = *a3p, a4 = *a4p, a6 = *a6p;
    uint32_t d0 = *d0p, d1 = *d1p, d2 = *d2p, d3 = *d3p, d4 = *d4p, d5 = *d5p, d6, d7 = *d7p;
    uint16_t w1, w2;

    d6 = rd32(m, a4);                               /* 0x06541E */
    a4 += 4u;
    if (d6 == 0u) {                                 /* 0x065420 */
        /* Unscaled grid:
         *   w1==0, w2==0: 0x06543E..0x06547C
         *   w1!=0, w2==0: 0x06547E..0x0654CE
         *   w1==0, w2!=0: 0x0654D0..0x065514
         *   w1!=0, w2!=0: 0x065516..0x065564 */
        d6 = pb_swap32(d7);                         /* 0x065424..0x065426 */
        d5 = rd32(m, a4);                           /* 0x065428 */
        a4 += 4u;
        d4 = 0x10u;                                 /* 0x06542A */
        d3 = set_word(d3, rd16(m, a4)); a4 += 2u;   /* 0x06542C */
        d3 = pb_ror32(d3, 8u);                      /* 0x06542E */
        w1 = rd16(m, a4); a4 += 2u;                 /* 0x065430..0x065432 */
        d3 = set_word(d3, w1);
        d3 = pb_ror32(d3, 1u);                      /* 0x065436 / 0x06547E */
        w2 = rd16(m, a4); a4 += 2u;                 /* 0x065438..0x06543A / 0x065480..0x065482 */
        d3 = set_word(d3, w2);
        d3 = pb_rol32(d3, 1u);                      /* 0x06543E / 0x065486 / 0x0654D0 / 0x065516 */
        d3 = pb_rol32(d3, 8u);                      /* 0x065440 / 0x065488 / 0x0654D2 / 0x065518 */
        d3 = set_word(d3, (uint16_t)(d3 & 0x03FFu)); /* 0x065442 / 0x06548A / 0x0654D4 / 0x06551A */

        if (w1 != 0u) {
            d0 = set_word(d0, (uint16_t)((uint16_t)d7 << 4)); /* 0x06548E..0x065490 / 0x06551E..0x065520 */
            d5 = pb_swap32(d5);                     /* 0x065492 / 0x065522 */
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d0)); /* 0x065494 / 0x065524 */
            if (w2 != 0u) {
                d0 = set_word(d0, (uint16_t)((uint16_t)d6 << 4)); /* 0x065526..0x065528 */
                d5 = pb_swap32(d5);                 /* 0x06552A */
                d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d0)); /* 0x06552C */
            } else {
                d5 = pb_swap32(d5);                 /* 0x065496 */
            }
        } else if (w2 != 0u) {
            d0 = set_word(d0, (uint16_t)((uint16_t)d6 << 4)); /* 0x0654D8..0x0654DA */
            d5 = set_word(d5, (uint16_t)((uint16_t)d5 + (uint16_t)d0)); /* 0x0654DC */
        }

        d5 &= 0x0FFF0FFFu;                          /* 0x065446 / 0x065498 / 0x0654DE / 0x06552E */
        do {
            d1 = set_word(d1, (uint16_t)d6);        /* 0x06544C / 0x06549E / 0x0654E4 / 0x065534 */
            d2 = set_word(d2, (uint16_t)d5);        /* 0x06544E / 0x0654A0 / 0x0654E6 / 0x065536 */
            d5 = pb_swap32(d5);                     /* 0x065450 / 0x0654A2 / 0x0654E8 / 0x065538 */
            do {
                d0 = rd32(m, a0); a0 += 4u;         /* 0x065452 / 0x0654A4 / 0x0654EA / 0x06553A */
                if (d0 != 0u) {                     /* 0x065454 / 0x0654A6 / 0x0654EC / 0x06553C */
                    wr16(m, a6, (uint16_t)d0); a6 += 2u; /* 0x065456 / 0x0654A8 / 0x0654EE / 0x06553E */
                    wr16(m, a6, 0u); a6 += 2u;      /* 0x065458 / 0x0654AA / 0x0654F0 / 0x065540 */
                    wr16(m, a6, (uint16_t)d5); a6 += 2u; /* 0x06545A / 0x0654AC / 0x0654F2 / 0x065542 */
                    wr16(m, a6, (uint16_t)d2); a6 += 2u; /* 0x06545C / 0x0654AE / 0x0654F4 / 0x065544 */
                    d0 = pb_swap32(d0);             /* 0x06545E / 0x0654B0 / 0x0654F6 / 0x065546 */
                    d0 = set_word(d0, (uint16_t)(d0 ^ d3)); /* 0x065460 / 0x0654B2 / 0x0654F8 / 0x065548 */
                    wr16(m, a6, (uint16_t)d0); a6 += 2u; /* 0x065462 / 0x0654B4 / 0x0654FA / 0x06554A */
                    a6 += 6u;                       /* 0x065464 / 0x0654B6 / 0x0654FC / 0x06554C */
                }
                d2 = set_word(d2, (uint16_t)((w2 != 0u ? (uint16_t)d2 - (uint16_t)d4
                                                       : (uint16_t)d2 + (uint16_t)d4) & 0x0FFFu));
                                                    /* 0x065466..0x06546C / 0x0654B8..0x0654BE / 0x0654FE..0x065504 / 0x06554E..0x065554 */
                d1 = set_word(d1, (uint16_t)d1 - 1u);
            } while ((uint16_t)d1 != 0xFFFFu);
            d5 = set_word(d5, (uint16_t)((w1 != 0u ? (uint16_t)d5 - (uint16_t)d4
                                                   : (uint16_t)d5 + (uint16_t)d4) & 0x0FFFu));
                                                    /* 0x065470..0x06547C / 0x0654C2..0x0654CE / 0x065508..0x065514 / 0x065558..0x065564 */
            d5 = pb_swap32(d5);
            d7 = set_word(d7, (uint16_t)d7 - 1u);
        } while ((uint16_t)d7 != 0xFFFFu);
    } else {
        /* Scaled grid:
         *   w1==0, w2==0: 0x0655AA..0x065616
         *   w1!=0, w2==0: 0x065618..0x065696
         *   w1==0, w2!=0: 0x065698..0x06570E
         *   w1!=0, w2!=0: 0x065710..0x065790 */
        d5 = d6;                                    /* 0x065566 */
        d6 = set_word(d6, (uint16_t)(d6 << 8));     /* 0x065568 */
        d6 >>= 8u;                                  /* 0x06556A */
        d6 = set_word(d6, (uint16_t)(d6 & 0xFFF0u)); /* 0x06556C */
        a3 = (uint32_t)(int32_t)(int16_t)d6;        /* 0x065570 movea.w d6, a3 */
        d5 &= 0x00FF00FFu;                          /* 0x065572 */
        d4 = pb_swap32(d5);                         /* 0x065578..0x06557A */
        d5 = (uint32_t)(int32_t)(int16_t)d5;        /* 0x06557C */
        d4 = (uint32_t)(int32_t)(int16_t)d4;        /* 0x06557E */
        d5 = (d5 & 0xFFFFFF00u) | (uint8_t)(~d5);   /* 0x065580 */
        d4 = (d4 & 0xFFFFFF00u) | (uint8_t)(~d4);   /* 0x065582 */
        d5 = set_word(d5, (uint16_t)d5 + 1u);       /* 0x065584 */
        d4 = set_word(d4, (uint16_t)d4 + 1u);       /* 0x065586 */
        d3 = 0x80000000u | rd16(m, a4); a4 += 2u;   /* 0x065588..0x065594 */
        d2 = 0x80000000u | rd16(m, a4); a4 += 2u;   /* 0x06558C..0x065596 */

        d1 = set_word(d1, rd16(m, a4)); a4 += 2u;   /* 0x065598 */
        d1 = pb_ror32(d1, 8u);                      /* 0x06559A */
        w1 = rd16(m, a4); a4 += 2u;                 /* 0x06559C..0x06559E */
        d1 = set_word(d1, w1);
        d1 = pb_ror32(d1, 1u);                      /* 0x0655A2 / 0x065618 */
        w2 = rd16(m, a4); a4 += 2u;                 /* 0x0655A4..0x0655A6 / 0x06561A..0x06561C */
        d1 = set_word(d1, w2);
        d1 = pb_rol32(d1, 1u);                      /* 0x0655AA / 0x065620 / 0x065698 / 0x065710 */
        d1 = pb_rol32(d1, 8u);                      /* 0x0655AC / 0x065622 / 0x06569A / 0x065712 */
        d1 = set_word(d1, (uint16_t)(d1 & 0x03FFu)); /* 0x0655AE / 0x065624 / 0x06569C / 0x065714 */

        push_word(m, r, (uint16_t)d7);              /* 0x0655B2 / 0x065628 / 0x0656A0 / 0x065718 */
        if (w1 != 0u) {
            d0 = (uint32_t)(uint16_t)d5 * (uint32_t)(uint16_t)d7; /* 0x06562A..0x06562E / 0x06571A..0x06571C */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 8u) >> 4); /* 0x065630..0x065632 / 0x06571E..0x065720 */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d0)); /* 0x065634 / 0x065722 */
        }
        d7 = pb_swap32(d7);                         /* 0x0655B4 / 0x06562C / 0x0656A2 / 0x065724 */
        if (w2 != 0u) {
            d0 = (uint32_t)(uint16_t)d4 * (uint32_t)(uint16_t)d7; /* 0x0656A4..0x0656A6 / 0x065726..0x065728 */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 8u) >> 4); /* 0x0656A8..0x0656AA / 0x06572A..0x06572C */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d0)); /* 0x0656AC / 0x06572E */
        }
        d3 = set_word(d3, (uint16_t)(d3 & 0x0FFFu)); /* 0x0655B6 / 0x065636 / 0x0656AE / 0x065730 */
        d2 = set_word(d2, (uint16_t)(d2 & 0x0FFFu)); /* 0x0655BA / 0x06563A / 0x0656B2 / 0x065734 */
        d5 = pb_swap32(pb_ror32(d5, 4u));           /* 0x0655BE..0x0655C2 / 0x06563E..0x065642 / 0x0656B6..0x0656BA / 0x065738..0x06573C */
        d4 = pb_swap32(pb_ror32(d4, 4u));           /* 0x0655C0..0x0655C4 / 0x065640..0x065644 / 0x0656B8..0x0656BC / 0x06573A..0x06573E */
        a1 = d5;                                    /* 0x0655C6 / 0x065646 / 0x0656BE / 0x065740 */
        a2 = d2;                                    /* 0x0655C8 / 0x065648 / 0x0656C0 / 0x065742 */

        for (;;) {
            d6 = pb_swap32(a2);                     /* 0x0655CA..0x0655CE / 0x06564A..0x06564E / 0x0656C2..0x0656C6 / 0x065744..0x065748 */
            d2 = a2;                                /* 0x0655CC / 0x06564C / 0x0656C4 / 0x065746 */
            d5 = set_word(d5, (uint16_t)d7);        /* 0x0655D0 / 0x065650 / 0x0656C8 / 0x06574A */
            do {
                d0 = rd32(m, a0); a0 += 4u;         /* 0x0655D2 / 0x065652 / 0x0656CA / 0x06574C */
                if (d0 != 0u) {                     /* 0x0655D4 / 0x065654 / 0x0656CC / 0x06574E */
                    wr16(m, a6, (uint16_t)d0); a6 += 2u; /* 0x0655D6 / 0x065656 / 0x0656CE / 0x065750 */
                    wr16(m, a6, (uint16_t)a3); a6 += 2u; /* 0x0655D8 / 0x065658 / 0x0656D0 / 0x065752 */
                    wr16(m, a6, (uint16_t)d3); a6 += 2u; /* 0x0655DA / 0x06565A / 0x0656D2 / 0x065754 */
                    wr16(m, a6, (uint16_t)d2); a6 += 2u; /* 0x0655DC / 0x06565C / 0x0656D4 / 0x065756 */
                    d0 = pb_swap32(d0);             /* 0x0655DE / 0x06565E / 0x0656D6 / 0x065758 */
                    d0 = set_word(d0, (uint16_t)(d0 ^ d1)); /* 0x0655E0 / 0x065660 / 0x0656D8 / 0x06575A */
                    wr16(m, a6, (uint16_t)d0); a6 += 2u; /* 0x0655E2 / 0x065662 / 0x0656DA / 0x06575C */
                    a6 += 6u;                       /* 0x0655E4 / 0x065664 / 0x0656DC / 0x06575E */
                }
                d0 = pb_swap32(d4);                 /* 0x0655E6..0x0655E8 / 0x065666..0x065668 / 0x0656DE..0x0656E0 / 0x065760..0x065762 */
                if (w2 != 0u) {
                    uint16_t orig = (uint16_t)d6;
                    d6 = set_word(d6, (uint16_t)(orig - (uint16_t)d4)); /* 0x0656E2 / 0x065764 */
                    if (orig < (uint16_t)d4) {      /* 0x0656E4 / 0x065766 */
                        d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x0656E8 / 0x06576A */
                    }
                    d2 = set_word(d2, (uint16_t)(((uint16_t)d2 - (uint16_t)d0) & 0x0FFFu)); /* 0x0656EA..0x0656EC / 0x06576C..0x06576E */
                } else {
                    uint32_t sum = (uint32_t)(uint16_t)d6 + (uint32_t)(uint16_t)d4; /* 0x0655EA / 0x06566A */
                    d6 = set_word(d6, (uint16_t)sum);
                    if (sum > 0xFFFFu) {            /* 0x0655EC / 0x06566C */
                        d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x0655F0 / 0x065670 */
                    }
                    d2 = set_word(d2, (uint16_t)(((uint16_t)d2 + (uint16_t)d0) & 0x0FFFu)); /* 0x0655F2..0x0655F4 / 0x065672..0x065674 */
                }
                d5 = set_word(d5, (uint16_t)d5 - 1u); /* 0x0655F8 / 0x065678 / 0x0656F0 / 0x065772 */
            } while ((uint16_t)d5 != 0xFFFFu);

            d0 = pb_swap32(a1);                     /* 0x0655FC..0x0655FE / 0x06567C..0x06567E / 0x0656F4..0x0656F6 / 0x065776..0x065778 */
            d3 = pb_swap32(d3);                     /* 0x065600 / 0x065680 / 0x0656F8 / 0x06577A */
            if (w1 != 0u) {
                uint16_t orig = (uint16_t)d3;
                d3 = set_word(d3, (uint16_t)(orig - (uint16_t)a1)); /* 0x065682 / 0x06577C */
                if (orig < (uint16_t)a1) {
                    if (w2 == 0u) {                 /* 0x065684 */
                        d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x065686 */
                    } else {                        /* 0x06577E */
                        d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x065780 */
                    }
                }
                d3 = pb_swap32(d3);                 /* 0x065688 / 0x065782 */
                d3 = set_word(d3, (uint16_t)(((uint16_t)d3 - (uint16_t)d0) & 0x0FFFu)); /* 0x06568A..0x06568C / 0x065784..0x065786 */
            } else {
                uint32_t sum = (uint32_t)(uint16_t)d3 + (uint32_t)(uint16_t)a1; /* 0x065602 / 0x0656FA */
                d3 = set_word(d3, (uint16_t)sum);
                if (sum > 0xFFFFu) {
                    if (w2 == 0u) {                 /* 0x065604 */
                        d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x065606 */
                    } else {                        /* 0x0656FC */
                        d0 = set_word(d0, (uint16_t)d0 + 1u); /* 0x0656FE */
                    }
                }
                d3 = pb_swap32(d3);                 /* 0x065608 / 0x065700 */
                d3 = set_word(d3, (uint16_t)(((uint16_t)d3 + (uint16_t)d0) & 0x0FFFu)); /* 0x06560A..0x06560C / 0x065702..0x065704 */
            }
            {
                uint16_t rem = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x065610 / 0x065690 / 0x065708 / 0x06578A */
                wr16(m, r->a[7], rem);
                if ((int16_t)rem < 0) {             /* 0x065612 / 0x065692 / 0x06570A / 0x06578C */
                    r->a[7] += 2u;                  /* 0x065614..0x065616 / 0x065694..0x065696 / 0x06570C..0x06570E / 0x06578E..0x065790 */
                    break;
                }
            }
        }
    }

    *a0p = a0; *a1p = a1; *a2p = a2; *a3p = a3; *a4p = a4; *a6p = a6;
    *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4; *d5p = d5; *d6p = d6; *d7p = d7;
}

static int pb_065294_dec(const f3mem_t *m, f3regs_t *r)
{
    uint16_t rem = (uint16_t)(rd16(m, r->a[7]) - 1u);
    wr16(m, r->a[7], rem);
    return (int16_t)rem >= 0;
}

int Pb_065294(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3], a4 = r->a[4], a6;

    /* 0x065294 movem.l d0-d7/a0-a4/a6, -(a7) */
    push_long(m, r, r->a[6]);
    for (int i = 4; i >= 0; i--) push_long(m, r, r->a[i]);
    for (int i = 7; i >= 0; i--) push_long(m, r, r->d[i]);

    a6 = rd32(m, a5 + 0x1DE6u);                    /* 0x065298 */

    /* Bucket 0 */
    d7 = set_word(d7, (uint16_t)(0x0030u - rd16(m, a5 + 0x1E04u))); /* 0x06529C..0x0652A4 */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x0652A6 */
        a4 = rd32(m, a5 + 0x1E22u);                 /* 0x0652A8 */
        push_word(m, r, (uint16_t)d7);              /* 0x0652AC */
        do {
            push_long(m, r, 0x000652BEu);           /* 0x0652AE */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x0652B2 */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x0652B4 */
            if (d7 == 0u) {                         /* 0x0652B6 */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x0652BA */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x0652BE..0x0652C0 */
        r->a[7] += 2u;                              /* 0x0652C2 */
    }

    /* Bucket 1 */
    d7 = set_word(d7, (uint16_t)(0x0020u - rd16(m, a5 + 0x1E02u))); /* 0x0652C4..0x0652CC */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x0652CE */
        a4 = rd32(m, a5 + 0x1E1Eu);                 /* 0x0652D0 */
        push_word(m, r, (uint16_t)d7);              /* 0x0652D4 */
        do {
            push_long(m, r, 0x000652E6u);           /* 0x0652D6 */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x0652DA */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x0652DC */
            if (d7 == 0u) {                         /* 0x0652DE */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x0652E2 */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x0652E6..0x0652E8 */
        r->a[7] += 2u;                              /* 0x0652EA */
    }

    /* Bucket 2 */
    d7 = set_word(d7, (uint16_t)(0x0020u - rd16(m, a5 + 0x1E00u))); /* 0x0652EC..0x0652F4 */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x0652F6 */
        a4 = rd32(m, a5 + 0x1E1Au);                 /* 0x0652F8 */
        push_word(m, r, (uint16_t)d7);              /* 0x0652FC */
        do {
            push_long(m, r, 0x0006530Eu);           /* 0x0652FE */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x065302 */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x065304 */
            if (d7 == 0u) {                         /* 0x065306 */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x06530A */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x06530E..0x065310 */
        r->a[7] += 2u;                              /* 0x065312 */
    }

    /* Bucket 3 */
    d7 = set_word(d7, (uint16_t)(0x0020u - rd16(m, a5 + 0x1DFEu))); /* 0x065314..0x06531C */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x06531E */
        a4 = rd32(m, a5 + 0x1E16u);                 /* 0x065320 */
        push_word(m, r, (uint16_t)d7);              /* 0x065324 */
        do {
            push_long(m, r, 0x00065336u);           /* 0x065326 */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x06532A */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x06532C */
            if (d7 == 0u) {                         /* 0x06532E */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x065332 */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x065336..0x065338 */
        r->a[7] += 2u;                              /* 0x06533A */
    }

    /* Bucket 4 */
    d7 = set_word(d7, (uint16_t)(0x0040u - rd16(m, a5 + 0x1DFCu))); /* 0x06533C..0x065344 */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x065346 */
        a4 = rd32(m, a5 + 0x1E12u);                 /* 0x065348 */
        push_word(m, r, (uint16_t)d7);              /* 0x06534C */
        do {
            push_long(m, r, 0x0006535Eu);           /* 0x06534E */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x065352 */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x065354 */
            if (d7 == 0u) {                         /* 0x065356 */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x06535A */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x06535E..0x065360 */
        r->a[7] += 2u;                              /* 0x065362 */
    }

    /* Bucket 5 */
    d7 = set_word(d7, (uint16_t)(0x0040u - rd16(m, a5 + 0x1DFAu))); /* 0x065364..0x06536C */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x06536E */
        a4 = rd32(m, a5 + 0x1E0Eu);                 /* 0x065370 */
        push_word(m, r, (uint16_t)d7);              /* 0x065374 */
        do {
            push_long(m, r, 0x00065386u);           /* 0x065376 */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x06537A */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x06537C */
            if (d7 == 0u) {                         /* 0x06537E */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x065382 */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x065386..0x065388 */
        r->a[7] += 2u;                              /* 0x06538A */
    }

    /* Bucket 6 */
    d7 = set_word(d7, (uint16_t)(0x0020u - rd16(m, a5 + 0x1DF8u))); /* 0x06538C..0x065394 */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x065396 */
        a4 = rd32(m, a5 + 0x1E0Au);                 /* 0x065398 */
        push_word(m, r, (uint16_t)d7);              /* 0x06539C */
        do {
            push_long(m, r, 0x000653AEu);           /* 0x06539E */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x0653A2 */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x0653A4 */
            if (d7 == 0u) {                         /* 0x0653A6 */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x0653AA */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x0653AE..0x0653B0 */
        r->a[7] += 2u;                              /* 0x0653B2 */
    }

    /* Bucket 7 */
    d7 = set_word(d7, (uint16_t)(0x0020u - rd16(m, a5 + 0x1DF6u))); /* 0x0653B4..0x0653BC */
    if ((uint16_t)d7 != 0u) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);       /* 0x0653BE */
        a4 = rd32(m, a5 + 0x1E06u);                 /* 0x0653C0 */
        push_word(m, r, (uint16_t)d7);              /* 0x0653C4 */
        do {
            push_long(m, r, 0x000653D6u);           /* 0x0653C6 */
            a0 = rd32(m, a4); a4 += 4u;             /* 0x0653CA */
            d7 = rd32(m, a0); a0 += 4u;             /* 0x0653CC */
            if (d7 == 0u) {                         /* 0x0653CE */
                pb_0653E6_sub(m, a0, &a4, &a6, &d0, &d1);
            } else {                                /* 0x0653D2 */
                pb_06541E_sub(m, r, &a0, &a1, &a2, &a3, &a4, &a6,
                              &d0, &d1, &d2, &d3, &d4, &d5, &d6, &d7);
            }
            r->a[7] += 4u;
        } while (pb_065294_dec(m, r));              /* 0x0653D6..0x0653D8 */
        r->a[7] += 2u;                              /* 0x0653DA */
    }

    wr32(m, a5 + 0x1DE6u, a6);                      /* 0x0653DC */
    r->a[7] += 56u;                                 /* 0x0653E0 movem.l (a7)+, d0-d7/a0-a4/a6 */
    r->a[7] += 4u;                                  /* 0x0653E4 rts */
    return 0;
}
