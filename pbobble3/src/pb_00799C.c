/* partial 0x00799C: service-menu switch test loop (yield via 0x0010F2, handle input/DIP display modes, exit via 0x008246 rts). */
#include "pb_auto.h"

/* ROM 0x0010F2: push format-0 exception frame for task yield and jump to 0x001108 dispatcher. */
static int yield_10f2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t saved_sr = (uint16_t)r->sr;

    push_long(m, r, ret_pc);                        /* jsr $10f2.l */
    wr16(m, r->a[5] - 0x250Cu, saved_sr);           /* 0x0010F2 move.w sr, -$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700, sr */
    wr32(m, r->a[7] - 2u, rd32(m, r->a[7]));        /* 0x0010FA move.l (a7), -$2(a7) */
    wr16(m, r->a[7] + 2u, 0u);                      /* 0x0010FE clr.w $2(a7) */
    r->a[7] -= 2u;                                  /* 0x001102 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x001104 move.w -$250c(a5), -(a7) */
    r->pc = 0x00001108u;                            /* 0x001108 scheduler entry */
    return 0;
}

typedef struct {
    uint16_t attr;
    uint16_t off;
    uint32_t str;
    uint16_t bit;
    uint8_t src_sel; /* 0=none, 3=d3, 4=d4, 6=d6, 7=d7, 1=0x407960 */
    uint8_t set_a2;
    uint32_t pc;     /* address of first move.w #attr, -(a7) */
} sw_item_t;

static int emit_items(const f3mem_t *m, f3regs_t *r, const sw_item_t *items, uint32_t count)
{
    uint32_t i;
    int rc;

    for (i = 0; i < count; i++) {
        uint32_t p = items[i].pc;
        uint32_t ret5688 = p + 16u; /* move.w(4) + pea.w(4) + pea.l(6) + jsr(a3)(2) */
        uint32_t d0_ptr;
        uint32_t src_addr = 0u;

        if (r->a[3] != 0x00005688u) {
            return -1;
        }
        push_word(m, r, items[i].attr);             /* move.w #attr, -(a7) */
        push_long(m, r, r->a[4] + items[i].off);    /* pea.l off(a4) */
        push_long(m, r, items[i].str);              /* pea.l str.l */
        push_long(m, r, ret5688);                   /* jsr (a3) */
        if ((rc = Pb_005688(m, r)) < 0) {
            return rc;
        }
        if (items[i].src_sel == 0u) {
            continue;
        }
        d0_ptr = r->d[0];
        if (items[i].set_a2) {
            r->a[2] = d0_ptr;                       /* movea.l d0, a2 */
        }
        switch (items[i].src_sel) {
        case 3u: src_addr = r->d[3]; break;
        case 4u: src_addr = r->d[4]; break;
        case 6u: src_addr = r->d[6]; break;
        case 7u: src_addr = r->d[7]; break;
        case 1u: src_addr = 0x00407960u; break;
        default: return -1;
        }
        if (r->d[2] != 0x000078DCu) {
            return -1;
        }
        push_word(m, r, items[i].bit);              /* move.w #bit, -(a7) */
        push_long(m, r, d0_ptr);                    /* move.l d0/a2, -(a7) */
        push_long(m, r, src_addr);                  /* move.l src, -(a7) / pea $407960 */
        r->a[0] = r->d[2];                          /* movea.l d2, a0 */
        /* 78DC call size: 4+2+2(or 6 for 0x407960)+2+2 = 12 (or 16 for 0x407960) */
        push_long(m, r, ret5688 + (items[i].set_a2 ? 2u : 0u) + ((items[i].src_sel == 1u) ? 16u : 12u));
        if ((rc = Pb_0078DC(m, r)) < 0) {
            return rc;
        }
    }
    return 0;
}

static const sw_item_t k_block1[] = {
    { 8u, 0x0186u, 0x00031711u, 0x0002u, 6u, 0u, 0x00007A82u },
    { 8u, 0x01A8u, 0x0003171Au, 0x0001u, 6u, 0u, 0x00007A9Eu },
    { 8u, 0x0286u, 0x00031723u, 0x0010u, 6u, 0u, 0x00007ABAu },
    { 8u, 0x02A8u, 0x0003172Cu, 0x0020u, 6u, 0u, 0x00007AD6u },
    { 2u, 0x0488u, 0x00031735u, 0x0000u, 0u, 0u, 0x00007AF2u },
    { 8u, 0x0486u, 0x0003173Eu, 0x0080u, 3u, 0u, 0x00007B02u },
    { 8u, 0x0586u, 0x00031747u, 0x0010u, 3u, 0u, 0x00007B1Eu },
    { 8u, 0x0686u, 0x00031750u, 0x0020u, 3u, 0u, 0x00007B3Au },
    { 8u, 0x0786u, 0x00031759u, 0x0040u, 3u, 0u, 0x00007B56u },
    { 8u, 0x0886u, 0x00031762u, 0x0001u, 3u, 0u, 0x00007B72u },
    { 8u, 0x0986u, 0x0003176Bu, 0x0002u, 3u, 0u, 0x00007B8Eu },
    { 8u, 0x0A86u, 0x00031774u, 0x0004u, 3u, 0u, 0x00007BAAu },
    { 8u, 0x0B86u, 0x0003177Du, 0x0008u, 3u, 0u, 0x00007BC6u },
    { 6u, 0x04AAu, 0x00031786u, 0x0000u, 0u, 0u, 0x00007BE2u },
    { 8u, 0x04A8u, 0x0003173Eu, 0x0080u, 4u, 0u, 0x00007BF2u },
    { 8u, 0x05A8u, 0x00031747u, 0x0010u, 4u, 0u, 0x00007C0Eu },
    { 8u, 0x06A8u, 0x00031750u, 0x0020u, 4u, 0u, 0x00007C2Au },
    { 8u, 0x07A8u, 0x00031759u, 0x0040u, 4u, 0u, 0x00007C46u },
    { 8u, 0x08A8u, 0x00031762u, 0x0001u, 4u, 0u, 0x00007C62u },
    { 8u, 0x09A8u, 0x0003176Bu, 0x0002u, 4u, 0u, 0x00007C7Eu },
    { 8u, 0x0AA8u, 0x00031774u, 0x0004u, 4u, 0u, 0x00007C9Au },
    { 8u, 0x0BA8u, 0x0003177Du, 0x0008u, 4u, 1u, 0x00007CB6u }
};

static const sw_item_t k_block2[] = {
    { 8u, 0x0186u, 0x0003178Fu, 0x0001u, 6u, 0u, 0x00007CDCu },
    { 8u, 0x0206u, 0x0003179Au, 0x0002u, 6u, 0u, 0x00007CF8u },
    { 8u, 0x0286u, 0x000317A5u, 0x0004u, 6u, 0u, 0x00007D14u },
    { 8u, 0x0306u, 0x000317B0u, 0x0008u, 6u, 0u, 0x00007D30u },
    { 8u, 0x01A8u, 0x000317BBu, 0x0010u, 6u, 0u, 0x00007D4Cu },
    { 8u, 0x0228u, 0x000317C6u, 0x0020u, 6u, 0u, 0x00007D68u },
    { 8u, 0x02A8u, 0x000317D1u, 0x0040u, 6u, 0u, 0x00007D84u },
    { 8u, 0x0328u, 0x000317DCu, 0x0080u, 6u, 0u, 0x00007DA0u },
    { 2u, 0x0408u, 0x00031735u, 0x0000u, 0u, 0u, 0x00007DBCu },
    { 8u, 0x0486u, 0x000317E7u, 0x0080u, 3u, 0u, 0x00007DCCu },
    { 8u, 0x0506u, 0x000317F2u, 0x0010u, 3u, 0u, 0x00007DE8u },
    { 8u, 0x0586u, 0x000317FDu, 0x0020u, 3u, 0u, 0x00007E04u },
    { 8u, 0x0606u, 0x00031808u, 0x0040u, 3u, 0u, 0x00007E20u },
    { 8u, 0x0686u, 0x00031813u, 0x0001u, 3u, 0u, 0x00007E3Cu },
    { 8u, 0x0706u, 0x0003181Eu, 0x0002u, 3u, 0u, 0x00007E58u },
    { 8u, 0x0786u, 0x00031829u, 0x0004u, 3u, 0u, 0x00007E74u },
    { 8u, 0x0806u, 0x00031834u, 0x0008u, 3u, 0u, 0x00007E90u },
    { 6u, 0x042Au, 0x00031786u, 0x0000u, 0u, 0u, 0x00007EACu },
    { 8u, 0x04A8u, 0x000317E7u, 0x0080u, 4u, 0u, 0x00007EBCu },
    { 8u, 0x0528u, 0x000317F2u, 0x0010u, 4u, 0u, 0x00007ED8u },
    { 8u, 0x05A8u, 0x000317FDu, 0x0020u, 4u, 0u, 0x00007EF4u },
    { 8u, 0x0628u, 0x00031808u, 0x0040u, 4u, 0u, 0x00007F10u },
    { 8u, 0x06A8u, 0x00031813u, 0x0001u, 4u, 0u, 0x00007F2Cu },
    { 8u, 0x0728u, 0x0003181Eu, 0x0002u, 4u, 0u, 0x00007F48u },
    { 8u, 0x07A8u, 0x00031829u, 0x0004u, 4u, 0u, 0x00007F64u },
    { 8u, 0x0828u, 0x00031834u, 0x0008u, 4u, 0u, 0x00007F80u },
    { 3u, 0x0908u, 0x0003183Fu, 0x0000u, 0u, 0u, 0x00007F9Cu }
};

static const sw_item_t k_block3[] = {
    { 8u, 0x0986u, 0x000317E7u, 0x0080u, 7u, 0u, 0x00007FB0u },
    { 8u, 0x0A06u, 0x000317F2u, 0x0010u, 7u, 0u, 0x00007FCCu },
    { 8u, 0x0A86u, 0x000317FDu, 0x0020u, 7u, 0u, 0x00007FE8u },
    { 8u, 0x0B06u, 0x00031808u, 0x0040u, 7u, 0u, 0x00008004u },
    { 8u, 0x0B86u, 0x00031813u, 0x0001u, 7u, 0u, 0x00008020u },
    { 8u, 0x0C06u, 0x0003181Eu, 0x0002u, 7u, 0u, 0x0000803Cu },
    { 8u, 0x0C86u, 0x00031829u, 0x0004u, 7u, 0u, 0x00008058u },
    { 8u, 0x0D06u, 0x00031834u, 0x0008u, 7u, 0u, 0x00008074u },
    { 5u, 0x092Au, 0x00031848u, 0x0000u, 0u, 0u, 0x00008090u },
    { 8u, 0x09A8u, 0x000317E7u, 0x0080u, 1u, 0u, 0x000080A0u },
    { 8u, 0x0A28u, 0x000317F2u, 0x0010u, 1u, 0u, 0x000080C0u },
    { 8u, 0x0AA8u, 0x000317FDu, 0x0020u, 1u, 0u, 0x000080E0u },
    { 8u, 0x0B28u, 0x00031808u, 0x0040u, 1u, 0u, 0x00008100u },
    { 8u, 0x0BA8u, 0x00031813u, 0x0001u, 1u, 0u, 0x00008120u },
    { 8u, 0x0C28u, 0x0003181Eu, 0x0002u, 1u, 0u, 0x00008140u },
    { 8u, 0x0CA8u, 0x00031829u, 0x0004u, 1u, 0u, 0x00008160u },
    { 8u, 0x0D28u, 0x00031834u, 0x0008u, 1u, 1u, 0x00008180u }
};

int Pb_00799C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1;
    int rc;

    switch (r->pc) {
    case 0x0000799Cu: goto L_00799C;
    case 0x000079A2u: goto L_0079A2;
    default: return -1;
    }

L_00799C:
    return yield_10f2(m, r, 0x000079A2u);           /* 0x00799C jsr $10f2.l */

L_0079A2:
    if (r->a[3] != 0x00005688u) {
        return -1;
    }
    push_word(m, r, 5u);                            /* 0x0079A2 move.w #$5, -(a7) */
    push_long(m, r, r->a[4] + 0x0098u);             /* 0x0079A6 pea.l $98(a4) */
    push_long(m, r, 0x00031705u);                   /* 0x0079AA pea.l $31705.l */
    push_long(m, r, 0x000079B2u);                   /* 0x0079B0 jsr (a3) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    push_word(m, r, 5u);                            /* 0x0079B2 move.w #$5, -(a7) */
    push_long(m, r, r->a[4] + 0x0E10u);             /* 0x0079B6 pea.l $e10(a4) */
    push_long(m, r, 0x000316DCu);                   /* 0x0079BA pea.l $316dc.l */
    push_long(m, r, 0x000079C2u);                   /* 0x0079C0 jsr (a3) */
    if ((rc = Pb_005688(m, r)) < 0) return rc;

    r->a[7] += 0x14u;                               /* 0x0079C2 lea.l $14(a7), a7 */

    {                                               /* 0x0079C6..0x007A00 check inputs 407951/55/59/5D/61 */
        static const uint32_t k_in[5] = {
            0x00407951u, 0x00407955u, 0x00407959u, 0x0040795Du, 0x00407961u
        };
        int any = 0;
        int i;
        for (i = 0; i < 5; i++) {
            uint8_t b = rd8(m, k_in[i]);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            if (b != 0u) {
                any = 1;
                break;
            }
        }
        if (any) {                                  /* 0x007A04..0x007A78 */
            int32_t state = (int32_t)(int8_t)(r->d[5] & 0xFFu);
            uint32_t d0_sub = (uint32_t)state - 4u; /* 0x007A06..0x007A08 extb.l d0 ; subq.l #$4, d0 */
            r->d[0] = d0_sub;
            if (d0_sub <= 0xFFFFFFFBu && d0_sub != 0u) {
                /* unreachable because 0..4 => d0_sub in {0xFFFFFFFC..0} */
            }
            if ((uint32_t)state <= 4u) {            /* 0x007A0A bhi.w $7a7a */
                int16_t disp = (int16_t)rd16(m, 0x00007A20u + (int32_t)(int16_t)d0_sub * 2); /* 0x007A0E */
                uint32_t target = (uint32_t)(0x00007A18 + (int32_t)disp);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)disp;
                switch (target) {
                case 0x00007A22u:                   /* 0x007A22 */
                    d0 = (r->d[0] & 0xFFFFFF00u) | (rd8(m, 0x00407955u) & 0x80u);
                    r->d[0] = d0;
                    r->d[5] = ((d0 & 0xFFu) != 0u) ? 1u : 0xFFFFFFFFu;
                    break;
                case 0x00007A32u:                   /* 0x007A32 */
                    d0 = (r->d[0] & 0xFFFFFF00u) | (rd8(m, 0x00407955u) & 0x80u);
                    r->d[0] = d0;
                    r->d[5] = ((d0 & 0xFFu) != 0u) ? 2u : 0xFFFFFFFFu;
                    break;
                case 0x00007A42u:                   /* 0x007A42 */
                    d0 = (r->d[0] & 0xFFFFFF00u) | (rd8(m, 0x00407955u) & 0x80u);
                    r->d[0] = d0;
                    r->d[5] = ((d0 & 0xFFu) != 0u) ? 3u : 0xFFFFFFFFu;
                    break;
                case 0x00007A52u:                   /* 0x007A52 */
                    d0 = (r->d[0] & 0xFFFFFF00u) | (rd8(m, 0x00407951u) & 0x02u);
                    r->d[0] = d0;
                    r->d[5] = ((d0 & 0xFFu) != 0u) ? 4u : 0xFFFFFFFFu;
                    break;
                case 0x00007A62u:                   /* 0x007A62 */
                    d0 = (r->d[0] & 0xFFFFFF00u) | (rd8(m, 0x00407955u) & 0x80u);
                    r->d[0] = d0;
                    if ((d0 & 0xFFu) != 0u) {
                        r->d[5] = 5u;               /* 0x007A6E moveq #$5, d5 */
                        push_long(m, r, 0x00007A76u); /* 0x007A70 jsr $5830.l */
                        if ((rc = Pb_005830(m, r)) < 0) return rc;
                    } else {
                        r->d[5] = 0xFFFFFFFFu;      /* 0x007A78 moveq #$ff, d5 */
                    }
                    break;
                default:
                    return -1;
                }
            }
        }
    }

    if ((r->d[5] & 0xFFu) == 5u) {                  /* 0x007A7A..0x007A7E cmpi.b #$5, d5 ; beq.w $7cdc */
        if ((rc = emit_items(m, r, k_block2, sizeof(k_block2) / sizeof(k_block2[0]))) < 0) return rc;
        r->a[7] += 0x1FEu;                          /* 0x007FAC lea.l $1fe(a7), a7 */
        if ((rc = emit_items(m, r, k_block3, sizeof(k_block3) / sizeof(k_block3[0]))) < 0) return rc;
        r->a[7] += 0x14Au;                          /* 0x0081A2 lea.l $14a(a7), a7 */

        r->a[0] = r->d[3];                          /* 0x0081A6 movea.l d3, a0 */
        d0 = (r->d[0] & 0xFFFFFF00u) | (rd8(m, r->a[0]) & 0x80u);
        if ((d0 & 0xFFu) != 0u) {                   /* 0x0081AE */
            wr8(m, 0x00407964u, (uint8_t)(rd8(m, 0x00407964u) & 0xFEu));
        } else {
            wr8(m, 0x00407964u, (uint8_t)(rd8(m, 0x00407964u) | 0x01u));
        }
        r->a[0] = r->d[4];                          /* 0x0081C2 movea.l d4, a0 */
        d0 = (d0 & 0xFFFFFF00u) | (rd8(m, r->a[0]) & 0x80u);
        if ((d0 & 0xFFu) != 0u) {                   /* 0x0081CA */
            wr8(m, 0x00407964u, (uint8_t)(rd8(m, 0x00407964u) & 0xFDu));
        } else {
            wr8(m, 0x00407964u, (uint8_t)(rd8(m, 0x00407964u) | 0x02u));
        }
        r->a[0] = r->d[7];                          /* 0x0081DE movea.l d7, a0 */
        d0 = (d0 & 0xFFFFFF00u) | (rd8(m, r->a[0]) & 0x80u);
        if ((d0 & 0xFFu) != 0u) {                   /* 0x0081E6 */
            wr8(m, 0x00407965u, (uint8_t)(rd8(m, 0x00407965u) & 0xFEu));
        } else {
            wr8(m, 0x00407965u, (uint8_t)(rd8(m, 0x00407965u) | 0x01u));
        }
        d0 = (d0 & 0xFFFFFF00u) | (rd8(m, 0x00407960u) & 0x80u); /* 0x0081FA */
        r->d[0] = d0;
        if ((d0 & 0xFFu) != 0u) {                   /* 0x008204 */
            wr8(m, 0x00407965u, (uint8_t)(rd8(m, 0x00407965u) & 0xFDu));
        } else {
            wr8(m, 0x00407965u, (uint8_t)(rd8(m, 0x00407965u) | 0x02u));
        }
    } else {
        if ((rc = emit_items(m, r, k_block1, sizeof(k_block1) / sizeof(k_block1[0]))) < 0) return rc;
        r->a[7] += 0x1A4u;                          /* 0x007CD4 lea.l $1a4(a7), a7 */
    }

    /* 0x008218..0x008246 exit check */
    d1 = (uint32_t)rd8(m, 0x0040794Du);             /* 0x008218..0x00821A */
    d0 = set_word(d1, (uint16_t)(d1 & 0x0010u));    /* 0x008220..0x008222 */
    d1 = set_word(d1, (uint16_t)(d1 & 0x0008u));    /* 0x008226 */
    d0 |= d1;                                       /* 0x00822A */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 == 0u) {                                 /* 0x00822C beq.w $799c */
        r->sr = (uint16_t)((r->sr & ~0x001Fu) | 0x0004u); /* Pb_005688 cleared X; 0x00822A or.l d1,d0 => Z=1, N=V=C=0 */
        goto L_00799C;
    }

    wr8(m, 0x00407964u, 0u);                        /* 0x008230 clr.b $407964.l */
    wr8(m, 0x00407965u, 0u);                        /* 0x008236 clr.b $407965.l */
    push_long(m, r, 0x00008242u);                   /* 0x00823C jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    {
        uint32_t sp = r->a[7];                      /* 0x008242 movem.l (a7)+, d2-d7/a2-a4 */
        r->d[2] = rd32(m, sp + 0u);
        r->d[3] = rd32(m, sp + 4u);
        r->d[4] = rd32(m, sp + 8u);
        r->d[5] = rd32(m, sp + 12u);
        r->d[6] = rd32(m, sp + 16u);
        r->d[7] = rd32(m, sp + 20u);
        r->a[2] = rd32(m, sp + 24u);
        r->a[3] = rd32(m, sp + 28u);
        r->a[4] = rd32(m, sp + 32u);
        r->a[7] = sp + 36u;
        r->pc = 0x00008246u;                        /* 0x008246 rts */
        return 0;
    }
}
