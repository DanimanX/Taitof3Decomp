/* ROM 0x029508: alternating task loop that toggles a byte flag at (a5)+0x40EF each frame and updates two palette/color-table ranges (0x620000 and 0x620200) via Kk_029DA8, yielding every frame via 0x000A86. */
#include "kk_auto.h"

int Kk_029508(const f3mem_t *m, f3regs_t *r)
{
    uint8_t flag;

    switch (r->pc) {
    case 0x00029508u:
        goto L_029508;
    case 0x00029562u:
        r->a[7] += 2u;                                             /* 0x029562 addq.l #$2, a7 */
        goto L_02950C;                                             /* 0x029564 bra.b $2950c */
    default:
        return -1;
    }

L_029508:
    wr8(m, r->a[5] + 0x40EFu, 0u);                                 /* 0x029508 sf.b $40ef(a5) */

L_02950C:
    flag = (uint8_t)(rd8(m, r->a[5] + 0x40EFu) + 1u);              /* 0x02950C addq.b #$1, $40ef(a5) */
    flag &= 1u;                                                    /* 0x029510 andi.b #$1, $40ef(a5) */
    wr8(m, r->a[5] + 0x40EFu, flag);
    if (flag != 0u) {                                              /* 0x029516 beq.b $2953a */
        r->a[0] = 0x00620000u;                                     /* 0x029518 lea.l $620000.l, a0 */
        r->d[0] = set_word(r->d[0], 0x0000u);                      /* 0x02951E move.w #$0, d0 */
        push_long(m, r, 0x00029528u);                              /* 0x029522 jsr $29da8.l */
        if (Kk_029DA8(m, r) < 0) {
            return -1;
        }
        r->a[0] = 0x00620200u;                                     /* 0x029528 lea.l $620200.l, a0 */
        r->d[0] = set_word(r->d[0], 0x0000u);                      /* 0x02952E move.w #$0, d0 */
        push_long(m, r, 0x00029538u);                              /* 0x029532 jsr $29da8.l */
        if (Kk_029DA8(m, r) < 0) {
            return -1;
        }
    } else {                                                       /* 0x029538 bra.b $2955a */
        r->a[0] = 0x00620000u;                                     /* 0x02953A lea.l $620000.l, a0 */
        r->d[0] = set_word(r->d[0], 0x0040u);                      /* 0x029540 move.w #$40, d0 */
        push_long(m, r, 0x0002954Au);                              /* 0x029544 jsr $29da8.l */
        if (Kk_029DA8(m, r) < 0) {
            return -1;
        }
        r->a[0] = 0x00620200u;                                     /* 0x02954A lea.l $620200.l, a0 */
        r->d[0] = set_word(r->d[0], 0x0010u);                      /* 0x029550 move.w #$10, d0 */
        push_long(m, r, 0x0002955Au);                              /* 0x029554 jsr $29da8.l */
        if (Kk_029DA8(m, r) < 0) {
            return -1;
        }
    }

    push_word(m, r, 0x0001u);                                      /* 0x02955A move.w #$1, -(a7) */
    push_long(m, r, 0x00029562u);                                  /* 0x02955E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
