/* ROM 0x027552: palette fade task: after 0x78 frames fade two 32-colour sets into 0x4800/0x4880, stepping brightness D2 from 0xFE down to 0 */
#include "kk_auto.h"

int Kk_027552(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x027552u: break;
    case 0x02755Au: goto L_02755A;
    case 0x02757Eu: goto L_02757E;
    case 0x027596u: goto L_027596;
    default: return -1;
    }

    push_word(m, r, 0x0078u);                      /* 0x027552 */
    push_long(m, r, 0x0002755Au);                  /* 0x027556 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;

L_02755A:
    r->a[7] += 2u;                                 /* 0x02755A */
    push_long(m, r, r->a[6]);                      /* 0x02755C link.w a6,#-$80 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x80u;
    r->a[1] = r->a[6] - 0x80u;                     /* 0x027560 */
    r->d[2] = set_word(r->d[2], 0x00FEu);          /* 0x027564 */

L_027568:
    r->d[0] = set_word(r->d[0], 0x4800u);          /* 0x027568 */
    r->d[1] = 0x1Fu;                               /* 0x02756C */
    r->a[0] = 0x00029102u;                         /* 0x02756E */
    push_long(m, r, 0x00027576u);                  /* 0x027572 */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 1u);                           /* 0x027576 */
    push_long(m, r, 0x0002757Eu);                  /* 0x02757A jsr $a86 */
    r->pc = 0x000A86u;
    return 0;

L_02757E:
    r->a[7] += 2u;                                 /* 0x02757E */
    r->d[0] = set_word(r->d[0], 0x4880u);          /* 0x027580 */
    r->d[1] = 0x1Fu;                               /* 0x027584 */
    r->a[0] = 0x00029182u;                         /* 0x027586 */
    push_long(m, r, 0x0002758Eu);                  /* 0x02758A */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 2u);                           /* 0x02758E */
    push_long(m, r, 0x00027596u);                  /* 0x027592 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;

L_027596:
    r->a[7] += 2u;                                 /* 0x027596 */
    {
        uint16_t d2 = (uint16_t)((uint16_t)r->d[2] - 2u); /* 0x027598 */
        r->d[2] = set_word(r->d[2], d2);
        if (!(d2 & 0x8000u)) goto L_027568;        /* 0x02759A bpl */
    }
    push_long(m, r, 0x000275A0u);                  /* 0x02759C jsr $cfe */
    r->a[6] = rd32(m, 0x0040E162u);                /* 0x000CFE */
    wr16(m, r->a[6] - 2u, 0u);                     /* 0x000D04 */
    r->pc = 0x000A92u;                             /* 0x000D08 bra $a92 */
    return 0;
}
