/* ROM 0x00491C: queue motion mode 4 for the next free record in the command
 * ring and seed the pending position words from the A4 state block:
 *
 *   00491C  move.w #$4,-$abe(a5)          ; motion id that 0x0B948A dispatches on
 *   004922  bra.b $496c
 *   00496C  move.w $46(a4),-$ac2(a5)      ; X base
 *   004972  move.w $4a(a4),-$ac0(a5)      ; Y base
 *   004978  D0.w = $52(a4) ; D1.w = $54(a4)
 *   004980  add.w D0,-$ac2(a5) ; add.w D1,-$ac0(a5)
 *   004988  D0.w = $a8(a4) ; add.w D0,-$ac2(a5)
 *   004990  D0.w = $aa(a4) ; add.w D0,-$ac0(a5)
 *   004998  move.w $ac(a4),-$ac4(a5)      ; direction flag
 *   00499E  jsr 0x0B948A                  ; pop the command ring, arm the record (A2)
 *   0049A4  rts
 *
 * Only Work RAM at A5-0xABE..A5-0xAC0 and the record fields written by
 * 0x0B948A change; D0/D1/A0/A1/A2/A6 come back from that callee. */
#include "ea_auto.h"

int Ea_00491C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t w;

    wr16(m, a5 - 0x0ABEu, 4u);                        /* 0x00491C */
                                                      /* 0x004922 bra.b $496c */
    wr16(m, a5 - 0x0AC2u, rd16(m, a4 + 0x46u));       /* 0x00496C */
    wr16(m, a5 - 0x0AC0u, rd16(m, a4 + 0x4Au));       /* 0x004972 */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x52u)); /* 0x004978 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x54u)); /* 0x00497C */

    w = (uint16_t)(rd16(m, a5 - 0x0AC2u) + (uint16_t)r->d[0]);
    wr16(m, a5 - 0x0AC2u, w);                         /* 0x004980 */
    w = (uint16_t)(rd16(m, a5 - 0x0AC0u) + (uint16_t)r->d[1]);
    wr16(m, a5 - 0x0AC0u, w);                         /* 0x004984 */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xA8u)); /* 0x004988 */
    w = (uint16_t)(rd16(m, a5 - 0x0AC2u) + (uint16_t)r->d[0]);
    wr16(m, a5 - 0x0AC2u, w);                         /* 0x00498C */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xAAu)); /* 0x004990 */
    w = (uint16_t)(rd16(m, a5 - 0x0AC0u) + (uint16_t)r->d[0]);
    wr16(m, a5 - 0x0AC0u, w);                         /* 0x004994 */

    wr16(m, a5 - 0x0AC4u, rd16(m, a4 + 0xACu));       /* 0x004998 */

    push_long(m, r, 0x0049A4u);                       /* 0x00499E jsr 0x0B948A */
    if (Ea_0B948A(m, r) != 0) return -1;

    r->a[7] = sp + 4u;                                /* 0x0049A4 rts */
    return 0;
}
