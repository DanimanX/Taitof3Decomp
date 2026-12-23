/* ROM 0x01EB46: advance throw table A1 if anim frame matches A2+0x62, scan free sprite slot off A2+0xAA, and update throw frame via 0x01E952, Kk_0075F8, and Kk_0066DE. */
#include "kk_auto.h"

/* ROM 0x01E952: pick facing width A2+0x1C from A1+8 / A1+0xA by screen-edge delta and A2+0x0C bit 0. */
static int sKk_01E952(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    d0w = (uint16_t)(rd16(m, a5 + 0x615Eu) + 0x00A0u - rd16(m, a2 + 4u)); /* 0x01E952..0x01E95A */
    r->d[0] = set_word(r->d[0], d0w);

    if ((int16_t)d0w > 0x0040) {                                   /* 0x01E95E..0x01E962 cmpi.w #$40,d0 ; bgt.b $1e96c */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) {                  /* 0x01E96C..0x01E972 btst #$0,$c(a2) ; bne.b $1e984 */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                 /* 0x01E974 move.w $8(a1),$1c(a2) */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x01E984 move.w $a(a1),$1c(a2) */
        }
    } else if ((int16_t)d0w < 0x0040) {                            /* 0x01E964..0x01E968 cmpi.w #$40,d0 ; blt.b $1e97c */
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x01E97C..0x01E982 btst #$0,$c(a2) ; bne.b $1e974 */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                 /* 0x01E974 move.w $8(a1),$1c(a2) */
        } else {
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x01E984 move.w $a(a1),$1c(a2) */
        }
    }

    r->a[7] += 4u;                                                 /* 0x01E96A / 0x01E97A / 0x01E98A rts */
    return 0;
}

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
    sKk_01E952(m, r);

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
