/* ROM 0x00AFBC: round-result bonus tally task: shows each bonus line, waiting a fixed delay between them.
 * ROM 0x00B06A: Ghidra's separate entry for the displacement word of the tst.w $60(a3) at 0x00B068 (the post-tally test of the shared tail) inside this routine (covered by this translation). */
#include "kk_auto.h"

/* ROM 0x00B222: fourth bonus line; adds nothing until its own 3-frame wait (it yields at 0xB24C,
 * so the segment ends inside this callee). */
static int Kk_00AFBC_B222(const f3mem_t *m, f3regs_t *r)
{
    unsigned i;

    r->a[1] = 0x00B20Eu;                                    /* 0x00B222 */
    r->a[0] = r->a[5] + 0x3104u;                            /* 0x00B226 */
    for (i = 0; i < 10u; i++) {                             /* 0x00B22A..0x00B22E */
        wr16(m, r->a[0], rd16(m, r->a[1]));
        r->a[0] += 2u;
        r->a[1] += 2u;
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[0] = r->d[7];                                      /* 0x00B232 */
    push_long(m, r, 0x00B238u);                             /* 0x00B234 */
    if (Kk_00B496(m, r)) return -1;
    push_long(m, r, 0x00413104u);                           /* 0x00B238 */
    push_word(m, r, 0x005Eu);                               /* 0x00B23E */
    push_long(m, r, 0x00B246u);                             /* 0x00B242 */
    if (Kk_000C3E(m, r)) return -1;
    r->a[7] += 6u;                                          /* 0x00B246 */
    push_word(m, r, 3u);                                    /* 0x00B248 */
    push_long(m, r, 0x00B250u);                             /* 0x00B24C jsr $a86 */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_00AFBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t wait;

    switch (r->pc) {
    case 0x00AFE8u: goto L_AFE8;
    case 0x00AFFCu: goto L_AFFC;
    case 0x00B010u: goto L_B010;
    case 0x00B01Eu: goto L_B01E;
    case 0x00B02Cu: goto L_B02C;
    case 0x00B03Cu: goto L_B03C;
    case 0x00B04Au: goto L_B04A;
    case 0x00B058u: goto L_B058;
    case 0x00B066u: goto L_B066;
    default: break;
    }

    wr32(m, a5 - 0x7EE4u, 0u);                              /* 0x00AFBC */
    wr32(m, a5 - 0x7EECu, 0u);                              /* 0x00AFC0 */
    r->a[2] = rd32(m, a5 + 0x13B4u);                        /* 0x00AFC4 */
    r->a[3] = rd32(m, a5 + 0x13B8u);                        /* 0x00AFC8 */
    r->d[7] = 0u;                                           /* 0x00AFCC */
    if (!(rd8(m, a5 + 0x3146u) & 0x80u)) goto L_B030;       /* 0x00AFCE */
    if (rd16(m, a5 + 0x13A4u) != 2u) goto L_B030;           /* 0x00AFD4 */

    /* 0x00AFDC..0x00B02E (no capture reaches it yet) */
    push_long(m, r, 0x00AFE0u);
    if (Kk_00B0DC(m, r)) return -1;
    wait = 0x00AFE8u; push_word(m, r, 0x000Cu); goto yield;
L_AFE8:
    r->a[7] += 2u;
    push_long(m, r, 0x00AFEEu);                             /* 0x00AFEA */
    if (Kk_00B140(m, r)) return -1;
    wr16(m, a5 + 0x30C6u, 0x0090u);                         /* 0x00AFEE */
    wait = 0x00AFFCu; push_word(m, r, 0x000Cu); goto yield;
L_AFFC:
    r->a[7] += 2u;
    push_long(m, r, 0x00B002u);                             /* 0x00AFFE */
    if (Kk_00B1AC(m, r)) return -1;
    wr16(m, a5 + 0x30E6u, 0x0078u);                         /* 0x00B002 */
    wait = 0x00B010u; push_word(m, r, 0x000Cu); goto yield;
L_B010:
    r->a[7] += 2u;
    push_long(m, r, 0x00B016u);                             /* 0x00B012 */
    if (Kk_00B1FC(m, r)) return -1;
    wait = 0x00B01Eu; push_word(m, r, 0x000Cu); goto yield;
L_B01E:
    r->a[7] += 2u;
    push_long(m, r, 0x00B024u);                             /* 0x00B020 */
    return Kk_00AFBC_B222(m, r);
L_B02C:
    r->a[7] += 2u;
    goto L_B068;

L_B030:
    push_long(m, r, 0x00B034u);                             /* 0x00B030 */
    if (Kk_00B140(m, r)) return -1;
    wait = 0x00B03Cu; push_word(m, r, 0x000Fu); goto yield;
L_B03C:
    r->a[7] += 2u;
    push_long(m, r, 0x00B042u);                             /* 0x00B03E */
    if (Kk_00B1AC(m, r)) return -1;
    wait = 0x00B04Au; push_word(m, r, 0x000Fu); goto yield;
L_B04A:
    r->a[7] += 2u;
    push_long(m, r, 0x00B050u);                             /* 0x00B04C */
    if (Kk_00B1FC(m, r)) return -1;
    wait = 0x00B058u; push_word(m, r, 0x000Fu); goto yield;
L_B058:
    r->a[7] += 2u;
    push_long(m, r, 0x00B05Eu);                             /* 0x00B05A */
    return Kk_00AFBC_B222(m, r);
L_B066:
    r->a[7] += 2u;                                          /* 0x00B066 */

L_B068:
    if ((rd16(m, r->a[3] + 0x60u) & 0x8000u)                /* 0x00B068 */
        && rd16(m, 0x1FFFFEu) == 1u                         /* 0x00B06E */
        && (rd8(m, a5 + 0x3146u) & 0x80u))                  /* 0x00B078 */
        return -1;                                          /* 0x00B090 (no capture reaches it yet) */
    push_word(m, r, 0x003Cu);                               /* 0x00B07E */
    push_long(m, r, 0x00B086u);                             /* 0x00B082 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;

yield:
    push_long(m, r, wait);                                  /* jsr $a86 */
    r->pc = 0x000A86u;
    return 0;
}
