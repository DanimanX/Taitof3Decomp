/* ROM 0x171058: insert the sort key at A0+0x5E into the 10-entry (12-byte
 * stride) table at A5+0x4E3A, highest key first: find the first entry whose
 * key is smaller, shift the entries above it up by one and store
 * {key, A5-0x6104, A0+6, 0}. When no entry matches, D1 = 0 and nothing is
 * written. */
#include "ea_auto.h"

int Ea_171058(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a0 = r->a[0];
    const uint32_t sp = r->a[7];
    uint32_t a1, a2;

    r->d[0] = rd32(m, a0 + 0x005Eu);               /* 0x171058 move.l $5e(a0),d0 */
    a1 = a5 + 0x4E3Au;                             /* 0x17105C lea.l $4e3a(a5),a1 */
    r->d[1] = 1u;                                  /* 0x171060 moveq #$1,d1 */

    for (;;) {
        /* 0x171062 cmp.l (a1),d0 ; 0x171064 bgt.w $17107a */
        if ((int32_t)r->d[0] > (int32_t)rd32(m, a1)) {
            /* 0x17107A lea.l $40cea6.l,a2 */
            a2 = 0x0040CEA6u;
            for (;;) {
                if (a2 == 0x0040CE3Au)             /* 0x171080 cmpa.l #$40ce3a,a2 ; beq.w $1710ac */
                    break;
                if (a2 == a1)                      /* 0x17108A cmpa.l a1,a2 ; beq.w $1710ac */
                    break;
                wr32(m, a2, rd32(m, a2 - 0x000Cu));        /* 0x171090 move.l -$c(a2),(a2) */
                wr16(m, a2 + 0x0004u, rd16(m, a2 - 0x0008u)); /* 0x171094 */
                wr16(m, a2 + 0x0006u, rd16(m, a2 - 0x0006u)); /* 0x17109A */
                wr32(m, a2 + 0x0008u, rd32(m, a2 - 0x0004u)); /* 0x1710A0 */
                a2 -= 0x000Cu;                     /* 0x1710A6 lea.l -$c(a2),a2 */
            }
            r->a[2] = a2;                          /* A2 is left at the insert slot */

            wr32(m, a1, r->d[0]);                  /* 0x1710AC move.l d0,(a1) */
            wr16(m, a1 + 0x0004u, rd16(m, a5 - 0x6104u)); /* 0x1710AE */
            wr16(m, a1 + 0x0006u, rd16(m, a0 + 0x0006u)); /* 0x1710B4 */
            wr32(m, a1 + 0x0008u, 0u);             /* 0x1710BA move.l #$0,$8(a1) */
            r->a[1] = a1;
            r->a[7] = sp + 4u;
            return 0;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x171068 addq.w #$1,d1 */
        a1 += 0x000Cu;                             /* 0x17106A lea.l $c(a1),a1 */
        if ((int16_t)(uint16_t)r->d[1] > (int16_t)0x000A) /* 0x17106E cmpi.w #$a,d1 ; ble.b $171062 */
            break;
    }
    r->a[1] = a1;                                  /* A1 past the last entry */
    r->d[1] = set_word(r->d[1], 0u);               /* 0x171074 clr.w d1 */
    r->a[7] = sp + 4u;                             /* 0x1710C2 rts */
    return 0;
}
