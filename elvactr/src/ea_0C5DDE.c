/* ROM 0x0C5DDE: refresh two 4x4 descriptor strips in the playfield gfx RAM
 * (0x61C082 and 0x61C0C6) from the source blocks recorded at A5+0x1C8A and
 * A5+0x1C94, copying each 0x200-byte block to 0x61EC00 / 0x61EE00 first:
 *
 *   0C5DDE  a4 = A5+0x1C8A ; a3 = 0x61EC00 ; a2 = 0x61C082 ; d7 = 0x60
 *   0C5DF0  bsr 0x0C5E06
 *   0C5DF4  a4 = A5+0x1C94 ; a3 = 0x61EE00 ; a2 = 0x61C0C6 ; d7 = 0x70
 *   0C5E06  long 2(a4) < 0 (busy) or == long 6(a4) (already copied) -> rts
 *           word (a4) < 0 -> mark both longs -1 and clear 128 longs at a3
 *           else copy 128 longs src->a3, fill 4 rows of 4 words (0x78 apart)
 *   0C5F70  rts
 *
 * The copy path changes A1 and D0; both records are empty in gameplay, which
 * is why the routine is only reached through injected calls. */
#include "ea_auto.h"

static int ea_0c5dde_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0C5DDE..0x0C5DF0 */
    r->a[4] = a5 + 0x1C8Au;
    r->a[3] = 0x0061EC00u;
    r->a[2] = 0x0061C082u;
    r->d[7] = 0x00000060u;                         /* 0x0C5DEE moveq #$60,d7 */
    push_long(m, r, 0x0C5DF4u);                    /* 0x0C5DF0 bsr.w $c5e06 */
    Ea_0C5E06(m, r);

    /* 0x0C5DF4..0x0C5E04 */
    r->a[4] = a5 + 0x1C94u;
    r->a[3] = 0x0061EE00u;
    r->a[2] = 0x0061C0C6u;
    r->d[7] = 0x00000070u;                         /* 0x0C5E04 moveq #$70,d7 */
    /* 0x0C5E06 falls through to callee */
    Ea_0C5E06(m, r);

    r->a[7] += 4u;                                 /* the rts pops the caller's PC */
    return 0;
}

/* 0x0C5DDE leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C5DDE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0c5dde_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
