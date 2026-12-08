/* ROM 0x04F748: choose a target pointer (A1) from an object field at A4+8
 * against two world-space points, depending on the mode byte at A5-0x34EF:
 *
 *   04F748  D0 = (A4+8).l ; D1 = 0 ; D4 = byte(A5-0x34EF)
 *   04F752  if D4.b == 0 -> 0x04F788
 *   04F754  if !(D4.b & 2) -> 0x04F788
 *   04F75A  if !(D4.b & 1) -> 0x04F78E
 *   04F760  dist1 = |(D0,D1.w)-(A5-0x34E4,0)| (jsr 0xB7B6), D4.w = dist1.w
 *   04F776  dist2 = |(D0,D1.w)-(A5-0x33E4,0)| (jsr 0xB7B6)
 *   04F782  if dist2.w <=u D4.w -> 0x04F78E ; D1.w = D4.w
 *   04F788  A1 = A5-0x34EC ; rts
 *   04F78E  A1 = A5-0x33EC ; rts
 *
 * Only D0-D4 (and the callee's D2/D3/A0), A0, A1 and A7 change. */
#include "gl_auto.h"

int Gl_04F748(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = rd32(m, r->a[4] + 8u);               /* 0x04F748 move.l $8(a4),d0 */
    uint32_t d1 = 0u;                                  /* 0x04F74C moveq #0,d1 */
    uint32_t d4 = rd8(m, a5 - 0x34EFu);                /* 0x04F74E move.b -$34ef(a5),d4 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (d4 & 0xFFu);
    r->a[7] = sp;

    if ((d4 & 0xFFu) == 0u) {                          /* 0x04F752 beq.b */
        r->a[1] = a5 - 0x34ECu;                        /* 0x04F788 */
        r->a[7] += 4u;
        return 0;
    }
    if ((d4 & 0x02u) == 0u) {                          /* 0x04F758 beq.b */
        r->a[1] = a5 - 0x34ECu;                        /* 0x04F788 */
        r->a[7] += 4u;
        return 0;
    }
    if ((d4 & 0x01u) == 0u) {                          /* 0x04F75E beq.b */
        r->a[1] = a5 - 0x33ECu;                        /* 0x04F78E */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x04F760 movem.l d0-d1,-(a7) */
    wr32(m, sp - 8u, d0);
    wr32(m, sp - 4u, d1);
    r->a[7] = sp - 8u;

    r->d[2] = rd32(m, a5 - 0x34E4u);                   /* 0x04F764 */
    r->d[3] = 0u;                                      /* 0x04F768 moveq #0,d3 */
    push_long(m, r, 0x04F770u);                        /* 0x04F76A jsr $b7b6 */
    Gl_00B7B6(m, r);

    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x04F770 move.w d1,d4 */

    r->a[7] = sp - 8u;                                 /* 0x04F772 movem.l (a7)+,d0-d1 */
    r->d[0] = rd32(m, sp - 8u);
    r->d[1] = rd32(m, sp - 4u);

    r->d[2] = rd32(m, a5 - 0x33E4u);                   /* 0x04F776 */
    r->d[3] = 0u;                                      /* 0x04F77A moveq #0,d3 */
    push_long(m, r, 0x04F782u);                        /* 0x04F77C jsr $b7b6 */
    Gl_00B7B6(m, r);

    if ((uint16_t)(r->d[1] & 0xFFFFu) <= (uint16_t)(r->d[4] & 0xFFFFu)) { /* 0x04F782 cmp.w d4,d1 ; bls */
        r->a[1] = a5 - 0x33ECu;                        /* 0x04F78E */
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[4] & 0xFFFFu); /* 0x04F786 move.w d4,d1 */
    r->a[1] = a5 - 0x34ECu;                            /* 0x04F788 */
    r->a[7] += 4u;
    return 0;
}
