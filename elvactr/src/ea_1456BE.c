/* ROM 0x1456BE: stage-intro banner. Gated on the script-VM countdown word at
 * A5+0x34FE: while it is nonzero the routine does nothing; once it reaches zero
 * it queues two text draws ("FINAL MISSION" at y=0x40 with the 0x80 flag,
 * "VERMILION SUN" at y=0x60) through the 0x12C348 dispatcher, variant index 1
 * (the 0x12C48C width pass + 0x12C40A record queue).
 *
 *   1456BE  tst.w A5+0x34FE ; beq -> 1456C8    ; else rts
 *   1456C8  push 1,0,0x80,0,0x1C,0x40,0xA0,string 0x145AF0 ; jsr 0x12C348
 *   1456F4  push 1,0,0,0,0x1C,0x60,0xA0,string 0x145AFE    ; jsr 0x12C348 */
#include "ea_auto.h"

int Ea_1456BE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x1456BE tst.w $34fe(a5) ; 0x1456C2 beq.w $1456c8 */
    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {
        r->a[7] += 4u;                          /* 0x1456C6 rts */
        return 0;
    }

    /* 0x1456C8..0x1456E4: (x=0xA0, y=0x40), attr 0x1C, 0/0x80/0, string, idx 1 */
    push_word(m, r, 0x0001u);                   /* 0x1456C8 */
    push_word(m, r, 0x0000u);                   /* 0x1456CC */
    push_word(m, r, 0x0080u);                   /* 0x1456D0 */
    push_word(m, r, 0x0000u);                   /* 0x1456D4 */
    push_word(m, r, 0x001Cu);                   /* 0x1456D8 */
    push_word(m, r, 0x0040u);                   /* 0x1456DC */
    push_word(m, r, 0x00A0u);                   /* 0x1456E0 */
    push_long(m, r, 0x00145AF0u);               /* 0x1456E4 string */
    push_long(m, r, 0x001456F0u);               /* 0x1456EA return address */
    if (Ea_12C348(m, r) < 0) return -1;
    r->a[7] += 0x12u;                           /* 0x1456F0 lea.l $12(a7),a7 */

    /* 0x1456F4..0x145710: (x=0xA0, y=0x60), attr 0x1C, 0/0/0, string, idx 1 */
    push_word(m, r, 0x0001u);                   /* 0x1456F4 */
    push_word(m, r, 0x0000u);                   /* 0x1456F8 */
    push_word(m, r, 0x0000u);                   /* 0x1456FC */
    push_word(m, r, 0x0000u);                   /* 0x145700 */
    push_word(m, r, 0x001Cu);                   /* 0x145704 */
    push_word(m, r, 0x0060u);                   /* 0x145708 */
    push_word(m, r, 0x00A0u);                   /* 0x14570C */
    push_long(m, r, 0x00145AFEu);               /* 0x145710 string */
    push_long(m, r, 0x0014571Cu);               /* 0x145716 return address */
    if (Ea_12C348(m, r) < 0) return -1;
    r->a[7] += 0x12u;                           /* 0x14571C lea.l $12(a7),a7 */

    r->a[7] += 4u;                              /* 0x145720 rts */
    return 0;
}
