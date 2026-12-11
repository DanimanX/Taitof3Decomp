/* ROM 0x09B03C: initialize and tick object type 0x09B03C (state dispatch via A4+0x43). */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, rem;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    rem = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

/* ROM 0x02A0E2: divide D0 by [A5-0x3EFC] and (D1 - [A5-0x3F00]) by [A5-0x3EFC]. */
static int sGl_02A0E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2 = rd16(m, a5 - 0x3EFCu);            /* 0x02A0E2 move.w -$3efc(a5),d2 */

    r->d[2] = set_word(r->d[2], d2);
    r->d[0] = divs_w(r->d[0], d2);                  /* 0x02A0E6 divs.w d2,d0 */
    r->d[1] -= rd32(m, a5 - 0x3F00u);               /* 0x02A0E8 sub.l -$3f00(a5),d1 */
    r->d[1] = divs_w(r->d[1], d2);                  /* 0x02A0EC divs.w d2,d1 */
    r->a[7] += 4u;                                  /* 0x02A0EE rts */
    return 0;
}

/* ROM 0x02A554: append a sprite record (desc A0, pos D0/D1, prio D3, angle D5) to A5+0x40C4. */
static int sGl_02A554(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x40C4u);            /* 0x02A554 movea.l $40c4(a5),a1 */

    r->a[1] = a1;
    if (a1 >= 0x0040C5CAu) {                        /* 0x02A558 cmpa.l #$40c5ca,a1 ; bcc.b $2a586 */
        /* 0x02A586 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr16(m, a5 + 0x40C8u, (uint16_t)(rd16(m, a5 + 0x40C8u) + 1u)); /* 0x02A560 addq.w #1,$40c8(a5) */
    {
        uint16_t d0 = (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x3F04u)); /* 0x02A564 */
        uint16_t d1 = (uint16_t)((uint16_t)r->d[1] + rd16(m, a5 - 0x3F02u)); /* 0x02A568 */

        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], d1);
        wr16(m, a1 + 0u, 0u);                       /* 0x02A56C clr.w (a1)+ */
        wr16(m, a1 + 2u, 0u);                       /* 0x02A56E clr.w (a1)+ */
        wr16(m, a1 + 4u, (uint16_t)r->d[3]);        /* 0x02A570 move.w d3,(a1)+ */
        wr16(m, a1 + 6u, d0);                       /* 0x02A572 move.w d0,(a1)+ */
        wr16(m, a1 + 8u, d1);                       /* 0x02A574 move.w d1,(a1)+ */
        wr16(m, a1 + 10u, (uint16_t)r->d[5]);       /* 0x02A576 move.w d5,(a1)+ */
        wr32(m, a1 + 12u, r->a[0]);                 /* 0x02A578 move.l a0,(a1)+ */
        wr32(m, a1 + 16u, 0x00032652u);             /* 0x02A57A move.l #$32652,(a1)+ */
        a1 += 20u;
        wr32(m, a5 + 0x40C4u, a1);                  /* 0x02A580 move.l a1,$40c4(a5) */
        r->a[1] = a1;
    }
    r->a[7] += 4u;                                  /* 0x02A584 rts */
    return 0;
}

/* ROM 0x02A5D4: append a sprite record (desc A0, pos D0/D1, prio D3, angle D5, handler 0x32446) to A5+0x40C4. */
static int sGl_02A5D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x40C4u);            /* 0x02A5D4 movea.l $40c4(a5),a1 */

    r->a[1] = a1;
    if (a1 >= 0x0040C5CAu) {                        /* 0x02A5D8 cmpa.l #$40c5ca,a1 ; bcc.b $2a606 */
        /* 0x02A606 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr16(m, a5 + 0x40C8u, (uint16_t)(rd16(m, a5 + 0x40C8u) + 1u)); /* 0x02A5E0 addq.w #1,$40c8(a5) */
    {
        uint16_t d0 = (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 - 0x3F04u)); /* 0x02A5E4 */
        uint16_t d1 = (uint16_t)((uint16_t)r->d[1] + rd16(m, a5 - 0x3F02u)); /* 0x02A5E8 */

        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], d1);
        wr16(m, a1 + 0u, 0u);                       /* 0x02A5EC clr.w (a1)+ */
        wr16(m, a1 + 2u, 0u);                       /* 0x02A5EE clr.w (a1)+ */
        wr16(m, a1 + 4u, (uint16_t)r->d[3]);        /* 0x02A5F0 move.w d3,(a1)+ */
        wr16(m, a1 + 6u, d0);                       /* 0x02A5F2 move.w d0,(a1)+ */
        wr16(m, a1 + 8u, d1);                       /* 0x02A5F4 move.w d1,(a1)+ */
        wr16(m, a1 + 10u, (uint16_t)r->d[5]);       /* 0x02A5F6 move.w d5,(a1)+ */
        wr32(m, a1 + 12u, r->a[0]);                 /* 0x02A5F8 move.l a0,(a1)+ */
        wr32(m, a1 + 16u, 0x00032446u);             /* 0x02A5FA move.l #$32446,(a1)+ */
        a1 += 20u;
        wr32(m, a5 + 0x40C4u, a1);                  /* 0x02A600 move.l a1,$40c4(a5) */
        r->a[1] = a1;
    }
    r->a[7] += 4u;                                  /* 0x02A604 rts */
    return 0;
}

/* ROM 0x03A936: choose the nearer active player target record in A1. */
static int sGl_03A936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t d0 = rd16(m, a4 + 0x24u);              /* 0x03A936 movem.w $24(a4),d0-d1 */
    uint16_t d1 = rd16(m, a4 + 0x26u);
    uint8_t d4 = rd8(m, a5 - 0x34EEu);              /* 0x03A93C move.b -$34ee(a5),d4 */

    r->d[0] = (uint32_t)(int32_t)(int16_t)d0;
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;

    if (d4 == 0u || (d4 & 0x02u) == 0u) {           /* 0x03A940..0x03A946 */
        r->a[1] = a5 - 0x34ECu;                     /* 0x03A976 lea.l -$34ec(a5),a1 */
        r->a[7] += 4u;                              /* 0x03A97A rts */
        return 0;
    }
    /* 0x03A948 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x09B1F8: check lock-on hits, project position, aim toward player, and fire twin shots. */
static int sGl_09B1F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0009B1FEu);                   /* 0x09B1F8 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x09B1FE beq.b $9b242 */
        /* 0x09B200 (no capture reaches it yet, not counted) */
        return -1;
    }

    if (rd16(m, a4 + 0x36u) != 1u) {                /* 0x09B242 cmpi.w #1,$36(a4) ; beq.b $9b24c */
        /* 0x09B24A (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[5] = 0u;                                   /* 0x09B24C moveq #0,d5 */
    {
        uint8_t d5 = (uint8_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4); /* 0x09B24E..0x09B254 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5;
    }
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x09B256 move.w $46(a4),d3 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09B25A movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = 0x000C4888u;                          /* 0x09B260 lea.l $c4888.l,a0 */
    push_long(m, r, 0x0009B26Cu);                   /* 0x09B266 jsr $2a5d4.l */
    if (sGl_02A5D4(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);         /* 0x09B26C movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    {
        uint8_t c = (uint8_t)((rd8(m, a4 + 0x60u) + 1u) & 7u); /* 0x09B272..0x09B276 */
        wr8(m, a4 + 0x60u, c);
        if (c == 0u) {                              /* 0x09B27C bne.b $9b29e */
            push_long(m, r, 0x0009B284u);           /* 0x09B27E jsr $3a936.l */
            if (sGl_03A936(m, r) < 0)
                return -1;
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x09B284 movem.w $24(a4),d0-d1 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
            r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 0x24u); /* 0x09B28A movem.w $24(a1),d2-d3 */
            r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 0x26u);
            push_long(m, r, 0x0009B296u);           /* 0x09B290 jsr $a6ea.l */
            if (Gl_00A6EA(m, r) < 0)
                return -1;
            wr8(m, a4 + 0x61u, (uint8_t)r->d[0]);   /* 0x09B296 move.b d0,$61(a4) */
            wr16(m, a4 + 0x62u, (uint16_t)r->d[1]); /* 0x09B29A move.w d1,$62(a4) */
        }
    }

    if ((int16_t)rd16(m, a4 + 0x26u) < 0x0098) {    /* 0x09B29E cmpi.w #$98,$26(a4) ; bge.b $9b2b4 */
        /* 0x09B2A6 (no capture reaches it yet, not counted) */
        return -1;
    }

    {
        uint16_t d0 = (uint16_t)((rd16(m, a5 - 0x5CF0u) << 5) + 0x0100u); /* 0x09B2B4..0x09B2BA */
        uint16_t d3 = (uint16_t)(rd16(m, a4 + 0x64u) - d0);               /* 0x09B2BE..0x09B2C2 */
        r->d[0] = set_word(r->d[0], d0);
        r->d[3] = set_word(r->d[3], d3);
        wr16(m, a4 + 0x64u, d3);                    /* 0x09B2C4 move.w d3,$64(a4) */
        if ((int16_t)d3 >= 0) {                     /* 0x09B2C8 bpl.w $9b34c */
            r->a[7] += 4u;                          /* 0x09B34C rts */
            return 0;
        }
    }

    wr16(m, a4 + 0x64u, 0x3C00u);                   /* 0x09B2CC move.w #$3c00,$64(a4) */
    if (rd16(m, a4 + 0x62u) < 0x0068u) {           /* 0x09B2D2 cmpi.w #$68,$62(a4) ; bcs.b $9b34c */
        r->a[7] += 4u;
        return 0;
    }

    {
        int16_t d0s = (int16_t)rd16(m, a5 - 0x5CF0u); /* 0x09B2DA..0x09B2E4 */
        uint16_t d0 = (uint16_t)(-(d0s * 4) + 0x0010);
        r->d[0] = set_word(r->d[0], d0);
        if ((int16_t)rd16(m, a4 + 0x26u) <= (int16_t)d0) { /* 0x09B2E8 cmp.w $26(a4),d0 ; bge.b $9b34c */
            r->a[7] += 4u;
            return 0;
        }
    }

    {
        uint8_t d0 = rd8(m, a4 + 0x61u);            /* 0x09B2EE move.b $61(a4),d0 */
        uint8_t d5 = rd8(m, a4 + 0x38u);            /* 0x09B2F2 move.b $38(a4),d5 */
        d0 = (uint8_t)(d0 - d5 + 0x0Cu);            /* 0x09B2F6..0x09B2F8 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | d5;
        if (d0 > 0x18u) {                           /* 0x09B2FC cmpi.b #$18,d0 ; bhi.b $9b34c */
            r->a[7] += 4u;
            return 0;
        }
    }

    /* 0x09B302 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x09B1A4: submit variant-2 sprites using A4+0x48/0x4A. */
static int sGl_09B1A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0;

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x09B1A4 move.w $46(a4),d3 */
    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x09B1A8..0x09B1AC */
    wr32(m, a4 + 0x0Cu, d0);                        /* 0x09B1B0 move.l d0,$c(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09B1B4 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = 0x000C486Au;                          /* 0x09B1BA */
    push_long(m, r, 0x0009B1C6u);                   /* 0x09B1C0 jsr $2a554.l */
    if (sGl_02A554(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);         /* 0x09B1C6 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09B1CC */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0040u)); /* 0x09B1D2 */
    r->a[0] = 0x000C4876u;                          /* 0x09B1D6 */
    return sGl_02A554(m, r);                        /* 0x09B1DC jmp $2a554.l */
}

int Gl_09B03C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx;
    uint32_t a0;
    uint32_t d0;

    wr16(m, a4 + 0x46u, 0x0018u);                   /* 0x09B03C move.w #$18,$46(a4) */
    wr16(m, a4 + 0x36u, 0x0001u);                   /* 0x09B042 move.w #$1,$36(a4) */
    wr32(m, a4 + 0x18u, 0u);                        /* 0x09B048..0x09B04A */
    wr32(m, a4 + 0x1Cu, 0u);                        /* 0x09B04E */
    wr32(m, a4 + 0x20u, 0u);                        /* 0x09B052 */

    idx = (uint16_t)rd8(m, a4 + 0x43u);             /* 0x09B056..0x09B05C */
    a0 = 0x0009B024u + (uint32_t)idx * 8u;          /* 0x09B05E lea.l $9b024(pc,d0.w*4),a0 */
    wr32(m, a4 + 0x08u, rd32(m, a0));               /* 0x09B062 move.l (a0)+,$8(a4) */
    d0 = rd32(m, a0 + 4u);                          /* 0x09B066 move.l (a0)+,d0 */
    r->a[0] = a0 + 8u;
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + d0);  /* 0x09B068 add.l d0,$14(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                  /* 0x09B06C move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                  /* 0x09B070 move.l $14(a4),d1 */
    push_long(m, r, 0x0009B07Au);                   /* 0x09B074 jsr $2a0e2.l */
    sGl_02A0E2(m, r);
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);         /* 0x09B07A movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);

    if ((int32_t)rd32(m, a4 + 0x08u) < 0) {         /* 0x09B080..0x09B08C */
        wr16(m, a4 + 0x38u, 0x5000u);
    } else {
        /* 0x09B08C (no capture reaches it yet, not counted) */
        return -1;
    }
    wr8(m, a4 + 0x60u, 7u);                         /* 0x09B092 move.b #7,$60(a4) */
    wr16(m, a4 + 0x64u, 0u);                        /* 0x09B098 clr.w $64(a4) */
    wr16(m, a4 + 0x62u, 0x3FFFu);                   /* 0x09B09C move.w #$3fff,$62(a4) */

    idx = (uint16_t)rd8(m, a4 + 0x43u);             /* 0x09B0A2..0x09B0AE */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x0009B0B2u + (uint32_t)idx * 2u);
    if (idx == 2u) {                                /* 0x09B190 */
        wr32(m, a4 + 0x04u, 0x0009B198u);           /* 0x09B190 move.l #$9b198,$4(a4) */
        push_long(m, r, 0x0009B19Cu);               /* 0x09B198 jsr $9b1f8(pc) */
        if (sGl_09B1F8(m, r) < 0)
            return -1;
        push_long(m, r, 0x0009B1A0u);               /* 0x09B19C jsr $9b1a4(pc) */
        if (sGl_09B1A4(m, r) < 0)
            return -1;
    } else {
        /* 0x09B0B8 / 0x09B124 (no capture reaches it yet, not counted) */
        return -1;
    }

    if ((int16_t)rd16(m, a4 + 0x26u) <= (int16_t)0xFF40u) { /* 0x09B1E2 cmpi.w #$ff40,$26(a4) ; ble.w $9b374 */
        /* 0x09B374 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[4] = 0u;                                   /* 0x09B1EC moveq #0,d4 */
    r->d[2] = set_word(r->d[2], 4u);                /* 0x09B1EE move.w #4,d2 */
    return Gl_03058A(m, r);                         /* 0x09B1F2 jmp $3058a.l */
}
