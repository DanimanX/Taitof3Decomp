/* ROM 0x0A2D98: dispatch continue/retry sub-state from 0x41F774 via jump table at 0x0A2DA8. */
#include "pb_auto.h"

/* ROM 0x0A81DC: stage active player struct (P1 or P2) and input/flag mirrors into working globals. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A81DC..0x0A81E4 cmpi.b #$1, $41f85e.l ; bne.w $a829e */
        return Pb_0A81E8(m, r);
    }
    return Pb_0A829E(m, r);
}

/* ROM 0x0A842A: restore active player flags and struct fields from working globals. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A842A..0x0A8432 cmpi.b #$1, $41f85e.l ; bne.w $a8474 */
        return Pb_0A8436(m, r);
    }
    return Pb_0A8474(m, r);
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

/* partial 0x0A2F48: shared frame update tail 0x0A2F48..0x0A2F9C (optional phase advance + per-frame round tick + Pb_0A2E04). */
static int sub_0A2F60(const f3mem_t *m, f3regs_t *r, int advance_phase)
{
    int rc;

    if (advance_phase) {
        push_long(m, r, 0x000A2F4Eu);               /* 0x0A2F48 jsr $a81dc.l */
        if ((rc = sub_0A81DC(m, r)) < 0) return rc;
        wr8(m, r->a[0] + 0xCBu, 0u);                /* 0x0A2F4E clr.b $cb(a0) */
        push_long(m, r, 0x000A2F58u);               /* 0x0A2F52 jsr $a842a.l */
        if ((rc = sub_0A842A(m, r)) < 0) return rc;
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A2F58 addi.w #$1, $41f774.l */
    }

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

    return Pb_0A2E04(m, r);                         /* 0x0A2F9C bra.w $a2e04 */
}

/* ROM 0x0A2E6E: animate continue overlay entry via byte table 0x0A2E90 indexed by $CB(A0). */
static int sub_0A2E6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t idx = (uint32_t)rd8(m, a0 + 0xCBu);    /* 0x0A2E6E..0x0A2E70 moveq #$0, d0 ; move.b $cb(a0), d0 */
    uint8_t val = rd8(m, 0x000A2E90u + idx);        /* 0x0A2E74 move.b $a2e90(pc, d0.w), d0 */

    r->d[0] = val;
    if (val == 0x40u) {                             /* 0x0A2E78..0x0A2E7C cmpi.b #$40, d0 ; beq.w $a2f48 */
        return sub_0A2F60(m, r, 1);
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)val); /* 0x0A2E80 ext.w d0 */
    wr16(m, a0 + 0xB6u, (uint16_t)(rd16(m, a0 + 0xB6u) + (uint16_t)r->d[0])); /* 0x0A2E82 add.w d0, $b6(a0) */
    wr8(m, a0 + 0xCBu, (uint8_t)(rd8(m, a0 + 0xCBu) + 1u)); /* 0x0A2E86 addi.b #$1, $cb(a0) */
    return sub_0A2F60(m, r, 0);                     /* 0x0A2E8C bra.w $a2f60 */
}

/* ROM 0x0A2EE0: wait 60..120 frames for active player button press, then advance phase. */
static int sub_0A2EE0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t t = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u); /* 0x0A2EE0 addi.w #$1, $41f7da.l */
    int advance = 0;

    wr16(m, 0x0041F7DAu, t);
    if (t >= 0x003Cu) {                             /* 0x0A2EE8..0x0A2EF0 cmpi.w #$3c, $41f7da.l ; bcs.w $a2f60 */
        uint8_t btn = (rd8(m, 0x0041F85Eu) == 1u)   /* 0x0A2EF4..0x0A2F0E */
                    ? rd8(m, 0x00407954u)
                    : rd8(m, 0x00407958u);
        if (btn != 0u || t >= 0x0078u) {            /* 0x0A2F10..0x0A2F18 */
            advance = 1;
        }
    }
    return sub_0A2F60(m, r, advance);
}

/* ROM 0x0A2EA8: animate continue overlay exit via byte table 0x0A2ECA indexed by $CB(A0). */
static int sub_0A2EA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t idx = (uint32_t)rd8(m, a0 + 0xCBu);    /* 0x0A2EA8..0x0A2EAA moveq #$0, d0 ; move.b $cb(a0), d0 */
    uint8_t val = rd8(m, 0x000A2ECAu + idx);        /* 0x0A2EAE move.b $a2eca(pc, d0.w), d0 */

    r->d[0] = val;
    if (val == 0x40u) {                             /* 0x0A2EB2..0x0A2EB6 cmpi.b #$40, d0 ; beq.w $a2f48 */
        return sub_0A2F60(m, r, 1);
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)val); /* 0x0A2EBA ext.w d0 */
    wr16(m, a0 + 0xB6u, (uint16_t)(rd16(m, a0 + 0xB6u) + (uint16_t)r->d[0])); /* 0x0A2EBC add.w d0, $b6(a0) */
    wr8(m, a0 + 0xCBu, (uint8_t)(rd8(m, a0 + 0xCBu) + 1u)); /* 0x0A2EC0 addi.b #$1, $cb(a0) */
    return sub_0A2F60(m, r, 0);                     /* 0x0A2EC6 bra.w $a2f60 */
}

/* ROM 0x0A2F1C: switch back to active gameplay mode (41F76E=2, 41F76C=1), set +0x56=1 and bit 5 of 0x41F83B, then tick frame. */
static int sub_0A2F1C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    wr16(m, 0x0041F76Eu, 2u);                       /* 0x0A2F1C move.w #$2, $41f76e.l */
    wr16(m, 0x0041F76Cu, 1u);                       /* 0x0A2F24 move.w #$1, $41f76c.l */
    push_long(m, r, 0x000A2F32u);                   /* 0x0A2F2C jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;
    wr8(m, r->a[0] + 0x56u, 1u);                    /* 0x0A2F32 move.b #$1, $56(a0) */
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x20u)); /* 0x0A2F38 bset.b #$5, $41f83b.l */
    push_long(m, r, 0x000A2F46u);                   /* 0x0A2F40 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;
    return sub_0A2F60(m, r, 0);                     /* 0x0A2F46 bra.b $a2f60 */
}

int Pb_0A2D98(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = rd16(m, 0x0041F774u);            /* 0x0A2D98 move.w $41f774.l, d0 */
    uint32_t a1 = rd32(m, 0x000A2DA8u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0A2D9E movea.l $a2da8(pc, d0.w*4), a1 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[1] = a1;

    switch (a1) {                                   /* 0x0A2DA6 jmp (a1) */
    case 0x000A2DBCu: return Pb_0A2DBC(m, r);
    case 0x000A2E6Eu: return sub_0A2E6E(m, r);
    case 0x000A2EE0u: return sub_0A2EE0(m, r);
    case 0x000A2EA8u: return sub_0A2EA8(m, r);
    case 0x000A2F1Cu: return sub_0A2F1C(m, r);
    default: return -1;
    }
}
