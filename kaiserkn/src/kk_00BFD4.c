/* ROM 0x00BFD4: read EEPROM backup data via Kk_00C0FE, verify header/region/checksum, and unpack game settings into A5-relative globals */
#include "kk_auto.h"

/* Print an inline string (0x0022B2) at A0 with attribute 0x8F00; `ret` = address of the string. */
static void print_error(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t ret)
{
    uint32_t a1 = ret;
    uint8_t ch;

    r->d[6] = set_word(r->d[6], 0x8F00u);
    r->a[0] = a0;
    push_long(m, r, ret);
    while ((ch = rd8(m, a1++)) != 0u) {                         /* 0x0022B2..0x0022BA */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] &= 0xFFFFFF00u;
    r->a[1] = (a1 + 1u) & ~1u;                                  /* 0x0022BC..0x0022C8 */
    wr32(m, r->a[7], r->a[1]);
    r->a[7] += 4u;
}

int Kk_00BFD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, cnt;

    switch (r->pc) {                                                /* resume points; the test-switch wait 0x00C1B4 ends a segment */
    case 0x0000BFDCu: goto L_00BFDC;
    case 0x0000C050u: goto L_00C050;
    case 0x0000C0A4u: goto L_00C0A4;
    case 0x0000C0D2u: goto L_00C076;
    case 0x0000C0DAu: goto L_00C0DA;
    default: break;
    }

    /* 0x00BFD4: link.w a6, #$fffe */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    r->a[7] -= 2u;
    /* 0x00BFD8: clr.w -$2(a6) */
    wr16(m, r->a[6] - 2u, 0u);

L_00BFDC:
    /* 0x00BFDC: jsr $c0fe(pc) */
    push_long(m, r, 0x0000BFE0u);
    if (Kk_00C0FE(m, r) < 0) {
        return -1;
    }

    /* 0x00BFE0: tst.b $3156(a5) ; 0x00BFE4: smi.b d0 ; 0x00BFE6: ext.w d0 */
    d0w = (rd8(m, a5 + 0x3156u) & 0x80u) ? 0xFFFFu : 0x0000u;
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x00BFE8: move.w d0, -$7efa(a5) */
    wr16(m, a5 - 0x7EFAu, d0w);

    /* 0x00BFEC: lea.l $314c(a5), a2 */
    r->a[2] = a5 + 0x314Cu;
    /* 0x00BFF0: lea.l $bf74(pc), a0 */
    r->a[0] = 0x0000BF74u;
    /* 0x00BFF4: moveq #$4, d0 */
    r->d[0] = 4u;
    cnt = 4u;
    for (;;) {
        /* 0x00BFF6: cmpm.b (a2)+, (a0)+ */
        uint8_t b2 = rd8(m, r->a[2]);
        uint8_t b0 = rd8(m, r->a[0]);
        r->a[2] += 1u;
        r->a[0] += 1u;
        /* 0x00BFF8: dbne d0, $bff6 */
        if (b2 != b0) {
            goto L_00C0A0;                                          /* 0x00BFFC: bne.w $c0a0 */
        }
        cnt = (uint16_t)(cnt - 1u);
        r->d[0] = set_word(r->d[0], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    /* 0x00C000: move.w $1ffffe.l, d0 */
    d0w = rd16(m, 0x001FFFFEu);
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x00C006: cmp.b (a2)+, d0 */
    {
        uint8_t regb = rd8(m, r->a[2]);
        r->a[2] += 1u;
        if ((uint8_t)(d0w & 0xFFu) != regb) {
            goto L_00C07A;                                          /* 0x00C008: bne.w $c07a */
        }
    }

    /* 0x00C00C: jsr $c158(pc) */
    push_long(m, r, 0x0000C010u);
    if (Kk_00C158(m, r) < 0) {
        return -1;
    }
    /* 0x00C010: tst.w d6 ; 0x00C012: bne.w $c07a */
    if ((uint16_t)(r->d[6] & 0xFFFFu) != 0u) {
        goto L_00C07A;
    }

    /* 0x00C016: move.l $bf7a(pc), d0 */
    r->d[0] = rd32(m, 0x0000BF7Au);
    /* 0x00C01A: cmp.l (a2)+, d0 */
    {
        uint32_t v = rd32(m, r->a[2]);
        r->a[2] += 4u;
        if (r->d[0] != v) {
            goto L_00C0D6;                                          /* 0x00C01C: bne.w $c0d6 */
        }
    }

    /* 0x00C020: move.w $bf86(pc), d0 */
    d0w = rd16(m, 0x0000BF86u);
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x00C024: cmp.w $315e(a5), d0 */
    if (d0w != rd16(m, a5 + 0x315Eu)) {
        goto L_00C0F2;                                              /* 0x00C028: bne.w $c0f2 */
    }

    /* 0x00C02C: addq.l #$2, a2 */
    r->a[2] += 2u;
    /* 0x00C02E: move.b (a2)+, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2]);
    r->a[2] += 1u;
    /* 0x00C030: move.w d0, d1 */
    d1w = (uint16_t)(r->d[0] & 0xFFFFu);
    /* 0x00C032: lsr.w #$4, d1 */
    d1w = (uint16_t)(d1w >> 4);
    /* 0x00C034: andi.b #$f, d1 */
    d1w = (uint16_t)((d1w & 0xFF00u) | (d1w & 0x000Fu));
    r->d[1] = set_word(r->d[1], d1w);
    /* 0x00C038: move.w d1, -$1e84(a5) */
    wr16(m, a5 - 0x1E84u, d1w);
    /* 0x00C03C: andi.b #$f, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x0000000Fu);
    /* 0x00C040: move.b d0, -$1e81(a5) */
    wr8(m, a5 - 0x1E81u, (uint8_t)(r->d[0] & 0xFFu));

    /* 0x00C044: move.b (a2)+, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2]);
    r->a[2] += 1u;
    /* 0x00C046: cmpi.w #$2, $1ffffe.l ; 0x00C04E: bne.b $c062 */
    if (rd16(m, 0x001FFFFEu) == 2u) {
L_00C050:
        wr32(m, a5 - 0x1E80u, rd32(m, a5 - 0x1E84u));               /* 0x00C050 (region 2) */
        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        d0w = (uint16_t)((d0w >> 4) | (d0w << 12));                 /* 0x00C056 */
        d0w &= 0x000Fu;                                             /* 0x00C058 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a5 - 0x1E4Cu, d0w);                                 /* 0x00C05C..0x00C060 */
    } else {
        /* 0x00C062: move.w d0, d1 */
        d1w = (uint16_t)(r->d[0] & 0xFFFFu);
        /* 0x00C064: lsr.w #$4, d1 */
        d1w = (uint16_t)(d1w >> 4);
        /* 0x00C066: andi.b #$f, d1 */
        d1w = (uint16_t)((d1w & 0xFF00u) | (d1w & 0x000Fu));
        r->d[1] = set_word(r->d[1], d1w);
        /* 0x00C06A: move.w d1, -$1e80(a5) */
        wr16(m, a5 - 0x1E80u, d1w);
        /* 0x00C06E: andi.b #$f, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x0000000Fu);
        /* 0x00C072: move.b d0, -$1e7d(a5) */
        wr8(m, a5 - 0x1E7Du, (uint8_t)(r->d[0] & 0xFFu));
    }

L_00C076:
    /* 0x00C076: unlk a6 */
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x00C078: rts */
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;

L_00C07A:
    print_error(m, r, 0x0061C8BAu, 0x0000C088u);                    /* 0x00C07A..0x00C084; DATA 0x00C088-0x00C09B: "BACKUP DATA FAILED", NUL, pad */
    push_long(m, r, 0x0000C0A0u);                                   /* 0x00C09C: wait for the test switch */
    return Kk_00C176(m, r);
L_00C0A0:
    push_long(m, r, 0x0000C0A4u);                                   /* 0x00C0A0: write the factory settings */
    if (Kk_00C1F2(m, r) < 0) {
        return -1;
    }
L_00C0A4:
    if (rd8(m, a5 + 0x3149u) == 0u) {                               /* 0x00C0A4..0x00C0A8: write went well */
        d0w = rd8(m, r->a[6] - 2u);                                 /* 0x00C0AA */
        wr8(m, r->a[6] - 2u, (uint8_t)(d0w | 0x80u));
        if ((d0w & 0x80u) == 0u) {                                  /* 0x00C0AE: one retry */
            goto L_00BFDC;
        }
    }
    print_error(m, r, 0x0061C8B6u, 0x0000C0C0u);                    /* 0x00C0B2..0x00C0BC; DATA 0x00C0C0-0x00C0CD: "EEP-ROM ERROR", NUL */
    push_long(m, r, 0x0000C0D2u);                                   /* 0x00C0CE */
    return Kk_00C176(m, r);                                         /* then 0x00C0D2..0x00C0D4 = L_00C076 */

L_00C0D6:                                                           /* another program version wrote it */
    push_long(m, r, 0x0000C0DAu);                                   /* 0x00C0D6 */
    return Kk_00C176(m, r);
L_00C0DA:
    wr32(m, a5 + 0x3152u, rd32(m, 0x0000BF7Au));                    /* 0x00C0DA */
    wr16(m, a5 + 0x315Eu, rd16(m, 0x0000BF86u));                    /* 0x00C0E0 */
    wr16(m, a5 + 0x3160u, rd16(m, 0x0000BF88u));                    /* 0x00C0E6 */
    push_long(m, r, 0x0000C0F0u);                                   /* 0x00C0EC */
    if (Kk_00C116(m, r) < 0) {
        return -1;
    }
    goto L_00C0A4;                                                  /* 0x00C0F0 */
L_00C0F2:
    wr16(m, a5 + 0x315Eu, rd16(m, 0x0000BF86u));                    /* 0x00C0F2 */
    push_long(m, r, 0x0000C0FCu);                                   /* 0x00C0F8 */
    if (Kk_00C116(m, r) < 0) {
        return -1;
    }
    goto L_00C0A4;                                                  /* 0x00C0FC */
}
