/* ROM 0x0105B8: three-way status/credit text update, drawn into the F3 text
 * RAM at 0x61CE3C/0x61CE4A through 0x0069F4 (string copy) and 0x006A1E (hex
 * digits). If the byte at A5-0x7F2D is set it prints "FREE PLAY" (count word
 * 2); else if the word at A5-0x7850 is non-zero it writes 9 blanks and then
 * "ENJOY    " over the same cell; else it prints "CREDIT" and then the
 * two-char hex-style field seeded from A5-0x7F70 (one digit).
 *
 *   0105B8  tst.b  -0x7F2D(A5) ; bne.w 0x01063A
 *   0105C0  tst.w  -0x7850(A5) ; bne.b 0x010602
 *   0105C6  move.w #8,-(SP) ; pea 0x0061CE3C ; pea 0x010666 -> "CREDIT\0"
 *   0105D6  jsr 0x0069F4 ; lea 0xA(SP),SP
 *   0105E0  D0.w = (A5-0x7F70) ; move.w #8,-(SP) ; pea 0x0061CE4A
 *   0105EE  move.w #1,-(SP) ; move.l D0,-(SP) ; jsr 0x006A1E ; lea 0xC(SP),SP
 *   0105FE  bra.w 0x01065A
 *   010602  move.w #8,-(SP) ; pea 0x0061CE3C ; pea 0x010677 -> 9 blanks
 *   010612  jsr 0x0069F4 ; lea 0xA(SP),SP   (overwritten by the next call)
 *   01061C  move.w #8,-(SP) ; pea 0x0061CE3C ; pea 0x01066D -> "ENJOY    \0"
 *   01062C  jsr 0x0069F4 ; lea 0xA(SP),SP ; bra.w 0x01065A
 *   01063A  move.w #8,D0 ; move.w #2,D0 -> D0.w=2 (the #8 is dead)
 *   010642  move.w D0,-(SP) ; pea 0x0061CE3C
 *   01064A  pea 0x01065C -> "FREE PLAY\0" ; jsr 0x0069F4 ; lea 0xA(SP),SP
 *   01065A  rts
 *
 * The PC-relative peas resolve to 0x010666 / 0x010677 / 0x01066D / 0x01065C
 * (base = the extension word, 0x0105D2 / 0x01060E / 0x010628 / 0x01064C).
 * Only D0 changes (0x0105E0 writes it, and both callees return it in D0);
 * everything else is saved and restored by the callees. The rts pops the
 * caller's PC.
 *
 * Ea_0069F4 restores A7 from the saved return-address slot instead of from
 * the frame pointer, so after each call we set A7 explicitly to the value the
 * ROM's `lea 0xA(SP),SP` produces (the SP captured before the argument
 * pushes). */
#include "ea_auto.h"

int Ea_0105B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t base;

    if ((int8_t)rd8(m, a5 - 0x7F2Du) != 0) {            /* 0x0105B8 tst.b ; bne.w */
        /* 0x01063A: "FREE PLAY" (0x1065C), pushed count word = D0.w = 2 */
        base = r->a[7];
        r->d[0] = set_word(r->d[0], 0x0008u);           /* 0x01063A move.w #8,D0 */
        r->d[0] = set_word(r->d[0], 0x0002u);           /* 0x01063E move.w #2,D0 */
        push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x010642 move.w D0,-(SP) */
        push_long(m, r, 0x0061CE3Cu);                   /* 0x010644 pea 0x0061CE3C */
        push_long(m, r, 0x0001065Cu);                   /* 0x01064A pea $1065C(pc) */
        push_long(m, r, 0x00010656u);                   /* 0x010650 jsr -> 0x010656 */
        Ea_0069F4(m, r);
        r->a[7] = base;                                 /* 0x010656 lea 0xA(SP),SP */
    } else if (rd16(m, a5 - 0x7850u) != 0) {            /* 0x0105C0 tst.w ; bne.b */
        /* 0x010602: 9 blanks at 0x61CE3C, then "ENJOY    " over them */
        base = r->a[7];
        push_word(m, r, 0x0008u);                       /* 0x010602 move.w #8,-(SP) */
        push_long(m, r, 0x0061CE3Cu);                   /* 0x010606 pea 0x0061CE3C */
        push_long(m, r, 0x00010677u);                   /* 0x01060C pea $10677(pc) */
        push_long(m, r, 0x00010618u);                   /* 0x010612 jsr -> 0x010618 */
        Ea_0069F4(m, r);
        r->a[7] = base;                                 /* 0x010618 lea 0xA(SP),SP */

        base = r->a[7];
        push_word(m, r, 0x0008u);                       /* 0x01061C move.w #8,-(SP) */
        push_long(m, r, 0x0061CE3Cu);                   /* 0x010620 pea 0x0061CE3C */
        push_long(m, r, 0x0001066Du);                   /* 0x010626 pea $1066D(pc) */
        push_long(m, r, 0x00010632u);                   /* 0x01062C jsr -> 0x010632 */
        Ea_0069F4(m, r);
        r->a[7] = base;                                 /* 0x010632 lea 0xA(SP),SP */
        /* 0x010636 bra.w 0x01065A */
    } else {
        /* 0x0105C6: "CREDIT\0", then the field built from A5-0x7F70 */
        base = r->a[7];
        push_word(m, r, 0x0008u);                       /* 0x0105C6 move.w #8,-(SP) */
        push_long(m, r, 0x0061CE3Cu);                   /* 0x0105CA pea 0x0061CE3C */
        push_long(m, r, 0x00010666u);                   /* 0x0105D0 pea $10666(pc) */
        push_long(m, r, 0x000105DCu);                   /* 0x0105D6 jsr -> 0x0105DC */
        Ea_0069F4(m, r);
        r->a[7] = base;                                 /* 0x0105DC lea 0xA(SP),SP */

        base = r->a[7];
        r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7F70u)); /* 0x0105E0 */
        push_word(m, r, 0x0008u);                       /* 0x0105E4 move.w #8,-(SP) */
        push_long(m, r, 0x0061CE4Au);                   /* 0x0105E8 pea 0x0061CE4A */
        push_word(m, r, 0x0001u);                       /* 0x0105EE move.w #1,-(SP) */
        push_long(m, r, r->d[0]);                       /* 0x0105F2 move.l D0,-(SP) */
        push_long(m, r, 0x000105FAu);                   /* 0x0105F4 jsr -> 0x0105FA */
        Ea_006A1E(m, r);
        r->a[7] = base;                                 /* 0x0105FA lea 0xC(SP),SP */
        /* 0x0105FE bra.w 0x01065A */
    }

    r->a[7] = sp + 4u;                                  /* 0x01065A rts pops the PC */
    return 0;
}
