/* ROM 0x0A19AE: tick high-score name entry via Pb_0B650C and advance to state 0x17 on completion. */
#include "pb_auto.h"

/* ROM 0x0A9326: map ASCII character D0.b and font style D1.b to sprite data pointer A1. */
static int sPb_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)r->d[0];
    uint8_t d1b = (uint8_t)r->d[1];
    uint32_t a1;

    if (d1b >= 5u) {                                /* 0x0A9326..0x0A932A cmpi.b #$5,d1 ; bcc.w $a940c */
        r->a[1] = 0x00017E24u;                      /* 0x0A940C lea.l $17e24.l,a1 */
        r->a[7] += 4u;                              /* 0x0A9412 rts */
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)d1b); /* 0x0A932E ext.w d1 */
    a1 = rd32(m, 0x000A9414u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u); /* 0x0A9330 */

    if (d1b == 3u) {                                /* 0x0A9338..0x0A933C */
        /* 0x0A933E..0x0A934E (no capture reaches it yet, not counted) */
        d0b = (uint8_t)(d0b - 0x30u);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b >= 0x0Au) {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
    } else if (d0b >= 0x30u && d0b < 0x3Au) {       /* 0x0A9352..0x0A9362 */
        d0b = (uint8_t)(d0b - 0x30u);
    } else if (d0b >= 0x41u && d0b < 0x5Bu) {       /* 0x0A9366..0x0A937A */
        d0b = (uint8_t)((uint8_t)(d0b - 0x41u) + 0x0Au);
    } else if (d0b == 0x2Eu) {                      /* 0x0A937E..0x0A9388 */
        d0b = 0x25u;
    } else if (d0b == 0x2Cu) {                      /* 0x0A938A..0x0A9394 */
        d0b = 0x24u;
    } else if (d0b == 0x26u) {                      /* 0x0A9396..0x0A93A0 */
        d0b = 0x26u;
    } else if (d0b == 0x3Cu && d1b != 0u) {         /* 0x0A93A8..0x0A93B2 */
        if (d1b == 2u) {
            d0b = 0x27u;
        } else {
            d0b = 0x27u;
        }
    } else if (d0b == 0x27u && d1b == 0u) {         /* 0x0A93B4..0x0A93C2 */
        d0b = 0x27u;
    } else if (d0b == 0x22u) {                      /* 0x0A93C4..0x0A93CE */
        d0b = 0x27u;
    } else if (d0b == 0x2Du) {                      /* 0x0A93D0..0x0A93DA */
        d0b = 0x2Au;
    } else if (d0b == 0x28u) {                      /* 0x0A93DC..0x0A93E6 */
        d0b = 0x28u;
    } else if (d0b == 0x29u) {                      /* 0x0A93E8..0x0A93F2 */
        d0b = 0x29u;
    } else if (d0b == 0x3Cu && d1b == 2u) {         /* 0x0A93F4..0x0A9400 */
        d0b = 0x27u;
    } else {
        r->a[1] = 0x00017E24u;                      /* 0x0A940C */
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)d0b); /* 0x0A9404 ext.w d0 */
    r->a[1] = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x0A9406 */
    r->a[7] += 4u;                                  /* 0x0A9412 rts */
    return 0;
}

/* ROM 0x0A9BF8: draw small NUL-terminated ASCII string A1 at (D1.w, D2.w). */
static int sPb_0A9BF8(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9BF8 clr.w d0 */
    for (;;) {
        uint8_t ch;
        push_long(m, r, r->a[1]);                   /* 0x0A9BFA movem.l a1,-(a7) */
        r->a[7] -= 12u;                             /* 0x0A9BFE movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A9C02 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9C06 beq.b $a9c5e */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C5E movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);             /* 0x0A9C62 movem.l (a7)+,a1 */
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0A9C66 rts */
            return 0;
        }
        if (ch == 0x20u) {                          /* 0x0A9C08..0x0A9C0C */
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C0E movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            uint8_t d3b;
            r->d[1] &= 0xFFFFFF00u;                 /* 0x0A9C14 move.b #$0,d1 */
            push_long(m, r, r->d[0]);               /* 0x0A9C18 movem.l d0,-(a7) */
            push_long(m, r, 0x000A9C20u);           /* 0x0A9C1C bsr.w $a9326 */
            rc = sPb_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7]);             /* 0x0A9C20 movem.l (a7)+,d0 */
            r->a[7] += 4u;
            d3b = (uint8_t)r->d[0];                 /* 0x0A9C24 move.b d0,d3 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9C26 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            if (d3b == 0x29u) {                     /* 0x0A9C2A..0x0A9C2E */
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 4u)); /* 0x0A9C30 */
            }
            push_word(m, r, 0u);                    /* 0x0A9C34 */
            push_word(m, r, 0x0126u);               /* 0x0A9C38 */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0A9C3C */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0A9C3E */
            push_word(m, r, 0u);                    /* 0x0A9C40 */
            push_long(m, r, r->a[1]);               /* 0x0A9C44 */
            push_long(m, r, 0x000A9C4Cu);           /* 0x0A9C46 jsr $2a70.l */
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;                         /* 0x0A9C4C lea.l $e(a7),a7 */
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u)); /* 0x0A9C50 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A9C54 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9C58 movem.l (a7)+,a1 */
        r->a[7] += 4u;
    }
}

/* ROM 0x0A9D4E: draw medium (style 1) NUL-terminated ASCII string A1 at (D1.w, D2.w). */
static int sPb_0A9D4E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9D4E clr.w d0 */
    for (;;) {
        uint8_t ch;
        push_long(m, r, r->a[1]);                   /* 0x0A9D50 movem.l a1,-(a7) */
        r->a[7] -= 12u;                             /* 0x0A9D54 movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A9D58 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9D5C beq.b $a9da0 */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0A9DA8 rts */
            return 0;
        }
        if (ch == 0x20u) {                          /* 0x0A9D5E..0x0A9D62 */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 1u; /* 0x0A9D6A move.b #$1,d1 */
            push_long(m, r, 0x000A9D72u);           /* 0x0A9D6E bsr.w $a9326 */
            rc = sPb_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9D72 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            push_word(m, r, 0u);                    /* 0x0A9D76 */
            push_word(m, r, 0x0126u);               /* 0x0A9D7A */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0A9D7E */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0A9D80 */
            push_word(m, r, 0u);                    /* 0x0A9D82 */
            push_long(m, r, r->a[1]);               /* 0x0A9D86 */
            push_long(m, r, 0x000A9D8Eu);           /* 0x0A9D88 jsr $2a70.l */
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;                         /* 0x0A9D8E */
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u)); /* 0x0A9D92 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A9D96 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9D9A movem.l (a7)+,a1 */
        r->a[7] += 4u;
    }
}

/* ROM 0x0A9DAA: draw large (style 2) NUL-terminated ASCII string A1 at (D1.w, D2.w). */
static int sPb_0A9DAA(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] &= 0xFFFF0000u;                         /* 0x0A9DAA clr.w d0 */
    for (;;) {
        uint8_t ch;
        push_long(m, r, r->a[1]);                   /* 0x0A9DAC movem.l a1,-(a7) */
        r->a[7] -= 12u;                             /* 0x0A9DB0 movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A9DB4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A9DB8 beq.b $a9dfc */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->a[7] += 4u;                          /* 0x0A9E04 rts */
            return 0;
        }
        if (ch == 0x20u) {                          /* 0x0A9DBA..0x0A9DBE */
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0A9DC6 move.b #$2,d1 */
            push_long(m, r, 0x000A9DCEu);           /* 0x0A9DCA bsr.w $a9326 */
            rc = sPb_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A9DCE movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            push_word(m, r, 0u);                    /* 0x0A9DD2 */
            push_word(m, r, 0x0130u);               /* 0x0A9DD6 */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0A9DDA */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0A9DDC */
            push_word(m, r, 0u);                    /* 0x0A9DDE */
            push_long(m, r, r->a[1]);               /* 0x0A9DE2 */
            push_long(m, r, 0x000A9DEAu);           /* 0x0A9DE4 jsr $2a70.l */
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;                         /* 0x0A9DEA */
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u)); /* 0x0A9DEE */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A9DF2 */
        r->a[1] = rd32(m, r->a[7]);                 /* 0x0A9DF6 movem.l (a7)+,a1 */
        r->a[7] += 4u;
    }
}

/* ROM 0x0AB2CA: draw 8-digit BCD score at A2 at (D0.w, D1.w) followed by a trailing '0'. */
static int sPb_0AB2CA(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t disp[8] = {
        0xF346u, 0xF2EEu, 0xF296u, 0xF23Cu, 0xF1E4u, 0xF18Au, 0xF132u, 0xF0D8u
    };
    int i, rc;

    /* 0x0AB2CA bsr.w $ab2d2 */
    push_long(m, r, 0x000AB2CEu);
    wr8(m, 0x0041F7CAu, 0u);                        /* 0x0AB2D2 clr.b $41f7ca.l */
    for (i = 0; i < 8; i++) {
        uint8_t byte = rd8(m, r->a[2] + (uint32_t)(i >> 1));
        uint8_t nib = ((i & 1) == 0) ? (uint8_t)(byte >> 4) : (uint8_t)(byte & 0x0Fu);
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | nib;
        if (nib != 0u || (i != 0 && rd8(m, 0x0041F7CAu) != 0u)) {
            wr8(m, 0x0041F7CAu, 1u);
            r->a[7] -= 8u;                          /* 0x0AB2E6 movem.l d0-d1,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)nib);
            {
                uint32_t tbl = 0x000AA634u;
                (void)disp[i];
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, tbl + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3]);
            }
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, 0x000AB2FAu + (uint32_t)i * 0x58u); /* ret addr within 0x0AB2D2 */
            rc = sPb_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->a[7] -= 16u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->a[0]);
            push_word(m, r, 0u);
            push_word(m, r, 0x0126u);
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)r->d[0]);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000AB31Au + (uint32_t)i * 0x58u);
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[0] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u));
    }
    r->a[7] += 4u;                                  /* 0x0AB594 rts */

    /* 0x0AB2CE bra.w $ab596 */
    r->d[3] &= 0xFFFF0000u;                         /* 0x0AB596 clr.w d3 */
    r->a[7] -= 8u;                                  /* 0x0AB598 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[3] = set_word(r->d[3], 0u);                /* 0x0AB59C ext.w d3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u); /* 0x0AB59E */
    r->d[1] &= 0xFFFFFF00u;                         /* 0x0AB5A4 move.b #$0,d1 */
    push_long(m, r, 0x000AB5ACu);                   /* 0x0AB5A8 bsr.w $a9326 */
    rc = sPb_0A9326(m, r);
    if (rc < 0) return rc;
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5AC movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] -= 16u;                                 /* 0x0AB5B0 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    push_word(m, r, 0u);                            /* 0x0AB5B4 */
    push_word(m, r, 0x0126u);                       /* 0x0AB5B8 */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0AB5BC */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0AB5BE */
    push_word(m, r, 0u);                            /* 0x0AB5C0 */
    push_long(m, r, r->a[1]);                       /* 0x0AB5C4 */
    push_long(m, r, 0x000AB5CCu);                   /* 0x0AB5C6 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0AB5CC */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AB5D0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u)); /* 0x0AB5D4 */
    r->a[7] += 4u;                                  /* 0x0AB5D8 rts */
    return 0;
}

/* ROM 0x08A73E: blit tilemap region A0 to VRAM via Pb_0053A0 (case D0.w == 2). */
static int sPb_08A73E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t old_a6 = r->a[6];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w, d2w, d3w, d4w, d6lo, d6hi;
    int rc;

    push_long(m, r, old_a6);                        /* 0x08A73E link.w a6,#-2 */
    r->a[6] = r->a[7];
    r->a[7] -= 2u;

    d6lo = (uint16_t)((uint16_t)rd8(m, r->a[0] + 1u) + 1u); /* 0x08A742..0x08A748 */
    d6hi = (uint16_t)((uint16_t)rd8(m, r->a[0] + 0u) + 1u); /* 0x08A74A..0x08A750 */
    r->d[6] = ((uint32_t)d6hi << 16) | d6lo;

    uint32_t vram_base, ret_addr;

    if (d0w >= 4u) {                                /* 0x08A752 */
        return -1;
    }
    vram_base = 0x00610000u + (uint32_t)d0w * 0x1000u; /* 0x08A770/08A7BE/08A80C/08A85A (0,1,3: no capture reaches it yet, not counted) */
    ret_addr = 0x0008A7A4u + (uint32_t)d0w * 0x4Eu;
    push_long(m, r, 0x0008A758u);
    /* 0x08A80C..0x08A858 */
    d1w = (uint16_t)r->d[1];
    d3w = (uint16_t)r->d[3];
    r->d[0] = ((uint32_t)d3w << 16) | d1w;          /* 0x08A80C..0x08A812 */
    d4w = (uint16_t)r->d[4];
    d2w = (uint16_t)r->d[2];
    do {
        d1w = (uint16_t)r->d[0];                    /* 0x08A814 move.w d0,d1 */
        d3w = (uint16_t)(r->d[0] >> 16);            /* 0x08A818 move.w d0,d3 (after swap) */
        r->d[1] = set_word(r->d[1], d1w);
        r->d[3] = set_word(r->d[3], d3w);
        do {
            uint32_t vram;
            r->a[7] -= 8u;                          /* 0x08A81C movem.l d1-d2,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[1]);
            wr32(m, r->a[7] + 4u, r->d[2]);
            push_word(m, r, 0u);                    /* 0x08A820 */
            push_word(m, r, 0u);                    /* 0x08A822 */
            push_word(m, r, 0u);                    /* 0x08A824 */
            push_word(m, r, (uint16_t)r->d[5]);     /* 0x08A826 */
            d1w = (uint16_t)((int16_t)d1w << 2);    /* 0x08A828 */
            d2w = (uint16_t)((int16_t)d2w << 7);    /* 0x08A82A */
            d1w = (uint16_t)(d1w + d2w);            /* 0x08A82C */
            vram = (uint32_t)(int32_t)(int16_t)d1w + vram_base; /* 0x08A82E..0x08A830 */
            r->d[1] = vram;
            r->d[2] = set_word(r->d[2], d2w);
            push_long(m, r, vram);                  /* 0x08A836 */
            push_long(m, r, r->a[0]);               /* 0x08A838 */
            push_long(m, r, ret_addr);              /* 0x08A83A jsr $53a0.l */
            rc = Pb_0053A0(m, r);
            if (rc < 0) return rc;
            r->a[7] += 16u;                         /* 0x08A840 */
            r->d[1] = rd32(m, r->a[7] + 0u);        /* 0x08A844 */
            r->d[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[6]); /* 0x08A848 */
            r->d[1] = set_word(r->d[1], d1w);
            d2w = (uint16_t)r->d[2];
            d3w = (uint16_t)(d3w - 1u);
            r->d[3] = set_word(r->d[3], d3w);
        } while (d3w != 0xFFFFu);                   /* 0x08A84A */
        d2w = (uint16_t)(d2w + (uint16_t)(r->d[6] >> 16)); /* 0x08A84E..0x08A852 */
        r->d[2] = set_word(r->d[2], d2w);
        d4w = (uint16_t)(d4w - 1u);
        r->d[4] = set_word(r->d[4], d4w);
    } while (d4w != 0xFFFFu);                       /* 0x08A854 */
    r->a[7] += 4u;                                  /* 0x08A858 rts */

    r->a[7] = r->a[6];                              /* 0x08A75A unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08A75C rts */
    return 0;
}

/* ROM 0x0A74A6: initialize background/palette for high-score screen. */
static int sPb_0A74A6(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0A74A6..0x0A74AE */
        push_word(m, r, 0x0040u);                   /* 0x0A74B2 */
        push_word(m, r, 0x0024u);                   /* 0x0A74B6 */
        push_long(m, r, 0x000824F4u);               /* 0x0A74BA */
        push_long(m, r, 0x000A74C6u);               /* 0x0A74C0 jsr $2e0e.l */
        rc = Pb_002E0E(m, r);
        if (rc < 0) return rc;
        r->a[7] += 8u;                              /* 0x0A74C6 */

        r->a[7] -= 32u;                             /* 0x0A74CA movem.l d0-d6/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->d[4]);
        wr32(m, r->a[7] + 20u, r->d[5]);
        wr32(m, r->a[7] + 24u, r->d[6]);
        wr32(m, r->a[7] + 28u, r->a[0]);

        r->a[0] = 0x00027B2Cu;                      /* 0x0A74CE */
        r->d[0] = set_word(r->d[0], 2u);            /* 0x0A74D4 */
        r->d[1] &= 0xFFFF0000u;                     /* 0x0A74D8 */
        r->d[2] &= 0xFFFF0000u;                     /* 0x0A74DA */
        r->d[3] = set_word(r->d[3], 0x000Au);       /* 0x0A74DC */
        r->d[4] = set_word(r->d[4], 7u);            /* 0x0A74E0 */
        r->d[5] = set_word(r->d[5], 0x0024u);       /* 0x0A74E4 */
        push_long(m, r, 0x000A74EEu);               /* 0x0A74E8 jsr $8a73e.l */
        rc = sPb_08A73E(m, r);
        if (rc < 0) return rc;

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A74EE movem.l (a7)+,d0-d6/a0 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->d[4] = rd32(m, r->a[7] + 16u);
        r->d[5] = rd32(m, r->a[7] + 20u);
        r->d[6] = rd32(m, r->a[7] + 24u);
        r->a[0] = rd32(m, r->a[7] + 28u);
        r->a[7] += 32u;                             /* 0x0A74F2 bra.b $a7534 */
    } else {
        push_word(m, r, 0x0040u);                   /* 0x0A74F4 */
        push_word(m, r, 0x0024u);                   /* 0x0A74F8 */
        push_long(m, r, 0x00082334u);               /* 0x0A74FC */
        push_long(m, r, 0x000A7508u);               /* 0x0A7502 jsr $2e0e.l */
        rc = Pb_002E0E(m, r);
        if (rc < 0) return rc;
        r->a[7] += 8u;                              /* 0x0A7508 */

        r->a[7] -= 32u;                             /* 0x0A750C movem.l d0-d6/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->d[4]);
        wr32(m, r->a[7] + 20u, r->d[5]);
        wr32(m, r->a[7] + 24u, r->d[6]);
        wr32(m, r->a[7] + 28u, r->a[0]);

        r->a[0] = 0x00027AF6u;                      /* 0x0A7510 */
        r->d[0] = set_word(r->d[0], 2u);            /* 0x0A7516 */
        r->d[1] &= 0xFFFF0000u;                     /* 0x0A751A */
        r->d[2] &= 0xFFFF0000u;                     /* 0x0A751C */
        r->d[3] = set_word(r->d[3], 0x000Au);       /* 0x0A751E */
        r->d[4] = set_word(r->d[4], 7u);            /* 0x0A7522 */
        r->d[5] = set_word(r->d[5], 0x0024u);       /* 0x0A7526 */
        push_long(m, r, 0x000A7530u);               /* 0x0A752A jsr $8a73e.l */
        rc = sPb_08A73E(m, r);
        if (rc < 0) return rc;

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A7530 movem.l (a7)+,d0-d6/a0 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->d[4] = rd32(m, r->a[7] + 16u);
        r->d[5] = rd32(m, r->a[7] + 20u);
        r->d[6] = rd32(m, r->a[7] + 24u);
        r->a[0] = rd32(m, r->a[7] + 28u);
        r->a[7] += 32u;
    }

    push_long(m, r, 0x000A753Au);                   /* 0x0A7534 jsr $580c.l */
    rc = Pb_00580C(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A7540u);                   /* 0x0A753A jsr $585c.l */
    rc = Pb_00585C(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A7546u);                   /* 0x0A7540 jsr $5886.l */
    rc = Pb_005886(m, r); if (rc < 0) return rc;
    push_long(m, r, 0x000A754Cu);                   /* 0x0A7546 jsr $58da.l */
    rc = Pb_0058DA(m, r); if (rc < 0) return rc;

    wr16(m, 0x00407990u, 0u);                       /* 0x0A754C */
    wr16(m, 0x00407998u, 0u);                       /* 0x0A7552 */
    wr16(m, 0x004079A0u, 0u);                       /* 0x0A7558 */
    wr16(m, 0x004079A8u, 0u);                       /* 0x0A755E */
    wr16(m, 0x004079B0u, 0u);                       /* 0x0A7564 */
    wr16(m, 0x004079B8u, 0u);                       /* 0x0A756A */
    wr16(m, 0x004079C0u, 0u);                       /* 0x0A7570 */
    wr16(m, 0x004079C8u, 0u);                       /* 0x0A7576 */
    r->a[7] += 4u;                                  /* 0x0A757C rts */
    return 0;
}

/* ROM 0x0B6C58: check if current player's score qualifies for high-score table A1, inserting if so. */
static int sPb_0B6C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a0;
    uint16_t d0w = 0u;                              /* 0x0B6C70 clr.w d0 */

    r->a[2] = a1;                                   /* 0x0B6C58 movea.l a1,a2 */
    a0 = (rd8(m, 0x0041F85Eu) == 1u) ? 0x00413410u : 0x00413510u; /* 0x0B6C5A..0x0B6C6E */
    r->a[0] = a0;

    for (d0w = 0u; d0w < 5u; d0w++) {               /* 0x0B6C70, 0x0B6CAE..0x0B6CB2 */
        int hit = 0;
        uint8_t sc = rd8(m, a0 + 0x78u);            /* 0x0B6C72 move.b $78(a0),d1 */
        uint8_t tb = rd8(m, a1 + 0u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | sc;
        if (sc == tb) {                             /* 0x0B6C76..0x0B6C78 cmp.b (a1),d1 ; beq.b $b6c7e */
            sc = rd8(m, a0 + 0x79u);                /* 0x0B6C7E move.b $79(a0),d1 */
            tb = rd8(m, a1 + 1u);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | sc;
            if (sc == tb) {                         /* 0x0B6C82..0x0B6C86 cmp.b $1(a1),d1 ; beq.b $b6c8c */
                sc = rd8(m, a0 + 0x7Au);            /* 0x0B6C8C move.b $7a(a0),d1 */
                tb = rd8(m, a1 + 2u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | sc;
                if (sc == tb) {                     /* 0x0B6C90..0x0B6C94 cmp.b $2(a1),d1 ; beq.b $b6c9a */
                    sc = rd8(m, a0 + 0x7Bu);        /* 0x0B6C9A move.b $7b(a0),d1 */
                    tb = rd8(m, a1 + 3u);
                    r->d[1] = (r->d[1] & 0xFFFFFF00u) | sc;
                    if (sc >= tb) hit = 1;          /* 0x0B6C9E..0x0B6CA2 cmp.b $3(a1),d1 ; bcc.b $b6cb8 */
                } else if (sc > tb) {
                    hit = 1;                        /* 0x0B6C96 bcc.b $b6cb8 */
                }                                   /* 0x0B6C98 bra.b $b6ca4 */
            } else if (sc > tb) {
                hit = 1;                            /* 0x0B6C88 bcc.b $b6cb8 */
            }                                       /* 0x0B6C8A bra.b $b6ca4 */
        } else if (sc > tb) {
            hit = 1;                                /* 0x0B6C7A bcc.b $b6cb8 */
        }                                           /* 0x0B6C7C bra.b $b6ca4 */

        if (hit) {
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w != 4u) {                        /* 0x0B6CB8..0x0B6CBC cmpi.w #$4,d0 ; beq.b $b6cf8 */
                uint16_t d1w = d0w;                 /* 0x0B6CBE move.w d0,d1 */
                uint32_t src = r->a[2] + 0x30u;     /* 0x0B6CC0..0x0B6CC2 movea.l a2,a3 ; adda.l #$30,a2 */
                uint32_t dst = r->a[2] + 0x40u;     /* 0x0B6CC8 adda.l #$40,a3 */
                do {                                /* 0x0B6CCE..0x0B6CF6 */
                    wr32(m, dst + 0u, rd32(m, src + 0u));   /* 0x0B6CCE */
                    wr32(m, dst + 4u, rd32(m, src + 4u));   /* 0x0B6CD0 */
                    wr32(m, dst + 8u, rd32(m, src + 8u));   /* 0x0B6CD6 */
                    wr32(m, dst + 12u, rd32(m, src + 12u)); /* 0x0B6CDC */
                    src -= 0x10u;                   /* 0x0B6CE2 suba.l #$10,a2 */
                    dst -= 0x10u;                   /* 0x0B6CE8 suba.l #$10,a3 */
                    d1w++;                          /* 0x0B6CEE addi.w #$1,d1 */
                } while (d1w < 5u);                 /* 0x0B6CF2..0x0B6CF6 cmpi.w #$5,d1 ; bcs.b $b6cce */
                r->a[2] = src;
                r->a[3] = dst;
                r->d[1] = set_word(r->d[1], d1w);
            }
            wr32(m, a1, rd32(m, a0 + 0x78u));      /* 0x0B6CF8 */
            {
                uint16_t rnd = (uint16_t)(rd16(m, 0x0041F776u) + 1u);
                r->d[1] = set_word(r->d[1], rnd);
                if (rd16(m, 0x0041F76Cu) == 1u) {   /* 0x0B6CFC..0x0B6D04 cmpi.w #$1,$41f76c.l ; beq.b $b6d1c */
                    if (rnd >= 0x1Fu) {             /* 0x0B6D1C..0x0B6D2A */
                        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x1Fu; /* 0x0B6D2C move.b #$1f,d1 */
                    }
                } else {
                    if (rnd >= 0x0Bu) {             /* 0x0B6D06..0x0B6D14 */
                        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x0Bu; /* 0x0B6D16..0x0B6D1A move.b #$b,d1 ; bra.b $b6d30 */
                    }
                }
            }
            wr8(m, a1 + 4u, (uint8_t)r->d[1]);      /* 0x0B6D30 */
            wr8(m, a1 + 5u, 0x41u);                 /* 0x0B6D34 */
            wr8(m, a1 + 6u, 0x41u);                 /* 0x0B6D3A */
            wr8(m, a1 + 7u, 0x41u);                 /* 0x0B6D40 */
            wr8(m, a1 + 8u, rd8(m, a0 + 0x3Fu));    /* 0x0B6D46 */
            wr8(m, a1 + 9u, 0u);                    /* 0x0B6D4C */
            wr8(m, a1 + 10u, 0u);                   /* 0x0B6D50 */
            wr8(m, a1 + 11u, 0u);                   /* 0x0B6D54 */
            wr8(m, a1 + 12u, 0u);                   /* 0x0B6D58 */
            wr8(m, a1 + 13u, 0u);                   /* 0x0B6D5C */
            wr8(m, a1 + 14u, 0u);                   /* 0x0B6D60 */
            wr8(m, a1 + 15u, 0u);                   /* 0x0B6D64 */
            r->d[0] = set_word(r->d[0], (uint16_t)(d0w + 1u)); /* 0x0B6D68 */
            r->a[1] = a1;
            r->a[7] += 4u;                          /* 0x0B6D6C rts */
            return 0;
        }
        a1 += 0x10u;                                /* 0x0B6CA4 adda.l #$10,a1 */
    }
    r->a[1] = a1;
    r->d[0] &= 0xFFFF0000u;                         /* 0x0B6CB4 clr.w d0 */
    r->a[7] += 4u;                                  /* 0x0B6CB6 rts */
    return 0;
}

/* ROM 0x0B662E/0x0B6644: render full high-score ranking table (mode 1 or 2/3). */
static int sPb_0B662E_or_0B6644(const f3mem_t *m, f3regs_t *r, int is_1p)
{
    uint16_t d0w;
    uint32_t a2;
    int rc;

    if (is_1p) {
        wr16(m, 0x0041F76Cu, 1u);                   /* 0x0B662E move.w #$1,$41f76c.l */
        r->a[0] = 0x0041EFF0u;                      /* 0x0B6636 lea.l $41eff0.l,a0 */
        r->a[2] = 0x000B6A92u;                      /* 0x0B663C lea.l $b6a92.l,a2 */
    } else {
        wr16(m, 0x0041F76Cu, 3u);                   /* 0x0B6644 move.w #$3,$41f76c.l */
        r->a[0] = 0x0041F040u;                      /* 0x0B664C lea.l $41f040.l,a0 */
        r->a[2] = 0x000B6AEAu;                      /* 0x0B6652 lea.l $b6aea.l,a2 */
    }
    r->d[0] &= 0xFFFF0000u;                         /* 0x0B6658 clr.w d0 */

    for (d0w = 0u; d0w < 0x16u; d0w++) {            /* 0x0B665A..0x0B669C */
        uint32_t a1;
        uint8_t style;
        r->a[7] -= 8u;                              /* 0x0B665A movem.l d0/a2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[2]);
        a1 = rd32(m, r->a[2] + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0B665E */
        r->d[1] = set_word(r->d[1], rd16(m, a1));   /* 0x0B6662 */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, 0x0041F816u))); /* 0x0B6664..0x0B6666 */
        style = rd8(m, a1 + 4u);                    /* 0x0B666C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | style;
        r->a[1] = a1 + 5u;
        if (style == 0u) {                          /* 0x0B666E..0x0B6682 */
            push_long(m, r, 0x000B6688u);
            rc = sPb_0A9BF8(m, r);
        } else if (style == 1u) {                   /* 0x0B6674..0x0B668A */
            push_long(m, r, 0x000B6690u);
            rc = sPb_0A9D4E(m, r);
        } else {                                    /* 0x0B667A */
            push_long(m, r, 0x000B6680u);
            rc = sPb_0A9DAA(m, r);
        }
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B6690 movem.l (a7)+,d0/a2 */
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[0] = set_word(r->d[0], (uint16_t)(d0w + 1u)); /* 0x0B6694 */
    }

    a2 = 0x000B6C08u;                               /* 0x0B669E */
    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], 4u);                /* 0x0B66A4 move.w #$4,d0 */
    wr8(m, 0x0041F871u, 1u);                        /* 0x0B66A8 move.b #$1,$41f871.l */

    for (;;) {
        uint8_t round_val;
        uint32_t char_spr;
        uint16_t char_pal, x, y, blink;
        int c;

        push_long(m, r, r->d[0]);                   /* 0x0B66B0 movem.l d0,-(a7) */
        round_val = rd8(m, r->a[0] + 4u);           /* 0x0B66B4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | round_val;
        if ((rd16(m, 0x0041F76Cu) == 1u && round_val >= 0x1Fu) ||
            (rd16(m, 0x0041F76Cu) != 1u && round_val >= 0x0Bu)) {
            uint16_t rx = (uint16_t)(rd16(m, a2) - 0x10u); /* 0x0B66D6..0x0B66E2 */
            uint16_t ry = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u));
            int k;
            r->d[1] = set_word(r->d[1], rx);
            r->d[2] = set_word(r->d[2], ry);
            for (k = 0; k < 3; k++) {
                uint32_t spr = (k == 0) ? 0x00015402u : 0x00015470u;
                uint32_t ret = (k == 0) ? 0x000B6704u : (k == 1) ? 0x000B672Au : 0x000B6750u;
                r->a[1] = spr;
                push_word(m, r, 0u);
                push_word(m, r, 0x0130u);
                push_word(m, r, ry);
                push_word(m, r, rx);
                push_word(m, r, 0u);
                push_long(m, r, spr);
                push_long(m, r, ret);
                rc = Pb_002A70(m, r);
                if (rc < 0) return rc;
                r->a[7] += 14u;
                if (k < 2) {
                    rx = (uint16_t)(rx + 0x10u);
                    r->d[1] = set_word(r->d[1], rx);
                }
            }
            goto char_portrait;                     /* 0x0B6754 bra.w $b6844 */
        }
        /* 0x0B67B8 */
        r->d[3] &= 0xFFFF0000u;                     /* 0x0B67B8 clr.w d3 */
        while (round_val >= 10u) {                  /* 0x0B67BA..0x0B67C8 */
            round_val = (uint8_t)(round_val - 10u);
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 1u));
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | round_val;
        r->d[1] = set_word(r->d[1], rd16(m, a2));   /* 0x0B67CA */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 2u) + rd16(m, 0x0041F816u))); /* 0x0B67CC..0x0B67D0 */
        if ((uint16_t)r->d[3] != 0u) {              /* 0x0B67D6..0x0B67D8 */
            r->a[7] -= 12u;                         /* 0x0B67DA movem.l d0-d2,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x30u); /* 0x0B67DE..0x0B67E2 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0B67E4 */
            push_long(m, r, 0x000B67EEu);           /* 0x0B67E8 jsr $a9326.l */
            rc = sPb_0A9326(m, r);
            if (rc < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0B67EE movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            push_word(m, r, 0u);                    /* 0x0B67F2 */
            push_word(m, r, 0x0130u);               /* 0x0B67F6 */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0B67FA */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0B67FC */
            push_word(m, r, 0u);                    /* 0x0B67FE */
            push_long(m, r, r->a[1]);               /* 0x0B6802 */
            push_long(m, r, 0x000B680Au);           /* 0x0B6804 jsr $2a70.l */
            rc = Pb_002A70(m, r);
            if (rc < 0) return rc;
            r->a[7] += 14u;                         /* 0x0B680A */
        }
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u)); /* 0x0B680E */
        r->a[7] -= 12u;                             /* 0x0B6812 movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(round_val + 0x30u); /* 0x0B6816 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;     /* 0x0B681A */
        push_long(m, r, 0x000B6824u);               /* 0x0B681E jsr $a9326.l */
        rc = sPb_0A9326(m, r);
        if (rc < 0) return rc;
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B6824 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_word(m, r, 0u);                        /* 0x0B6828 */
        push_word(m, r, 0x0130u);                   /* 0x0B682C */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0B6830 */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x0B6832 */
        push_word(m, r, 0u);                        /* 0x0B6834 */
        push_long(m, r, r->a[1]);                   /* 0x0B6838 */
        push_long(m, r, 0x000B6840u);               /* 0x0B683A jsr $2a70.l */
        rc = Pb_002A70(m, r);
        if (rc < 0) return rc;
        r->a[7] += 14u;                             /* 0x0B6840 */

        /* 0x0B6844 character portrait & badge */
    char_portrait:
        r->d[0] = 0u;                               /* 0x0B684A moveq #$0,d0 */
        {
            uint8_t ch_idx = rd8(m, r->a[0] + 8u);  /* 0x0B684C */
            r->d[0] = ch_idx;
            char_pal = rd16(m, 0x000B6A82u + (uint32_t)ch_idx * 2u); /* 0x0B6850 */
            r->d[2] = set_word(r->d[2], char_pal);
            char_spr = rd32(m, 0x000B6A62u + (uint32_t)ch_idx * 4u); /* 0x0B685A */
            r->a[1] = char_spr;
        }
        x = rd16(m, a2 + 4u);                       /* 0x0B685E */
        y = rd16(m, a2 + 6u);                       /* 0x0B6862 */
        r->d[0] = set_word(r->d[0], x);
        r->d[1] = set_word(r->d[1], y);
        r->a[7] -= 12u;                             /* 0x0B6866 movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        push_word(m, r, 0u);                        /* 0x0B6878 */
        push_word(m, r, 0x0166u);                   /* 0x0B687C */
        push_word(m, r, (uint16_t)(y - 8u + rd16(m, 0x0041F816u))); /* 0x0B6880 */
        push_word(m, r, (uint16_t)(x - 8u));        /* 0x0B6882 */
        push_word(m, r, 0u);                        /* 0x0B6884 */
        push_long(m, r, 0x0001F06Au);               /* 0x0B6888 */
        push_long(m, r, 0x000B6894u);               /* 0x0B688E jsr $2a70.l */
        rc = Pb_002A70(m, r);
        if (rc < 0) return rc;
        r->a[7] += 14u;                             /* 0x0B6894 */
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0B6898 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, 0x0041F816u))); /* 0x0B689C */
        push_word(m, r, 0u);                        /* 0x0B68A2 */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0B68A6 */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x0B68A8 */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x0B68AA */
        push_word(m, r, 0u);                        /* 0x0B68AC */
        push_long(m, r, r->a[1]);                   /* 0x0B68B0 */
        push_long(m, r, 0x000B68B8u);               /* 0x0B68B2 jsr $2a70.l */
        rc = Pb_002A70(m, r);
        if (rc < 0) return rc;
        r->a[7] += 14u;                             /* 0x0B68B8 */

        push_long(m, r, r->a[2]);                   /* 0x0B68BC movem.l a2,-(a7) */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 8u)); /* 0x0B68C0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a2 + 0x0Au) + rd16(m, 0x0041F816u))); /* 0x0B68C4..0x0B68C8 */
        r->a[2] = r->a[0];                          /* 0x0B68CE */
        push_long(m, r, 0x000B68D6u);               /* 0x0B68D0 jsr $ab2ca.l */
        rc = sPb_0AB2CA(m, r);
        if (rc < 0) return rc;
        a2 = rd32(m, r->a[7]);                      /* 0x0B68D6 */
        r->a[2] = a2;
        r->a[7] += 4u;

        r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0Cu)); /* 0x0B68DA */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F816u))); /* 0x0B68DE..0x0B68E2 */
        r->d[3] &= 0xFFFF0000u;                     /* 0x0B68E8 clr.w d3 */
        blink = 0u;
        if (!(rd16(m, 0x0041F772u) == 0x0Bu && rd16(m, 0x0041F774u) == 1u &&
              rd8(m, 0x0041F871u) == rd8(m, 0x0041F870u)) &&
            rd8(m, r->a[0] + 5u) == 0x4Eu && rd8(m, r->a[0] + 6u) == 0x41u &&
            rd8(m, r->a[0] + 7u) == 0x4Bu) {
            blink = 1u;
        }
        r->d[3] = set_word(r->d[3], blink);

        for (c = 0; c < 3; c++) {                   /* 0x0B6928..0x0B6A44 */
            uint8_t ch = rd8(m, r->a[0] + 5u + (uint32_t)c);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
            if (ch != 0u && ch != 0x20u) {
                uint32_t ret1 = 0x000B6942u + (uint32_t)c * 0x60u;
                uint32_t ret2 = (blink == 0u) ? (0x000B6962u + (uint32_t)c * 0x60u)
                                              : (0x000B6980u + (uint32_t)c * 0x60u);
                r->a[7] -= 16u;
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                wr32(m, r->a[7] + 12u, r->d[3]);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                push_long(m, r, ret1);
                rc = sPb_0A9326(m, r);
                if (rc < 0) return rc;
                r->d[0] = rd32(m, r->a[7] + 0u);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                push_word(m, r, 0u);
                push_word(m, r, (blink == 0u) ? 0x0130u : 0x012Eu);
                push_word(m, r, (uint16_t)r->d[2]);
                push_word(m, r, (uint16_t)r->d[1]);
                push_word(m, r, 0u);
                push_long(m, r, r->a[1]);
                push_long(m, r, ret2);
                rc = Pb_002A70(m, r);
                if (rc < 0) return rc;
                r->a[7] += 14u;
            }
            if (c < 2) {
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x10u));
            }
        }

        d0w = (uint16_t)rd32(m, r->a[7]);            /* 0x0B6A44 movem.l (a7)+,d0 */
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr8(m, 0x0041F871u, (uint8_t)(rd8(m, 0x0041F871u) + 1u)); /* 0x0B6A48 */
        r->a[0] += 0x10u;                           /* 0x0B6A50 */
        a2 += 0x10u;                                /* 0x0B6A56 */
        r->a[2] = a2;
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0B6A5C dbra d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[7] += 4u;                                  /* 0x0B6A60 rts */
    return 0;
}

/* ROM 0x0B6D6E: draw remaining seconds (up to 20) for high-score name entry. */
static int sPb_0B6D6E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t rem, sec, tens;
    int rc;

    rem = (uint16_t)(0x04B0u - rd16(m, 0x0041F7FCu)); /* 0x0B6D6E..0x0B6D72 */
    if (0x04B0u < rd16(m, 0x0041F7FCu)) {           /* 0x0B6D78..0x0B6D7A */
        rem = 0u;
    }
    sec = 0u;
    while (rem >= 0x3Cu) {                          /* 0x0B6D7E..0x0B6D8C */
        rem -= 0x3Cu;
        sec++;
    }
    if (sec >= 0x14u) {                             /* 0x0B6D8E..0x0B6D94 */
        sec = 0x14u;
    }
    tens = 0u;
    while (sec >= 0x0Au) {                          /* 0x0B6D9A..0x0B6DA8 */
        sec -= 0x0Au;
        tens++;
    }

    r->d[0] = set_word(r->d[0], tens);
    r->d[1] = set_word(r->d[1], sec);
    push_long(m, r, r->d[1]);                       /* 0x0B6DAA movem.l d1,-(a7) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(tens + 0x30u); /* 0x0B6DAE */
    r->d[1] &= 0xFFFFFF00u;                         /* 0x0B6DB2 */
    push_long(m, r, 0x000B6DBCu);                   /* 0x0B6DB6 jsr $a9326.l */
    rc = sPb_0A9326(m, r);
    if (rc < 0) return rc;

    push_word(m, r, 0u);                            /* 0x0B6DBC */
    push_word(m, r, 0x0126u);                       /* 0x0B6DC0 */
    push_word(m, r, 8u);                            /* 0x0B6DC4 */
    push_word(m, r, 0x0120u);                       /* 0x0B6DC8 */
    push_word(m, r, 0u);                            /* 0x0B6DCC */
    push_long(m, r, r->a[1]);                       /* 0x0B6DD0 */
    push_long(m, r, 0x000B6DD8u);                   /* 0x0B6DD2 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0B6DD8 */

    r->d[1] = rd32(m, r->a[7]);                     /* 0x0B6DDC movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] + 0x30u); /* 0x0B6DE0..0x0B6DE2 */
    r->d[1] &= 0xFFFFFF00u;                         /* 0x0B6DE6 */
    push_long(m, r, 0x000B6DF0u);                   /* 0x0B6DEA jsr $a9326.l */
    rc = sPb_0A9326(m, r);
    if (rc < 0) return rc;

    push_word(m, r, 0u);                            /* 0x0B6DF0 */
    push_word(m, r, 0x0126u);                       /* 0x0B6DF4 */
    push_word(m, r, 8u);                            /* 0x0B6DF8 */
    push_word(m, r, 0x0128u);                       /* 0x0B6DFC */
    push_word(m, r, 0u);                            /* 0x0B6E00 */
    push_long(m, r, r->a[1]);                       /* 0x0B6E04 */
    push_long(m, r, 0x000B6E0Cu);                   /* 0x0B6E06 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0B6E0C */
    r->a[7] += 4u;                                  /* 0x0B6E10 rts */
    return 0;
}

/* ROM 0x0B6F9C: write selected alphabet character (0x41F86E) into current name slot of A1. */
static int sPb_0B6F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t slot = (uint16_t)(rd8(m, 0x0041F870u) - 1u);
    uint16_t pos = rd8(m, 0x0041F86Fu);
    uint8_t idx = rd8(m, 0x0041F86Eu);
    uint8_t ch;

    push_long(m, r, a1);                            /* 0x0B6F9C movem.l a1,-(a7) */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(slot << 4); /* 0x0B6FA0..0x0B6FAE */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(pos + 5u); /* 0x0B6FB0..0x0B6FBC */
    ch = rd8(m, 0x000B6F2Eu + idx);                 /* 0x0B6FBE..0x0B6FC6 */
    r->d[0] = ch;
    wr8(m, a1, ch);                                 /* 0x0B6FCC */
    r->a[1] = rd32(m, r->a[7]);                     /* 0x0B6FCE movem.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B6FD2 rts */
    return 0;
}

/* ROM 0x0B6F58: sync 0x41F86E alphabet cursor to current character in A1. */
static int sPb_0B6F58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t slot = (uint16_t)(rd8(m, 0x0041F870u) - 1u);
    uint16_t pos = rd8(m, 0x0041F86Fu);
    uint8_t cur;
    uint16_t d1w;

    push_long(m, r, a1);                            /* 0x0B6F58 movem.l a1,-(a7) */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(slot << 4);
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(pos + 5u);
    cur = rd8(m, a1);                               /* 0x0B6F7A */
    r->d[0] = cur;
    d1w = 0u;
    while (d1w < 0x27u) {                           /* 0x0B6F7E..0x0B6F8C */
        if (rd8(m, 0x000B6F2Eu + d1w) == cur) {
            break;
        }
        d1w++;
    }
    if (d1w >= 0x27u) {                             /* 0x0B6F8E */
        d1w = 0u;
    }
    r->d[1] = set_word(r->d[1], d1w);
    wr8(m, 0x0041F86Eu, (uint8_t)d1w);              /* 0x0B6F90 */
    r->a[1] = rd32(m, r->a[7]);                     /* 0x0B6F96 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B6F9A rts */
    return 0;
}

/* ROM 0x0B7012: censor forbidden 3-letter names to "PB3". */
static int sPb_0B7012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1, a0;
    uint16_t slot, cnt, d0w;

    r->a[7] = sp - 12u;                             /* 0x0B7012 movem.l d0/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a1 = (rd16(m, 0x0041F76Cu) == 1u) ? 0x0041EFF0u : 0x0041F040u; /* 0x0B7016..0x0B7026 */
    slot = (uint16_t)(rd8(m, 0x0041F870u) - 1u);
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)((slot << 4) + 5u);
    a0 = 0x000B7088u;
    cnt = rd16(m, a0);
    a0 += 2u;
    d0w = (uint16_t)(cnt - 1u);
    do {                                            /* 0x0B704C..0x0B707E */
        if (rd8(m, a0) == rd8(m, a1) &&
            rd8(m, a0 + 1u) == rd8(m, a1 + 1u) &&
            rd8(m, a0 + 2u) == rd8(m, a1 + 2u)) {
            wr8(m, a1, 0x50u);                      /* 'P' */
            wr8(m, a1 + 1u, 0x42u);                 /* 'B' */
            wr8(m, a1 + 2u, 0x33u);                 /* '3' */
            break;
        }
        a0 += 4u;
        d0w = (uint16_t)(d0w - 1u);
    } while (d0w != 0xFFFFu);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B7082 movem.l (a7)+,d0/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0B7086 rts */
    return 0;
}

/* ROM 0x0B6E12: process directional/button input for name entry on table A1. */
static int sPb_0B6E12(const f3mem_t *m, f3regs_t *r)
{
    uint8_t dpad, btns;
    int rc;

    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0B6E12..0x0B6E1A */
        btns = rd8(m, 0x00407955u);                 /* 0x0B6E1C */
        dpad = rd8(m, 0x00407954u);                 /* 0x0B6E26 */
    } else {
        btns = rd8(m, 0x00407959u);                 /* 0x0B6E32 */
        dpad = rd8(m, 0x00407958u);                 /* 0x0B6E3C */
    }
    wr8(m, 0x0041F832u, btns);
    wr8(m, 0x0041F831u, dpad);

    if ((btns & 0x10u) != 0u) {                     /* 0x0B6E46..0x0B6E4E */
        uint8_t pos;
        push_long(m, r, 0x000B6FEEu);               /* 0x0B6FEC bsr.b $b6f9c */
        rc = sPb_0B6F9C(m, r);
        if (rc < 0) return rc;
        pos = (uint8_t)(rd8(m, 0x0041F86Fu) + 1u);  /* 0x0B6FEE */
        wr8(m, 0x0041F86Fu, pos);
        if (pos < 3u) {                             /* 0x0B6FF6..0x0B6FFE */
            push_long(m, r, 0x000B700Eu);           /* 0x0B700A bsr.w $b6f58 */
            rc = sPb_0B6F58(m, r);
            if (rc < 0) return rc;
            r->d[0] &= 0xFFFF0000u;                 /* 0x0B700E clr.w d0 */
        } else {
            push_long(m, r, 0x000B7004u);           /* 0x0B7000 bsr.w $b7012 */
            rc = sPb_0B7012(m, r);
            if (rc < 0) return rc;
            r->d[0] = set_word(r->d[0], 1u);        /* 0x0B7004 move.w #$1,d0 */
        }
        r->a[7] += 4u;                              /* 0x0B7008 / 0x0B7010 rts */
        return 0;
    }
    if ((btns & 0x08u) != 0u) {                     /* 0x0B6E52..0x0B6E5A */
        uint8_t c = (uint8_t)(rd8(m, 0x0041F86Eu) + 1u);
        wr8(m, 0x0041F86Eu, (c >= 0x26u) ? 0u : c);
    } else if ((btns & 0x04u) != 0u) {              /* 0x0B6E5C..0x0B6E64 */
        uint8_t c = rd8(m, 0x0041F86Eu);
        wr8(m, 0x0041F86Eu, (c == 0u) ? 0x25u : (uint8_t)(c - 1u));
    }

    if ((dpad & 0x08u) != 0u) {                     /* 0x0B6E66..0x0B6E6E */
        uint8_t hold = (uint8_t)(rd8(m, 0x0041F87Du) + 1u);
        if (hold >= 0x1Eu) {
            hold = 0x1Eu;
            if ((rd8(m, 0x0041F84Cu) & 1u) == 0u) {
                uint8_t c = (uint8_t)(rd8(m, 0x0041F86Eu) + 1u);
                wr8(m, 0x0041F86Eu, (c >= 0x26u) ? 0u : c);
            }
        }
        wr8(m, 0x0041F87Du, hold);
    } else if ((dpad & 0x04u) != 0u) {              /* 0x0B6E70..0x0B6E78 */
        uint8_t hold = (uint8_t)(rd8(m, 0x0041F87Du) + 1u);
        if (hold >= 0x1Eu) {
            hold = 0x1Eu;
            if ((rd8(m, 0x0041F84Cu) & 1u) == 0u) {
                uint8_t c = rd8(m, 0x0041F86Eu);
                wr8(m, 0x0041F86Eu, (c == 0u) ? 0x25u : (uint8_t)(c - 1u));
            }
        }
        wr8(m, 0x0041F87Du, hold);
    } else {
        wr8(m, 0x0041F87Du, 0u);                    /* 0x0B6E7A clr.b $41f87d.l */
    }

    push_long(m, r, 0x000B6EB4u);                   /* 0x0B6EB0 bsr.w $b6f9c */
    rc = sPb_0B6F9C(m, r);
    if (rc < 0) return rc;
    r->d[0] &= 0xFFFF0000u;                         /* 0x0B700E clr.w d0 */
    r->a[7] += 4u;                                  /* 0x0B7010 rts */
    return 0;
}

/* ROM 0x0B7094: draw underline cursor sprite beneath the active name character. */
static int sPb_0B7094(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000B6C08u;
    uint16_t slot = (uint16_t)(rd8(m, 0x0041F870u) - 1u);
    uint16_t pos = rd8(m, 0x0041F86Fu);
    uint16_t x, y;
    int rc;

    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)(slot << 4); /* 0x0B7094..0x0B70A8 */
    r->a[1] = a1;
    x = (uint16_t)(rd16(m, a1 + 0x0Cu) + (pos << 4)); /* 0x0B70AA..0x0B70B8 */
    y = (uint16_t)(rd16(m, a1 + 0x0Eu) + 0x1Du);    /* 0x0B70BA..0x0B70BE */
    r->d[0] = x;
    r->d[2] = pos << 4;
    r->d[1] = set_word(r->d[1], y);

    push_word(m, r, 0u);                            /* 0x0B70C2 */
    push_word(m, r, 0x0128u);                       /* 0x0B70C6 */
    push_word(m, r, y);                             /* 0x0B70CA */
    push_word(m, r, x);                             /* 0x0B70CC */
    push_word(m, r, 0u);                            /* 0x0B70CE */
    push_long(m, r, 0x000183A2u);                   /* 0x0B70D2 */
    push_long(m, r, 0x000B70DEu);                   /* 0x0B70D8 jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0B70DE */
    r->a[7] += 4u;                                  /* 0x0B70E2 rts */
    return 0;
}

/* ROM 0x0B650C: dispatch high-score name entry state 0x41F774; returns D0.w != 0 when finished. */
static int sPb_0B650C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F774u);             /* 0x0B650C move.w $41f774.l,d0 */
    uint32_t target = rd32(m, 0x000B651Cu + (uint32_t)(int32_t)(int16_t)st * 4u); /* 0x0B6512 */
    int rc;

    r->d[0] = set_word(r->d[0], st);
    r->a[0] = target;                               /* 0x0B6516 nop ; 0x0B6518 nop ; 0x0B651A jmp (a0) */

    if (target == 0x000B652Cu) {                    /* 0x0B652C */
        wr16(m, 0x0041F816u, 0u);                   /* 0x0B652C */
        wr16(m, 0x0041F7F2u, 0x00B9u);              /* 0x0B6532 */
        wr8(m, 0x0041F86Eu, 1u);                    /* 0x0B653A */
        wr8(m, 0x0041F870u, 0u);                    /* 0x0B6542 */
        wr8(m, 0x0041F86Fu, 0u);                    /* 0x0B6548 */
        wr16(m, 0x0041F7FCu, 0u);                   /* 0x0B654E */
        r->a[1] = (rd16(m, 0x0041F76Cu) == 1u) ? 0x0041EFF0u : 0x0041F040u; /* 0x0B6554..0x0B6564 */
        push_long(m, r, 0x000B656Eu);               /* 0x0B656A bsr.w $b6c58 */
        rc = sPb_0B6C58(m, r);
        if (rc < 0) return rc;
        if ((uint16_t)r->d[0] == 0u) {              /* 0x0B656E..0x0B6570 */
            wr16(m, 0x0041F7FCu, 0u);               /* 0x0B6622 */
            r->d[0] = set_word(r->d[0], 1u);        /* 0x0B6628 */
            r->a[7] += 4u;                          /* 0x0B662C rts */
            return 0;
        }
        wr8(m, 0x0041F870u, (uint8_t)r->d[0]);      /* 0x0B6574 */
        push_long(m, r, 0x000B6580u);               /* 0x0B657A jsr $a74a6.l */
        rc = sPb_0A74A6(m, r);
        if (rc < 0) return rc;
        wr16(m, 0x00407B92u, 1u);                   /* 0x0B6580 */
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B65E6 */
    } else if (target == 0x000B65A4u) {             /* 0x0B65A4 */
        r->a[1] = (rd16(m, 0x0041F76Cu) == 1u) ? 0x0041EFF0u : 0x0041F040u; /* 0x0B65A4..0x0B65B4 */
        push_long(m, r, 0x000B65BEu);               /* 0x0B65BA bsr.w $b6e12 */
        rc = sPb_0B6E12(m, r);
        if (rc < 0) return rc;
        if ((uint16_t)r->d[0] != 0u) {              /* 0x0B65BE..0x0B65C0 */
            push_long(m, r, 0x000B65E0u);           /* 0x0B65DC bsr.w $b7012 */
            rc = sPb_0B7012(m, r);
            if (rc < 0) return rc;
            wr16(m, 0x0041F7FCu, 0u);               /* 0x0B65E0 */
            wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B65E6 */
        } else {
            push_long(m, r, 0x000B65C6u);           /* 0x0B65C2 bsr.w $b7094 */
            rc = sPb_0B7094(m, r);
            if (rc < 0) return rc;
            push_long(m, r, 0x000B65CAu);           /* 0x0B65C6 bsr.w $b6d6e */
            rc = sPb_0B6D6E(m, r);
            if (rc < 0) return rc;
            wr16(m, 0x0041F7FCu, (uint16_t)(rd16(m, 0x0041F7FCu) + 1u)); /* 0x0B65CA */
            if (rd16(m, 0x0041F7FCu) >= 0x04B0u) {  /* 0x0B65D2..0x0B65DA */
                push_long(m, r, 0x000B65E0u);       /* 0x0B65DC */
                rc = sPb_0B7012(m, r);
                if (rc < 0) return rc;
                wr16(m, 0x0041F7FCu, 0u);           /* 0x0B65E0 */
                wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B65E6 */
            }
        }
    } else if (target == 0x000B658Au) {             /* 0x0B658A */
        uint16_t t = (uint16_t)(rd16(m, 0x0041F7FCu) + 1u); /* 0x0B658A */
        wr16(m, 0x0041F7FCu, t);
        if (t >= 0x003Cu) {                         /* 0x0B6592..0x0B659A */
            wr16(m, 0x0041F7FCu, 0u);               /* 0x0B659C */
            wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0B65E6 */
        }
    } else {
        return Pb_0B660E(m, r);                     /* 0x0B660E */
    }

    r->d[0] &= 0xFFFF0000u;                         /* 0x0B65EE clr.w d0 */
    push_long(m, r, r->d[0]);                       /* 0x0B65F0 movem.l d0,-(a7) */
    if (rd16(m, 0x0041F76Cu) == 1u) {               /* 0x0B65F4..0x0B65FC */
        push_long(m, r, 0x000B6608u);               /* 0x0B6604 bsr.w $b662e */
        rc = sPb_0B662E_or_0B6644(m, r, 1);
    } else {
        push_long(m, r, 0x000B6602u);               /* 0x0B65FE bsr.w $b6644 */
        rc = sPb_0B662E_or_0B6644(m, r, 0);
    }
    if (rc < 0) return rc;
    r->d[0] = rd32(m, r->a[7]);                     /* 0x0B6608 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B660C rts */
    return 0;
}

/* ROM 0x003EAC: flush pending palette commands from A5-0x1B54. */
static int sPb_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    uint32_t sp;
    int rc;

    r->a[7] -= 32u;                                 /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    sp = r->a[7];

    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB0..0x003EBA */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC */
    r->d[0] = 0u;                                   /* 0x003EBE */
    d3w = 0u;
    d2w = 0x7Fu;                                    /* 0x003EC0 */
    do {
        uint8_t d4b = rd8(m, a5 - 0x1B54u + (int16_t)d3w); /* 0x003EC2..0x003EC6 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        if (d4b != 0u) {                            /* 0x003ECA */
            wr8(m, a5 - 0x1B54u + (int16_t)d3w, 0u); /* 0x003ECC */
            wr16(m, a5 - 0x1AD4u, 0x0486u);         /* 0x003ED0..0x003ED4 */
            wr8(m, a5 - 0x1AD2u, d4b);              /* 0x003ED8 */
            wr8(m, a5 - 0x1AD1u, 0u);               /* 0x003EDA */
            r->a[2] = a5 - 0x1AD0u;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            rc = Pb_003C32(m, r);
            if (rc < 0) return rc;
            wr16(m, a5 - 0x1AD4u, 0x0382u);         /* 0x003EE2..0x003EE6 */
            wr8(m, a5 - 0x1AD2u, d4b);              /* 0x003EEA */
            r->a[2] = a5 - 0x1AD1u;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            rc = Pb_003C32(m, r);
            if (rc < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x003EF2 dbra d2, $3ec2 */
    } while (d2w != 0xFFFFu);

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);       /* 0x003EF6 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 */

    r->d[0] = rd32(m, sp + 0u);                     /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[7] = sp + 32u + 4u;                        /* 0x003F00 rts */
    return 0;
}

/* ROM 0x003E00: dispatch palette command for entry arg.w. */
static int sPb_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x00C00000u;
    uint16_t arg, d1w;
    uint8_t cmd;
    uint32_t a0, sp;
    int rc;

    r->a[7] -= 24u;                                 /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);
    sp = r->a[7];

    arg = rd16(m, sp + 0x1Cu);                      /* 0x003E04 move.w $1c(a7), d0 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E08..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)arg * 4u); /* 0x003E18 */
    cmd = rd8(m, a0);                               /* 0x003E1C..0x003E1E */
    a0 += 1u;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);

    if (cmd >= 5u) {
        return -1;
    }
    if (cmd == 0u || cmd == 1u) {                   /* 0x003E20..0x003E28 -> 0x003E42 */
        uint8_t idx = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint8_t v = rd8(m, a5 - 0x1B54u + idx);
        push_long(m, r, 0x00003E2Cu);
        r->d[0] = idx;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | v;
        if (v != 0u) {                              /* 0x003E52 */
            wr8(m, a5 - 0x1B54u + idx, 0u);         /* 0x003E54 */
            wr16(m, a5 - 0x1AD4u, 0x0486u);         /* 0x003E58..0x003E5C */
            wr8(m, a5 - 0x1AD2u, v);                /* 0x003E60 */
            wr8(m, a5 - 0x1AD1u, 0u);               /* 0x003E62 */
            r->a[2] = a5 - 0x1AD0u;
            push_long(m, r, 0x00003E6Au);           /* 0x003E66 bsr.w $3c32 */
            rc = Pb_003C32(m, r);
            if (rc < 0) return rc;
            wr16(m, a5 - 0x1AD4u, 0x0382u);         /* 0x003E6A..0x003E6E */
            wr8(m, a5 - 0x1AD2u, v);                /* 0x003E72 */
            r->a[2] = a5 - 0x1AD1u;
            push_long(m, r, 0x00003E78u);           /* 0x003E74 bsr.w $3c32 */
            rc = Pb_003C32(m, r);
            if (rc < 0) return rc;
        }
        r->a[7] += 4u;                              /* 0x003E78 rts */
    } else if (cmd == 2u) {                         /* 0x003E28 -> 0x003E7A */
        r->d[0] = rd16(m, 0x00003E38u + 4u);
        push_long(m, r, 0x00003E2Cu);
        rc = Pb_003E7A(m, r);
        if (rc < 0) return rc;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);       /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, sp + 0u);                     /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[1] = rd32(m, sp + 16u);
    r->a[2] = rd32(m, sp + 20u);
    r->a[7] = sp + 24u + 4u;                        /* 0x003E36 rts */
    return 0;
}

/* ROM 0x0A3122: flush or release palette slot 0x41F7F2. */
static int sPb_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t slot = (int16_t)rd16(m, 0x0041F7F2u);   /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (slot <= 0) {                                /* 0x0A3128..0x0A312A bmi/beq $a311a */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        rc = sPb_003EAC(m, r);
        if (rc < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A3120 rts */
        return 0;
    }
    push_word(m, r, (uint16_t)slot);                /* 0x0A312C move.w $41f7f2.l, -(a7) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    rc = sPb_003E00(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A3138 lea.l $2(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0A313C..0x0A3120 rts */
    return 0;
}

int Pb_0A19AE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A19B4u);                   /* 0x0A19AE jsr $b650c.l */
    rc = sPb_0B650C(m, r);
    if (rc < 0) {
        return rc;
    }
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x0A19B4..0x0A19B6 tst.w d0 ; beq.b $a19d4 */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A19B8 clr.w $41f774.l */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A19BE clr.w $41f7da.l */
        wr16(m, 0x0041F772u, 0x0017u);              /* 0x0A19C4 move.w #$17, $41f772.l */
        push_long(m, r, 0x000A19D0u);               /* 0x0A19CC bsr.w $a3122 */
        rc = sPb_0A3122(m, r);
        if (rc < 0) {
            return rc;
        }
        if (r->pc == 0x000A19AEu) {
            r->pc = 0x000A0C98u;                    /* 0x0A19D0 bra.w $a0c98 */
            return 0;
        }
        return Pb_0A0C98(m, r);                    /* 0x0A19D0 bra.w $a0c98 */
    }
    r->a[7] += 4u;                                  /* 0x0A19D4 rts */
    return 0;
}
