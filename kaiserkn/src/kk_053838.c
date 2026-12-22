/* ROM 0x053838: spawn a pair of task type-3 objects via Kk_000CDC depending on whether A0 == 0x41138A. */
#include "kk_auto.h"

static int spawn_pair_053838(const f3mem_t *m, f3regs_t *r, uint32_t arg1, uint32_t ret1,
                             uint32_t arg2, uint32_t ret2)
{
    int rc;

    push_long(m, r, arg1);                                         /* move.l #arg1,-(a7) */
    push_word(m, r, 3u);                                           /* move.w #$3,-(a7) */
    push_long(m, r, ret1);                                         /* jsr $cdc.w */
    rc = Kk_000CDC(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 6u;                                                 /* addq.l #$6,a7 */

    push_long(m, r, arg2);                                         /* move.l #arg2,-(a7) */
    push_word(m, r, 3u);                                           /* move.w #$3,-(a7) */
    push_long(m, r, ret2);                                         /* jsr $cdc.w */
    rc = Kk_000CDC(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 6u;                                                 /* addq.l #$6,a7 */
    return 0;
}

int Kk_053838(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (r->a[0] == 0x0041138Au) {                                  /* 0x053838..0x05383E cmpa.l #$41138a,a0 ; beq.w $53866 */
        rc = spawn_pair_053838(m, r, 0x00056748u, 0x00053874u,     /* 0x053866..0x053874 */
                               0x0005690Eu, 0x00053884u);          /* 0x053876..0x053884 */
    } else {
        rc = spawn_pair_053838(m, r, 0x0005686Au, 0x00053850u,     /* 0x053842..0x053850 */
                               0x00056814u, 0x00053860u);          /* 0x053852..0x053860 ; 0x053862 bra.w $53886 */
    }
    if (rc < 0) {
        return rc;
    }

    r->a[7] += 4u;                                                 /* 0x053886 rts */
    return 0;
}
