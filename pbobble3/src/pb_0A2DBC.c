/* ROM 0x0A2DBC: initialize continue/retry overlay state for active player, award 10000 bonus, tick round frame, and draw prompt sprites. */
#include "pb_auto.h"

/* ROM 0x0A81DC: stage active player struct (P1 or P2) and input/flag mirrors into working globals. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 cmpi.b #$1, $41f85e.l ; bne.w $a829e */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);                         /* 0x0A829E (no capture reaches it yet, not counted) */
}

/* ROM 0x0A842A: restore active player flags and struct fields from working globals. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 cmpi.b #$1, $41f85e.l ; bne.w $a8474 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);                         /* 0x0A8474 (no capture reaches it yet, not counted) */
}

/* ROM 0x0B5062: dispatch P1 AI controller if 0x40AFE5==1 and 0x41F772==2, else tail-jump to Pb_0B04CA. */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A cmpi.b #$1, $40afe5.l ; beq.w $b50be */
        /* 0x0B50BE..0x0B50D2 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F831u, 0u);
        wr8(m, 0x0041F832u, 0u);
        if (rd16(m, 0x0041F772u) == 2u) {
            return -1;
        }
    }
    return Pb_0B04CA(m, r);                         /* 0x0B50B8 jmp $b04ca.l */
}

int Pb_0A2DBC(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    uint16_t d1w;

    push_long(m, r, 0x000A2DC2u);                   /* 0x0A2DBC jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;

    wr8(m, r->a[0] + 0x56u, 8u);                    /* 0x0A2DC2 move.b #$8, $56(a0) */
    r->a[2] = 0x0041F698u;                          /* 0x0A2DC8 lea.l $41f698.l, a2 */
    wr32(m, r->a[2], 0x00010000u);                  /* 0x0A2DCE move.l #$10000, (a2) */

    push_long(m, r, 0x000A2DDAu);                   /* 0x0A2DD4 jsr $b4752.l */
    if ((rc = Pb_0B4752(m, r)) < 0) return rc;

    wr16(m, r->a[0] + 0xB6u, 0x00E0u);              /* 0x0A2DDA move.w #$e0, $b6(a0) */
    wr8(m, r->a[0] + 0xCBu, 0u);                    /* 0x0A2DE0 clr.b $cb(a0) */

    push_long(m, r, 0x000A2DEAu);                   /* 0x0A2DE4 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;

    push_word(m, r, 0x0017u);                       /* 0x0A2DEA move.w #$17, -(a7) */
    push_long(m, r, 0x000A2DF4u);                   /* 0x0A2DEE jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A2DF4 lea.l $2(a7), a7 */

    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A2DF8 addi.w #$1, $41f774.l */

    /* 0x0A2E00 bra.w $a2f60 */
    push_long(m, r, 0x000A2F66u);                   /* 0x0A2F60 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F6Cu);                   /* 0x0A2F66 jsr $8cba6.l */
    if ((rc = Pb_08CBA6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F72u);                   /* 0x0A2F6C jsr $8d01a.l */
    if ((rc = Pb_08D01A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F78u);                   /* 0x0A2F72 jsr $a1018.l */
    if ((rc = Pb_0A1018(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F7Eu);                   /* 0x0A2F78 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F84u);                   /* 0x0A2F7E jsr $b5062.l */
    if ((rc = sub_0B5062(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F8Au);                   /* 0x0A2F84 jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F90u);                   /* 0x0A2F8A jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F96u);                   /* 0x0A2F90 jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;
    push_long(m, r, 0x000A2F9Cu);                   /* 0x0A2F96 jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;

    /* 0x0A2F9C bra.w $a2e04 */
    push_long(m, r, 0x000A2E0Au);                   /* 0x0A2E04 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;

    r->d[2] = set_word(r->d[2], 0x018Fu);           /* 0x0A2E0A move.w #$18f, d2 */
    r->d[0] = set_word(r->d[0], 0x0060u);           /* 0x0A2E0E move.w #$60, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 0xB6u)); /* 0x0A2E12 move.w $b6(a0), d1 */
    r->a[1] = 0x0001C9B6u;                          /* 0x0A2E16 movea.l #$1c9b6, a1 */
    push_word(m, r, 0x0000u);                       /* 0x0A2E1C move.w #$0, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0A2E20 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x0A2E22 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0A2E24 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A2E26 move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);                       /* 0x0A2E2A move.l a1, -(a7) */
    push_long(m, r, 0x000A2E32u);                   /* 0x0A2E2C jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0A2E32 lea.l $e(a7), a7 */

    r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x0A2E36 move.w #$126, d2 */
    r->d[0] = set_word(r->d[0], 0x0070u);           /* 0x0A2E3A move.w #$70, d0 */
    d1w = (uint16_t)(rd16(m, r->a[0] + 0xB6u) + 0x0020u); /* 0x0A2E3E..0x0A2E42 move.w $b6(a0), d1 ; addi.w #$20, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = 0x0001C9F8u;                          /* 0x0A2E46 movea.l #$1c9f8, a1 */
    push_word(m, r, 0x0000u);                       /* 0x0A2E4C move.w #$0, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0A2E50 move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x0A2E52 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x0A2E54 move.w d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A2E56 move.w #$0, -(a7) */
    push_long(m, r, r->a[1]);                       /* 0x0A2E5A move.l a1, -(a7) */
    push_long(m, r, 0x000A2E62u);                   /* 0x0A2E5C jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x0A2E62 lea.l $e(a7), a7 */

    push_long(m, r, 0x000A2E6Cu);                   /* 0x0A2E66 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A2E6C rts */
    return 0;
}
