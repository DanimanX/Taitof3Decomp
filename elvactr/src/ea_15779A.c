/* ROM 0x15779A: hand the random spawner 0x15045E a spawn request for object
 * table entry 2 at the object A4, with arg1 = word[0x46(A4)] (x),
 * arg2 = word[0x4A(A4)] - 0x10 (y), arg3 = 2 (0x1504D2 table entry) and
 * arg4 = 1 (1-in-1 gate: the roll is disabled), then drop the four argument
 * words:
 *
 *   15779A  move.w $4a(a4),d0
 *   15779E  subi.w #$10,d0
 *   1577A2  move.w #$1,-(a7)
 *   1577A6  move.w #$2,-(a7)
 *   1577AA  move.w d0,-(a7)
 *   1577AC  move.w $46(a4),-(a7)
 *   1577B0  jsr $15045E.l
 *   1577B6  addq.w #$8,a7
 *   1577B8  rts
 *
 * 0x15045E saves and restores D1/D2/A0, so besides the writes it makes
 * itself only D0 (0 on the spawn path) and the stack differ. It returns -1
 * when the id it rolls picks an init handler its dispatch table does not have
 * yet (this capture rolls 0x15CEF8): that path is not decompiled, hence the
 * pass-through below. */
#include "ea_auto.h"

int Ea_15779A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    int rc;

    /* 0x15779A move.w $4a(a4),d0 ; 0x15779E subi.w #$10,d0 (word op) */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x4Au) - 0x10u));
    r->d[0] = d0;

    /* 0x1577A2..0x1577AC arguments pushed high-to-low: arg4, arg3, arg2, arg1 */
    push_word(m, r, 0x0001u);                          /* 0x1577A2 #$1 */
    push_word(m, r, 0x0002u);                          /* 0x1577A6 #$2 */
    push_word(m, r, (uint16_t)d0);                     /* 0x1577AA */
    push_word(m, r, rd16(m, a4 + 0x46u));              /* 0x1577AC */

    /* 0x1577B0 jsr $15045E.l: pushes its own return address, pops it on rts */
    push_long(m, r, 0x1577B6u);
    rc = Ea_15045E(m, r);

    r->a[7] += 8u;      /* 0x1577B6 addq.w #$8,a7: discard the 4 word args */
    r->a[7] += 4u;      /* 0x1577B8 rts: pop the caller's PC */
    return rc < 0 ? -1 : 0;   /* 0x15045E stopped at an init handler it does
                               * not dispatch (0x15CEF8): path not decompiled */
}
