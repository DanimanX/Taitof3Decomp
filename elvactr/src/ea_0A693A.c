/* ROM 0x0A693A: seed the 96-long stage entity index at A5-0xC68 (0x407398)
 * with the record addresses A5-0x1568 + 0x18*i, and store the index base at
 * A5-0xAE8 (0x407518):
 *
 *   0A693A  a0 = A5-0x1568 (0x406A98)
 *   0A693E  a1 = A5-0xC68  (0x407398)
 *   0A6942  long(A5-0xAE8) = a1
 *   0A6946  moveq #$5f,d0                  (full 32-bit D0 = 0x5F: clears high)
 *   0A6948  long(a1) = a0 ; a1 += 4 ; a0 += 0x18 ; dbra d0,$0a6948  (96 times)
 *   0A6952  rts
 *
 * D0 ends 0x0000FFFF from the DBcc, A0 = 0x406A98+0x900, A1 = 0x407398+0x180. */
#include "ea_auto.h"

int Ea_0A693A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                    /* 0x0A693A lea.l -$1568(a5) */
    uint32_t a1 = a5 - 0x0C68u;                    /* 0x0A693E lea.l -$c68(a5) */
    uint32_t i;

    wr32(m, a5 - 0x0AE8u, a1);                     /* 0x0A6942 move.l a1,-$ae8(a5) */
    r->d[0] = 0x0000005Fu;                         /* 0x0A6946 moveq #$5f,d0 */
    for (i = 0; i < 96u; i++) {                    /* 0x0A6948..0x0A694E */
        wr32(m, a1, a0);
        a1 += 4u;
        a0 += 0x18u;
    }
    r->d[0] = 0x0000FFFFu;                         /* DBcc ends at -1 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x0A6952 rts */
    return 0;
}
