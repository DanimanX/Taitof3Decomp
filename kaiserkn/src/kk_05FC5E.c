/* ROM 0x05FC5E: D0.b = 0 when the pad of player D7 has any direction or button pressed, else 0xFF (in: D0.b = 0 also tests the start and coin bytes) */
#include "kk_auto.h"

int Kk_05FC5E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->a[1]);                                          /* 0x05FC5E movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    r->a[0] = a5 + 0x138Au;                                            /* 0x05FC62 lea.l $138a(a5), a0 */
    r->a[1] = a5 + 0x138Eu;                                            /* 0x05FC66 lea.l $138e(a5), a1 */
    if ((uint8_t)r->d[7] == 0u) goto L_05FC76;                         /* 0x05FC6A..0x05FC6C tst.b d7 ; beq.b $5fc76 */
    r->a[0] = a5 + 0x138Cu;                                            /* 0x05FC6E lea.l $138c(a5), a0 */
    r->a[1] = a5 + 0x1390u;                                            /* 0x05FC72 lea.l $1390(a5), a1 */
L_05FC76:
    if ((uint8_t)r->d[0] != 0u) goto L_05FC90;                         /* 0x05FC76..0x05FC78 tst.b d0 ; bne.b $5fc90 */
    if (rd8(m, r->a[1]) != 0xFFu) goto L_05FCD8;                       /* 0x05FC7A..0x05FC7E cmpi.b #$ff, (a1) ; bne.w $5fcd8 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x05FC82 move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0xF0u); /* 0x05FC84 andi.b #$f0, d0 */
    if ((uint8_t)r->d[0] != 0xF0u) goto L_05FCD8;                      /* 0x05FC88..0x05FC8C cmpi.b #$f0, d0 ; bne.w $5fcd8 */
L_05FC90:
    if ((rd8(m, r->a[1] + 0x1u) & 0x1u) == 0u) goto L_05FCDE;          /* 0x05FC90..0x05FC96 btst.b #$0, $1(a1) ; beq.b $5fcde */
    if ((rd8(m, r->a[1] + 0x1u) & 0x2u) == 0u) goto L_05FCDE;          /* 0x05FC98..0x05FC9E btst.b #$1, $1(a1) ; beq.b $5fcde */
    if ((rd8(m, r->a[1] + 0x1u) & 0x4u) == 0u) goto L_05FCDE;          /* 0x05FCA0..0x05FCA6 btst.b #$2, $1(a1) ; beq.b $5fcde */
    if ((rd8(m, r->a[1] + 0x1u) & 0x8u) == 0u) goto L_05FCDE;          /* 0x05FCA8..0x05FCAE btst.b #$3, $1(a1) ; beq.b $5fcde */
    if ((rd8(m, r->a[0] + 0x1u) & 0x10u) == 0u) goto L_05FCDE;         /* 0x05FCB0..0x05FCB6 btst.b #$4, $1(a0) ; beq.b $5fcde */
    if ((rd8(m, r->a[0] + 0x1u) & 0x20u) == 0u) goto L_05FCDE;         /* 0x05FCB8..0x05FCBE btst.b #$5, $1(a0) ; beq.b $5fcde */
    if ((rd8(m, r->a[0] + 0x1u) & 0x40u) == 0u) goto L_05FCDE;         /* 0x05FCC0..0x05FCC6 btst.b #$6, $1(a0) ; beq.b $5fcde */
    if ((rd8(m, r->a[0] + 0x1u) & 0x80u) == 0u) goto L_05FCDE;         /* 0x05FCC8..0x05FCCE btst.b #$7, $1(a0) ; beq.b $5fcde */
    goto L_05FCD8;                                                     /* 0x05FCD0 bra.b $5fcd8 */
L_05FCD2:
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x05FCD2 movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05FCD6 rts  */
    return 0;
L_05FCD8:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                         /* 0x05FCD8 move.b #$ff, d0 */
    goto L_05FCD2;                                                     /* 0x05FCDC bra.b $5fcd2 */
L_05FCDE:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00u;                         /* 0x05FCDE move.b #$0, d0 */
    goto L_05FCD2;                                                     /* 0x05FCE2 bra.b $5fcd2 */
}
