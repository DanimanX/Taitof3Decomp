/* ROM 0x0AABD4: draw 6 HUD sprite/font entries at 0x41CDF0..0x41CE4F and optional "EDITED BY" banner, exiting at 0x0AA00C. */
#include "pb_auto.h"

int Pb_0AABD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w = 5u;                              /* 0x0AABDA move.w #$5, d0 */
    uint16_t d1w = 0u;                              /* 0x0AABDE clr.w d1 */
    uint8_t d0b;
    int rc;

    r->a[0] = 0x0041CDF0u;                          /* 0x0AABD4 lea.l $41cdf0.l, a0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        r->a[7] -= 8u;                              /* 0x0AABE0 movem.l d0-d1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        if (d1w == 0u) {                            /* 0x0AABE4..0x0AABE6 */
            uint32_t ptr = rd32(m, r->a[0] + 8u);   /* 0x0AABE8 */
            if (ptr != 0u) {                        /* 0x0AABEC */
                r->a[1] = ptr;                      /* 0x0AABEE */
                r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u)); /* 0x0AABF2 */
                r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4u)); /* 0x0AABF6 */
                r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 6u)); /* 0x0AABFA */
                push_word(m, r, 0x0000u);           /* 0x0AABFE */
                push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AAC02 */
                push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AAC04 */
                push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AAC06 */
                push_word(m, r, 0x0000u);           /* 0x0AAC08 */
                push_long(m, r, r->a[1]);           /* 0x0AAC0C */
                push_long(m, r, 0x000AAC14u);       /* 0x0AAC0E jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0AAC14 lea.l $e(a7), a7 */
            }
        } else {                                    /* 0x0AAC1A */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 2u)); /* 0x0AAC1A */
            r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4u)); /* 0x0AAC1E */
            r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 6u)); /* 0x0AAC22 */
            r->a[7] -= 12u;                         /* 0x0AAC26 movem.l d0-d2, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]); /* 0x0AAC2A */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0AAC2C */
            push_long(m, r, 0x000AAC34u);           /* 0x0AAC30 bsr.w $a9326 */
            if ((rc = Pb_0A9326(m, r)) < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0AAC34 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            push_word(m, r, 0x0000u);               /* 0x0AAC38 */
            push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AAC3C */
            push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0AAC3E */
            push_word(m, r, (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0AAC40 */
            push_word(m, r, 0x0000u);               /* 0x0AAC42 */
            push_long(m, r, r->a[1]);               /* 0x0AAC46 */
            push_long(m, r, 0x000AAC4Eu);           /* 0x0AAC48 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;                         /* 0x0AAC4E lea.l $e(a7), a7 */
        }

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0AAC52 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d1w = (uint16_t)((r->d[1] & 0xFFFFu) + 1u); /* 0x0AAC56 */
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] += 0x10u;                           /* 0x0AAC5A */
        if (d0w == 0u) {                            /* 0x0AAC60 dbra d0, $aabe0 */
            d0w = 0xFFFFu;
            r->d[0] = set_word(r->d[0], d0w);
            break;
        }
        d0w--;
        r->d[0] = set_word(r->d[0], d0w);
    }

    d0b = (uint8_t)(rd8(m, 0x0041F877u) & 0xFCu);   /* 0x0AAC64..0x0AAC6A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                /* 0x0AAC6E beq.b $aacae */
        r->d[0] = (uint32_t)rd8(m, 0x0041F878u);    /* 0x0AAC70..0x0AAC72 moveq #$0, d0 ; move.b $41f878.l, d0 */
        if (r->d[0] != 0u) {                        /* 0x0AAC78 beq.b $aacae */
            uint16_t idx = (uint16_t)(r->d[0] - 1u); /* 0x0AAC7A subi.w #$1, d0 */
            r->d[0] = set_word(r->d[0], idx);
            push_long(m, r, r->d[0]);               /* 0x0AAC7E movem.l d0, -(a7) */
            r->a[1] = 0x000AACB6u;                  /* 0x0AAC82..0x0AAC8A */
            r->d[1] = set_word(r->d[1], rd16(m, 0x000AACB2u));
            r->d[2] = set_word(r->d[2], rd16(m, 0x000AACB4u));
            push_long(m, r, 0x000AAC90u);           /* 0x0AAC8C bsr.w $a9bf8 */
            if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
            r->d[0] = rd32(m, r->a[7]);             /* 0x0AAC90 movem.l (a7)+, d0 */
            r->a[7] += 4u;
            idx = (uint16_t)r->d[0];
            r->a[0] = 0x000AACC0u;                  /* 0x0AAC94 */
            r->d[1] = set_word(r->d[1], rd16(m, 0x000AACC0u + (uint32_t)((int32_t)(int16_t)idx * 2))); /* 0x0AAC9A */
            r->d[2] = set_word(r->d[2], 0x0098u);   /* 0x0AAC9E */
            r->a[1] = 0x0041F550u;                  /* 0x0AACA2 */
            r->d[3] = set_word(r->d[3], idx);       /* 0x0AACA8 */
            push_long(m, r, 0x000AACAEu);           /* 0x0AACAA bsr.w $a9cd8 */
            if ((rc = Pb_0A9CD8(m, r)) < 0) return rc;
        }
    }

    r->a[7] = sp;
    /* 0x0AACAE bra.w $aa00c: captured with F3_EXIT=0AA00C F3_INJECT_ABORT=1, SP stays at entry_SP */
    return 0;
}
