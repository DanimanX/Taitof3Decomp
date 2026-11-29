/* ROM 0x0C6238: walk the four 0x3C-byte records at A5+0x9AC, and for each
 * record whose leading word has bit 15 set, call 0x0C6590 then 0x0C6548.
 * Only D7 (moveq/dbra) and A4 (lea walk) change; the calls do the real work. */
#include "ea_auto.h"

int Ea_0C6238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;
    int i;

    r->d[7] = 3u;                                  /* 0x0C6238 moveq #$3,d7 */
    a4 = a5 + 0x09ACu;                             /* 0x0C623A lea.l $9ac(a5),a4 */

    for (i = 0; i < 4; i++) {
        /* 0x0C623E tst.w (a4) ; 0x0C6240 bpl.b $c624a : bit 15 clear skips */
        if ((int16_t)rd16(m, a4) < 0) {
            r->a[4] = a4;                          /* the callees work on (A4) */
            push_long(m, r, 0x0C6246u);            /* 0x0C6242 bsr.w $c6590 */
            Ea_0C6590(m, r);
            r->a[4] = a4;
            push_long(m, r, 0x0C624Au);            /* 0x0C6246 bsr.w $c6548 */
            Ea_0C6548(m, r);
            r->a[4] = a4;                          /* A4 still points at this record */
        }
        a4 += 0x0000003Cu;                         /* 0x0C624A lea.l $3c(a4),a4 */
        /* 0x0C624E dbra d7,$c623e : low word only, runs 4 times from 3 to -1 */
        r->d[7] = (r->d[7] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((r->d[7] - 1u) & 0xFFFFu);
    }

    r->a[4] = a4;                                  /* A4 left at record 3 + 0x3C */
    r->a[7] = r->a[7] + 4u;                        /* 0x0C6252 rts pops caller PC */
    return 0;
}
