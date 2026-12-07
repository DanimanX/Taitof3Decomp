/* ROM 0x03368C: emit a fixed 34-slot command list into the buffer at A0, which
 * walks DOWN 8 bytes per slot, copying parameter words out of the table at A4
 * (A4 also walks down 2 bytes per word and skips 16 bytes per group); the list
 * is closed by (D5|0x900), D1, D4 and one more table word:
 *
 *   03368C  addq.l #$8,A4
 *   03368E  subq #8,A0 ; move.w #$7500,(A0) ; move.w -(A4),-(A0)   (x4, last imm $CD00)
 *   0336B6  lea.l $10(A4),A4        ; groups 2..4, three table words each
 *   033730  subq #8,A0 ; ori.w #$900,D5 ; move.w D5,(A0)
 *   033738  move.l D1,-(A0) ; move.w D4,-(A0) ; move.w -(A4),-(A0)
 *   03373E  rts
 *
 * Net effect: A0 -= 0x100, A4 += 0x18, D5 low word |= 0x900 (the 0x28 low byte
 * of D5 survives the OR); the 30 table/immediate slots plus the D5/D1/D4/table
 * trailer are written into the buffer A0 pointed at on entry. */
#include "gl_auto.h"

/* one list slot: A0 -= 8, store an immediate word there (subq #8,A0 / move.w #imm,(A0)) */
static void slot_imm(const f3mem_t *m, uint32_t *a0, uint16_t v)
{
    *a0 -= 8u;
    wr16(m, *a0, v);
}

/* one list slot fed from the table: move.w -(A4),-(A0)
 * (source EA first: A4 -= 2 and read, then A0 -= 8 and store) */
static void slot_tbl(const f3mem_t *m, uint32_t *a0, uint32_t *a4)
{
    *a4 -= 2u;
    *a0 -= 8u;
    wr16(m, *a0, rd16(m, *a4));
}

int Gl_03368C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t sp = r->a[7];

    a4 += 8u;                                    /* 0x03368C addq.l #$8,A4 */

    /* group 1: 0x03368E .. 0x0336B4 */
    slot_imm(m, &a0, 0x7500u);                   /* 0x03368E subq / 0x033690 move.w #$7500,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x033694 subq / 0x033696 move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x033698 subq / 0x03369A move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x03369E subq / 0x0336A0 move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x0336A2 subq / 0x0336A4 move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336A8 subq / 0x0336AA move.w -(A4),(A0) */
    slot_imm(m, &a0, 0xCD00u);                   /* 0x0336AC subq / 0x0336AE move.w #$CD00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336B2 subq / 0x0336B4 move.w -(A4),(A0) */
    a4 += 0x10u;                                 /* 0x0336B6 lea.l $10(A4),A4 */

    /* group 2: 0x0336BA .. 0x0336E0 */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x0336BA subq / 0x0336BC move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336C0 subq / 0x0336C2 move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x0336C4 subq / 0x0336C6 move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336CA subq / 0x0336CC move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x0336CE subq / 0x0336D0 move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336D4 subq / 0x0336D6 move.w -(A4),(A0) */
    slot_imm(m, &a0, 0xCD00u);                   /* 0x0336D8 subq / 0x0336DA move.w #$CD00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336DE subq / 0x0336E0 move.w -(A4),(A0) */
    a4 += 0x10u;                                 /* 0x0336E2 lea.l $10(A4),A4 */

    /* group 3: 0x0336E6 .. 0x03370C */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x0336E6 subq / 0x0336E8 move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336EC subq / 0x0336EE move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x0336F0 subq / 0x0336F2 move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x0336F6 subq / 0x0336F8 move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x0336FA subq / 0x0336FC move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x033700 subq / 0x033702 move.w -(A4),(A0) */
    slot_imm(m, &a0, 0xCD00u);                   /* 0x033704 subq / 0x033706 move.w #$CD00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x03370A subq / 0x03370C move.w -(A4),(A0) */
    a4 += 0x10u;                                 /* 0x03370E lea.l $10(A4),A4 */

    /* group 4: 0x033712 .. 0x03372E (three table words only) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x033712 subq / 0x033714 move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x033718 subq / 0x03371A move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x03371C subq / 0x03371E move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x033722 subq / 0x033724 move.w -(A4),(A0) */
    slot_imm(m, &a0, 0x7D00u);                   /* 0x033726 subq / 0x033728 move.w #$7D00,(A0) */
    slot_tbl(m, &a0, &a4);                       /* 0x03372C subq / 0x03372E move.w -(A4),(A0) */

    /* 0x033730 subq #8,A0 ; 0x033732 ori.w #$900,D5 ; 0x033736 move.w D5,(A0)
     * ori.w only touches the low word, and it ORs: the 0x28 in D5 survives. */
    a0 -= 8u;
    d5 = (d5 & 0xFFFF0000u) | ((d5 | 0x0900u) & 0xFFFFu);
    wr16(m, a0, (uint16_t)d5);

    a0 -= 4u;                                    /* 0x033738 move.l D1,-(A0) */
    wr32(m, a0, d1);

    a0 -= 2u;                                    /* 0x03373A move.w D4,-(A0) */
    wr16(m, a0, (uint16_t)d4);

    a4 -= 2u;                                    /* 0x03373C move.w -(A4),-(A0) */
    a0 -= 2u;
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;                                /* A0 = entry A0 - 0x100 */
    r->a[4] = a4;                                /* A4 = entry A4 + 0x18 */
    r->d[5] = d5;                                /* D5 low word |= 0x900 */
    r->a[7] = sp + 4u;                           /* 0x03373E rts pops the caller's PC */
    return 0;
}
