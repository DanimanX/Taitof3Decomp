/* ROM 0x01EB46: advance throw table A1 if anim frame matches A2+0x62, scan free sprite slot off A2+0xAA, and update throw frame via 0x01E952, Kk_0075F8, and Kk_0066DE. */
#include "kk_auto.h"

int Kk_01EB46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t d0w;
    int rc;

    d0w = rd16(m, a4);                                             /* 0x01EB46 move.w $0(a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a2 + 0x62u)) {                              /* 0x01EB4A..0x01EB4E cmp.w $62(a2),d0 ; bne.b $1eb54 */
        a1 += 0x0Cu;                                               /* 0x01EB50 lea.l $c(a1),a1 */
        r->a[1] = a1;
    }

    a0 = rd32(m, a2 + 0xAAu);                                      /* 0x01EB54 movea.l $aa(a2),a0 */
    while (rd16(m, a0) != 0u) {                                    /* 0x01EB58..0x01EB60 tst.w (a0) ; beq.b $1eb62 ; lea.l $a(a0),a0 ; bra.b $1eb58 */
        a0 += 0x0Au;
    }
    r->a[0] = a0;

    push_long(m, r, 0x0001EB66u);                                  /* 0x01EB62 jsr $1e952(pc) */
    Kk_01E952(m, r);

    push_long(m, r, 0x0001EB6Au);                                  /* 0x01EB66 jsr $75f8.w */
    rc = Kk_0075F8(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, r->a[3]);                                      /* 0x01EB6A movem.l d6/a1/a3,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0001EB72u);                                  /* 0x01EB6E jsr $66de.w */
    r->pc = 0x0066DEu;
    rc = Kk_0066DE(m, r);
    if (rc < 0) {
        return rc;
    }
    if (r->pc == 0x000A86u) return 0;                             /* yielded: the task resumes at 0x01EB72 */
    r->d[6] = rd32(m, r->a[7] + 0u);                               /* 0x01EB72 movem.l (a7)+,d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->a[7] += 4u;                                                 /* 0x01EB76 rts */
    return 0;
}
