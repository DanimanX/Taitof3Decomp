/* ROM 0x063676: publish the two analog stick inputs into the 0x40E8E2 block:
 * low nibble of A5-0x7F08 -> byte 0x40E8E2, sign of A5-0x7F0A -> byte 0x40E8E3
 * (+1 / -1), and (A5-0x7F0A & 0x1F) - 0x0F -> word 0x40E8E4. Leaf, D0 ends
 * with the third value.
 *
 *   063676  move.w -$7f08(a5),d0 ; andi.w #$f,d0 ; move.b d0,$68e2(a5)
 *   063682  moveq #$1,d0 ; tst.w -$7f0a(a5) ; bpl ; moveq #$ff,d0
 *   06368C  move.b d0,$68e3(a5)
 *   063690  move.w -$7f0a(a5),d0 ; andi.w #$1f,d0 ; subi.w #$f,d0
 *   06369C  move.w d0,$68e4(a5) ; rts
 */
#include "gl_auto.h"

int Gl_063676(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t w;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7F08u); /* 0x063676 move.w -$7f08(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x000Fu);   /* 0x06367A andi.w #$f,d0 */
    wr8(m, a5 + 0x68E2u, (uint8_t)(r->d[0] & 0xFFu));           /* 0x06367E move.b d0,$68e2(a5) */

    r->d[0] = 0x00000001u;                          /* 0x063682 moveq #$1,d0 */
    w = rd16(m, a5 - 0x7F0Au);                      /* 0x063684 tst.w -$7f0a(a5) */
    if ((w & 0x8000u) != 0u) {                      /* 0x063688 bpl.b */
        r->d[0] = 0xFFFFFFFFu;                      /* 0x06368A moveq #$ff,d0 */
    }
    wr8(m, a5 + 0x68E3u, (uint8_t)(r->d[0] & 0xFFu)); /* 0x06368C move.b d0,$68e3(a5) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;          /* 0x063690 move.w -$7f0a(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x001Fu);   /* 0x063694 andi.w #$1f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((r->d[0] & 0xFFFFu) - 0x000Fu);        /* 0x063698 subi.w #$f,d0 */
    wr16(m, a5 + 0x68E4u, (uint16_t)r->d[0]);       /* 0x06369C move.w d0,$68e4(a5) */

    r->a[7] = sp + 4u;                              /* 0x0636A0 rts */
    return 0;
}
