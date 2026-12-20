/* ROM 0x02751C: palette fade task: after 0x3C frames fade 32 colours into 0x3980, stepping brightness D2 from 0xE0 down to 0 */
#include "kk_auto.h"

int Kk_02751C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002751Cu: goto L_02751C;
    case 0x00027524u: goto L_027524;
    case 0x00027548u: goto L_027548;
    default: return -1;
    }

L_02751C: /* 0x02751C (no capture reaches it yet, not counted) */
    push_word(m, r, 0x003Cu);                                   /* 0x02751C move.w #$3c, -(a7) */
    push_long(m, r, 0x00027524u);                               /* 0x027520 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027524: /* 0x027524 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                              /* 0x027524 addq.l #$2, a7 */
    push_long(m, r, r->a[6]);                                   /* 0x027526 link.w a6, #-$80 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x80u;
    r->a[1] = r->a[6] - 0x80u;                                  /* 0x02752A lea.l -$80(a6), a1 */
    r->d[2] = set_word(r->d[2], 0x00E0u);                       /* 0x02752E move.w #$e0, d2 */
    r->d[0] = set_word(r->d[0], 0x3980u);                       /* 0x027532 move.w #$3980, d0 */
    r->d[1] = 0x1Fu;                                            /* 0x027536 moveq #$1f, d1 */
    r->a[0] = 0x00028B02u;                                      /* 0x027538 lea.l $28b02(pc), a0 */

L_02753C:
    push_long(m, r, 0x00027540u);                               /* 0x02753C jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 0x0003u);                                   /* 0x027540 move.w #$3, -(a7) */
    push_long(m, r, 0x00027548u);                               /* 0x027544 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027548:
    r->a[7] += 2u;                                              /* 0x027548 addq.l #$2, a7 */
    {
        uint16_t d2w = (uint16_t)((uint16_t)r->d[2] - 2u);      /* 0x02754A subq.w #$2, d2 */
        r->d[2] = set_word(r->d[2], d2w);
        if ((d2w & 0x8000u) == 0u) goto L_02753C;               /* 0x02754C bpl.b $2753c */
    }
    push_long(m, r, 0x00027552u);                               /* 0x02754E jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                             /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                  /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                                          /* 0x000D08 bra.w $a92 */
    return 0;
}
