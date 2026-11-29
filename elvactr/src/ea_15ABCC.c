/* ROM 0x15ABCC: copy the object's (first,last) band-index pair at A4+0xD8 /
 * A4+0xDA into the gfx band at 0x626200 through 0x150F92, then arm the band by
 * clearing the A5+0x4DC8 flag.
 *
 *   15ABCC  move.w $d8(a4),d0
 *   15ABD0  move.w $da(a4),d2
 *   15ABD4  move.w d2,-(a7) ; 15ABD6 move.w d0,-(a7)
 *   15ABD8  pea.l 0x626200
 *   15ABDE  jsr 0x150F92      ; args: 4(SP)=dst, 8(SP)=word0, 0xA(SP)=word2
 *   15ABE4  lea.l 8(a7),a7
 *   15ABE8  move.w #$0,$4dc8(a5)
 *   15ABEE  rts */
#include "ea_auto.h"

int Ea_15ABCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00D8u)); /* 0x15ABCC */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00DAu)); /* 0x15ABD0 */

    push_word(m, r, (uint16_t)r->d[2]);             /* 0x15ABD4 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x15ABD6 move.w d0,-(a7) */
    push_long(m, r, 0x00626200u);                   /* 0x15ABD8 pea.l */
    push_long(m, r, 0x0015ABE4u);                   /* 0x15ABDE jsr 0x150F92 */
    Ea_150F92(m, r);                                /* pops the return address */

    r->a[7] += 8u;                                  /* 0x15ABE4 lea.l 8(a7),a7 */
    wr16(m, a5 + 0x4DC8u, 0u);                      /* 0x15ABE8 */
    r->a[7] += 4u;                                  /* 0x15ABEE rts */
    return 0;
}
