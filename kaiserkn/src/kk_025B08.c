/* ROM 0x025B08: attract-mode demo fight setup and loop task (resets round state, clears/reloads gfx & tasks) */
#include "kk_auto.h"

/* 0x000B56 helper: kill all active tasks matching group word at SP+4 */
static int helper_000B56(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, neg_flag;
    uint32_t a6;

    /* 0x000B56 movem.l d0/a6, -(a7) */
    push_long(m, r, r->a[6]);
    push_long(m, r, r->d[0]);
    /* 0x000B5A move.w $c(a7), d0 */
    d0w = rd16(m, r->a[7] + 0x0Cu);
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x000B5E lea.l $408162.l, a6 */
    a6 = 0x00408162u;
    do {
        /* 0x000B64 tst.w (a6) ; 0x000B66 beq.b $b70 */
        if (rd16(m, a6) != 0u) {
            /* 0x000B68 cmp.w $6(a6), d0 ; 0x000B6C bne.b $b70 */
            if (rd16(m, a6 + 6u) == d0w) {
                /* 0x000B6E clr.w (a6) */
                wr16(m, a6, 0u);
            }
        }
        /* 0x000B70 lea.l $200(a6), a6 */
        a6 += 0x200u;
    } while (a6 < 0x0040E162u); /* 0x000B74 cmpa.l #$40e162, a6 ; 0x000B7A bcs.b $b64 */
    /* 0x000B7C movea.l $40e162.l, a6 */
    a6 = rd32(m, 0x0040E162u);
    r->a[6] = a6;
    /* 0x000B82 tst.w -$2(a6) */
    neg_flag = rd16(m, a6 - 2u);
    /* 0x000B86 movem.l (a7)+, d0/a6 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x000B8A bpl.b $b8e */
    if ((int16_t)neg_flag >= 0) {
        /* 0x000B8E (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x000B8C rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x000CBA helper: kill tasks of group arg, then fall through into Kk_000CC4 */
static int helper_000CBA(const f3mem_t *m, f3regs_t *r)
{
    /* 0x000CBA move.w $4(a7), -(a7) */
    push_word(m, r, rd16(m, r->a[7] + 4u));
    /* 0x000CBE jsr $b56(pc) */
    push_long(m, r, 0x00000CC2u);
    if (helper_000B56(m, r) != 0) return -1;
    /* 0x000CC2 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x000CC4 fall through to Kk_000CC4 */
    return Kk_000CC4(m, r);
}

/* 0x0024D6 helper: clear layer 0 RAM */
static int helper_0024D6(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0024D6 lea.l $610000.l, a0 */
    r->a[0] = 0x00610000u;
    /* 0x0024DC move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x0024E2 jsr $1fc4.l */
    push_long(m, r, 0x000024E8u);
    if (Kk_001FC4(m, r) != 0) return -1;
    /* 0x0024E8 lea.l $62a000.l, a0 */
    r->a[0] = 0x0062A000u;
    /* 0x0024EE move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x0024F4 move.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], 0x003Fu);
    /* 0x0024F8 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x0024FE helper: clear layer 1 RAM */
static int helper_0024FE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0024FE lea.l $611000.l, a0 */
    r->a[0] = 0x00611000u;
    /* 0x002504 move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x00250A jsr $1fc4.l */
    push_long(m, r, 0x00002510u);
    if (Kk_001FC4(m, r) != 0) return -1;
    /* 0x002510 lea.l $62a200.l, a0 */
    r->a[0] = 0x0062A200u;
    /* 0x002516 move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x00251C move.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], 0x003Fu);
    /* 0x002520 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x0025CA helper: mask D1/2 words at (A0)+ with 0xFE00 */
static int helper_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;
    /* 0x0025CA move.w #$fe00, d0 */
    r->d[0] = set_word(r->d[0], 0xFE00u);
    /* 0x0025CE lsr.l #$1, d1 */
    r->d[1] >>= 1;
    /* 0x0025D0 subq.w #$1, d1 */
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);
    r->d[1] = set_word(r->d[1], d1w);
    do {
        /* 0x0025D2 and.w d0, (a0)+ */
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & 0xFE00u));
        r->a[0] += 2u;
        /* 0x0025D4 dbra d1, $25d2 */
        d1w = (uint16_t)(d1w - 1u);
        r->d[1] = set_word(r->d[1], d1w);
    } while (d1w != 0xFFFFu);
    /* 0x0025D8 rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x002526 helper: clear layer 2 RAM */
static int helper_002526(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002526 lea.l $612000.l, a0 */
    r->a[0] = 0x00612000u;
    /* 0x00252C move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x002532 jsr $1fc4.l */
    push_long(m, r, 0x00002538u);
    if (Kk_001FC4(m, r) != 0) return -1;
    /* 0x002538 lea.l $62a400.l, a0 */
    r->a[0] = 0x0062A400u;
    /* 0x00253E move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x002544 move.w #$3f, d0 */
    r->d[0] = set_word(r->d[0], 0x003Fu);
    /* 0x002548 jsr $1fc6.l */
    push_long(m, r, 0x0000254Eu);
    if (Kk_001FC6(m, r) != 0) return -1;
    /* 0x00254E lea.l $624400.l, a0 */
    r->a[0] = 0x00624400u;
    /* 0x002554 move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x00255A jsr $25ca(pc) */
    push_long(m, r, 0x0000255Eu);
    if (helper_0025CA(m, r) != 0) return -1;
    /* 0x00255E lea.l $628400.l, a0 */
    r->a[0] = 0x00628400u;
    /* 0x002564 adda.w -$7ef8(a5), a0 */
    r->a[0] = (uint32_t)((int32_t)r->a[0] + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    /* 0x002568 move.w #$80, d0 */
    r->d[0] = set_word(r->d[0], 0x0080u);
    /* 0x00256C move.l #$1c0, d1 */
    r->d[1] = 0x000001C0u;
    /* 0x002572 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x00262A helper: clear all BG layers */
static int helper_00262A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x00262A jsr $24d6(pc) */
    push_long(m, r, 0x0000262Eu);
    if (helper_0024D6(m, r) != 0) return -1;
    /* 0x00262E jsr $24fe(pc) */
    push_long(m, r, 0x00002632u);
    if (helper_0024FE(m, r) != 0) return -1;
    /* 0x002632 jsr $2526(pc) */
    push_long(m, r, 0x00002636u);
    if (helper_002526(m, r) != 0) return -1;
    /* 0x002636 jsr $2578(pc) */
    push_long(m, r, 0x0000263Au);
    if (Kk_002578(m, r) != 0) return -1;
    /* 0x00263A jsr $25da(pc) */
    push_long(m, r, 0x0000263Eu);
    if (Kk_0025DA(m, r) != 0) return -1;
    /* 0x00263E bra.b $265c ; 0x00265C rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_025B08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x025B08u: goto L_025B08;
    case 0x025CD8u: goto L_025CD8;
    default: return -1;
    }

L_025B08:
    /* 0x025B08 clr.w $13a6(a5) */
    wr16(m, a5 + 0x13A6u, 0u);
    /* 0x025B0C move.w #$20, $13be(a5) */
    wr16(m, a5 + 0x13BEu, 0x0020u);
    /* 0x025B12 move.w #$2, $13bc(a5) */
    wr16(m, a5 + 0x13BCu, 0x0002u);
    /* 0x025B18 move.w $13c2(a5), -$1e96(a5) */
    wr16(m, a5 - 0x1E96u, rd16(m, a5 + 0x13C2u));
    /* 0x025B1E lea.l $31cc(a5), a0 */
    r->a[0] = a5 + 0x31CCu;
    /* 0x025B22 lea.l $33cc(a5), a1 */
    r->a[1] = a5 + 0x33CCu;
    /* 0x025B26 clr.l $e0(a0) */
    wr32(m, r->a[0] + 0xE0u, 0u);
    /* 0x025B2A clr.l $e0(a1) */
    wr32(m, r->a[1] + 0xE0u, 0u);
    /* 0x025B2E clr.w $e6(a0) */
    wr16(m, r->a[0] + 0xE6u, 0u);
    /* 0x025B32 clr.w $e6(a1) */
    wr16(m, r->a[1] + 0xE6u, 0u);
    /* 0x025B36 sf.b $139a(a5) */
    wr8(m, a5 + 0x139Au, 0u);
    /* 0x025B3A clr.w $13a4(a5) */
    wr16(m, a5 + 0x13A4u, 0u);
    /* 0x025B3E lea.l $31cc(a5), a0 */
    r->a[0] = a5 + 0x31CCu;
    /* 0x025B42 lea.l $33cc(a5), a1 */
    r->a[1] = a5 + 0x33CCu;
    /* 0x025B46 clr.w $e4(a0) */
    wr16(m, r->a[0] + 0xE4u, 0u);
    /* 0x025B4A clr.w $e4(a1) */
    wr16(m, r->a[1] + 0xE4u, 0u);
    /* 0x025B4E move.w #$9, -(a7) */
    push_word(m, r, 0x0009u);
    /* 0x025B52 jsr $cba.w */
    push_long(m, r, 0x00025B56u);
    if (helper_000CBA(m, r) != 0) return -1;
    /* 0x025B56 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025B58 move.w #$5, -(a7) */
    push_word(m, r, 0x0005u);
    /* 0x025B5C jsr $cd2.w */
    push_long(m, r, 0x00025B60u);
    if (Kk_000CD2(m, r) != 0) return -1;
    /* 0x025B60 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025B62 jsr $262a.w */
    push_long(m, r, 0x00025B66u);
    if (helper_00262A(m, r) != 0) return -1;
    /* 0x025B66 jsr $268e.w */
    push_long(m, r, 0x00025B6Au);
    if (Kk_00268E(m, r) != 0) return -1;
    /* 0x025B6A jsr $3d2.w */
    push_long(m, r, 0x00025B6Eu);
    if (Kk_0003D2(m, r) != 0) return -1;
    /* 0x025B6E addq.w #$1, $13a4(a5) */
    wr16(m, a5 + 0x13A4u, (uint16_t)(rd16(m, a5 + 0x13A4u) + 1u));
    /* 0x025B72 clr.w $13a8(a5) */
    wr16(m, a5 + 0x13A8u, 0u);
    /* 0x025B76 sf.b $13a2(a5) */
    wr8(m, a5 + 0x13A2u, 0u);
    /* 0x025B7A sf.b -$7ea0(a5) */
    wr8(m, a5 - 0x7EA0u, 0u);
    /* 0x025B7E jsr $26ba.w */
    push_long(m, r, 0x00025B82u);
    if (Kk_0026BA(m, r) != 0) return -1;
    /* 0x025B82 move.l #$3d5e0, -(a7) */
    push_long(m, r, 0x0003D5E0u);
    /* 0x025B88 move.w #$3, -(a7) */
    push_word(m, r, 0x0003u);
    /* 0x025B8C jsr $cdc.w */
    push_long(m, r, 0x00025B90u);
    if (Kk_000CDC(m, r) != 0) return -1;
    /* 0x025B90 addq.l #$6, a7 */
    r->a[7] += 6u;
    /* 0x025B92 move.l #$3d45e, -(a7) */
    push_long(m, r, 0x0003D45Eu);
    /* 0x025B98 move.w #$3, -(a7) */
    push_word(m, r, 0x0003u);
    /* 0x025B9C jsr $cc4.w */
    push_long(m, r, 0x00025BA0u);
    if (Kk_000CC4(m, r) != 0) return -1;
    /* 0x025BA0 addq.l #$6, a7 */
    r->a[7] += 6u;
    /* 0x025BA2 move.w #$b, -(a7) */
    push_word(m, r, 0x000Bu);
    /* 0x025BA6 jsr $cba.w */
    push_long(m, r, 0x00025BAAu);
    if (helper_000CBA(m, r) != 0) return -1;
    /* 0x025BAA addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025BAC move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x025BB0 jsr $a86.w */
    push_long(m, r, 0x00025BB4u);
    r->pc = 0x000A86u;
    return 0;

L_025CD8:
    /* 0x025CD8 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CDA move.w #$3e, -(a7) */
    push_word(m, r, 0x003Eu);
    /* 0x025CDE jsr $c4c.w */
    push_long(m, r, 0x00025CE2u);
    if (Kk_000C4C(m, r) != 0) return -1;
    /* 0x025CE2 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CE4 move.w #$8, -(a7) */
    push_word(m, r, 0x0008u);
    /* 0x025CE8 jsr $c4c.w */
    push_long(m, r, 0x00025CECu);
    if (Kk_000C4C(m, r) != 0) return -1;
    /* 0x025CEC addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CEE move.w #$e, -(a7) */
    push_word(m, r, 0x000Eu);
    /* 0x025CF2 jsr $c4c.w */
    push_long(m, r, 0x00025CF6u);
    if (Kk_000C4C(m, r) != 0) return -1;
    /* 0x025CF6 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x025CF8 btst.b #$2, $3161(a5) ; 0x025CFE beq.b $25d0a */
    if ((rd8(m, a5 + 0x3161u) & 0x04u) != 0u) {
        /* 0x025D00 move.w #$65, -(a7) */
        push_word(m, r, 0x0065u);
        /* 0x025D04 jsr $cba.w */
        push_long(m, r, 0x00025D08u);
        if (helper_000CBA(m, r) != 0) return -1;
        /* 0x025D08 addq.l #$2, a7 */
        r->a[7] += 2u;
    }
    /* 0x025D0A move.w #$a, -(a7) */
    push_word(m, r, 0x000Au);
    /* 0x025D0E jsr $a86.w */
    push_long(m, r, 0x00025D12u);
    r->pc = 0x000A86u;
    return 0;
}
