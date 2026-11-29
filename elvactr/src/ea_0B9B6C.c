/* ROM 0x0B9B6C: walk the 16-byte records at A0 while each record's first word
 * is non-negative and <= (A5+0x1BAC - 0xE0), flagging A5-0x862 = 0xFFFF for
 * every record skipped; stop at the first failing record.
 *
 *   0B9B6C  move.w $1bac(a5),d0     ; D0.w = counter base
 *   0B9B70  subi.w #$E0,d0          ; D0.w -= 0xE0 (word arithmetic)
 *   0B9B74  tst.w  (a0)             ; loop head: signed test of the record word
 *   0B9B76  blt.b  0B9B88           ; negative -> done
 *   0B9B78  cmp.w  (a0),d0          ; D0.w vs record word (signed)
 *   0B9B7A  blt.b  0B9B88           ; D0 below it -> done
 *   0B9B7C  lea.l  $10(a0),a0       ; next record
 *   0B9B80  move.w #$ffff,-$862(a5); set the flag
 *   0B9B86  bra.b  0B9B74
 *   0B9B88  rts
 *
 * No callees. Only D0.w, A0 and the word at A5-0x862 change; nothing is
 * pushed, so SP only advances by the rts pop. */
#include "ea_auto.h"

int Ea_0B9B6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0;
    int16_t v;

    d0 = rd16(m, a5 + 0x1BACu);                    /* 0x0B9B6C move.w $1bac(a5),d0 */
    d0 = (uint16_t)(d0 - 0xE0u);                   /* 0x0B9B70 subi.w #$e0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)d0;

    for (;;) {
        v = (int16_t)rd16(m, a0);                  /* 0x0B9B74 tst.w (a0) */
        if (v < 0)                                 /* 0x0B9B76 blt.b 0B9B88 */
            break;
        if ((int16_t)d0 < v)                       /* 0x0B9B78 cmp.w (a0),d0 ; 0x0B9B7A blt */
            break;
        a0 += 0x10u;                               /* 0x0B9B7C lea.l $10(a0),a0 */
        wr16(m, a5 - 0x862u, 0xFFFFu);             /* 0x0B9B80 move.w #$ffff,-$862(a5) */
    }                                              /* 0x0B9B86 bra.b 0B9B74 */

    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                        /* 0x0B9B88 rts pops the return address */
    return 0;
}
