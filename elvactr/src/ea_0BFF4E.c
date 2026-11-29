/* ROM 0x0BFF4E: object state test — unless the word flag at +0xB2 is set,
 * return 0xFFFFFFFF when the long at object +0x76 equals the state table's
 * +0x0E or +0x18 entry, else 0:
 *
 *   0BFF4E  tst.w $b2(a4)      ; flag word
 *   0BFF52  bne.b $bff64       ; nonzero -> return 0
 *   0BFF54  move.l $76(a4),d0  ; current key
 *   0BFF58  cmp.l $e(a3),d0    ; == state table +0x0E ?
 *   0BFF5C  beq.b $bff68       ; yes -> -1
 *   0BFF5E  cmp.l $18(a3),d0   ; == state table +0x18 ?
 *   0BFF62  beq.b $bff68       ; yes -> -1
 *   0BFF64  moveq #0,d0        ; no match -> 0
 *   0BFF66  rts
 *   0BFF68  moveq #-1,d0       ; match -> 0xFFFFFFFF
 *   0BFF6A  rts
 *
 * Only D0 changes; no memory is written. */
#include "ea_auto.h"

int Ea_0BFF4E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a3 = r->a[3];
    uint32_t key;

    /* 0BFF4E tst.w $b2(a4) ; 0BFF52 bne.b $bff64 */
    if ((int16_t)rd16(m, r->a[4] + 0x00B2u) != 0) {
        r->d[0] = 0u;                                  /* 0BFF64 moveq #0,d0 */
        r->a[7] = r->a[7] + 4u;                        /* 0BFF66 rts */
        return 0;
    }

    key = rd32(m, r->a[4] + 0x0076u);                  /* 0BFF54 move.l $76(a4),d0 */
    if (key == rd32(m, a3 + 0x000Eu)                   /* 0BFF58 cmp.l $e(a3),d0 */
        || key == rd32(m, a3 + 0x0018u)) {             /* 0BFF5E cmp.l $18(a3),d0 */
        r->d[0] = 0xFFFFFFFFu;                         /* 0BFF68 moveq #-1,d0 */
        r->a[7] = r->a[7] + 4u;                        /* 0BFF6A rts */
        return 0;
    }

    r->d[0] = 0u;                                      /* 0BFF64 moveq #0,d0 */
    r->a[7] = r->a[7] + 4u;                            /* 0BFF66 rts */
    return 0;
}
