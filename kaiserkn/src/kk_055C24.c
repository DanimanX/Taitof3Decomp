/* ROM 0x055C24: stage/title screen transition task (handles side A/B scroll-in, background load, and yield loops) */
#include "kk_auto.h"

/* 0x0024FE helper (used by 0x05EDCE when entry word == 1) */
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
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Fu;
    /* 0x002520 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x05EDCE helper: load BG layer graphics from table at 0x05E70E + (d0.w << 4) */
static int helper_05EDCE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, type, arg_w, off_w;
    uint32_t src_addr;
    int16_t d1hi;

    /* 0x05EDCE movem.l d0-d1/a0, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x05EDD2 move.l d0, d1 */
    r->d[1] = r->d[0];
    /* 0x05EDD4 lsl.w #$4, d0 */
    d0w = (uint16_t)((r->d[0] & 0xFFFFu) << 4);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x05EDD6 lea.l (0x05E70E, d0.w), a0 (PC full: base=0x05EDD8-0x06CA=0x05E70E + (int16_t)d0.w) */
    r->a[0] = (uint32_t)((int32_t)0x0005E70Eu + (int16_t)d0w);
    /* 0x05EDDC..0x05EDF4 dispatch on (a0) */
    type = rd16(m, r->a[0]);
    if (type == 0u) {
        /* 0x05EE08 (no capture reaches it yet, not counted) */
        return -1;
    } else if (type == 1u) {
        /* 0x05EE18 lea.l $611000.l, a1 */
        r->a[1] = 0x00611000u;
        /* 0x05EE1E lea.l $24fe.l, a2 */
        r->a[2] = 0x000024FEu;
    } else if (type == 2u) {
        /* 0x05EE28 (no capture reaches it yet, not counted) */
        return -1;
    } else {
        /* 0x05EDF8 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x05EE34 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    /* 0x05EE36 tst.w d1 ; 0x05EE38 bmi.w $5ee46 */
    d1hi = (int16_t)(r->d[1] & 0xFFFFu);
    if (d1hi >= 0) {
        /* 0x05EE3C movem.l a0-a1, -(a7) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->a[0]);
        /* 0x05EE40 jsr (a2) */
        push_long(m, r, 0x0005EE42u);
        if (r->a[2] == 0x000024FEu) {
            if (helper_0024FE(m, r) != 0) return -1;
        } else {
            return -1;
        }
        /* 0x05EE42 movem.l (a7)+, a0-a1 */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    /* 0x05EE46 move.w $2(a0), d0 */
    arg_w = rd16(m, r->a[0] + 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | arg_w;
    /* 0x05EE4A move.w d0, -(a7) */
    push_word(m, r, arg_w);
    /* 0x05EE4C moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x05EE4E move.w $4(a0), d0 */
    off_w = rd16(m, r->a[0] + 4u);
    r->d[0] = off_w;
    /* 0x05EE52 adda.w d0, a1 */
    r->a[1] = (uint32_t)((int32_t)r->a[1] + (int16_t)off_w);
    /* 0x05EE54 move.l a1, -(a7) */
    push_long(m, r, r->a[1]);
    /* 0x05EE56 move.l $6(a0), d0 */
    src_addr = rd32(m, r->a[0] + 6u);
    r->d[0] = src_addr;
    /* 0x05EE5A move.l d0, -(a7) */
    push_long(m, r, src_addr);
    /* 0x05EE5C tst.l $a(a0) ; 0x05EE60 bmi.w $5ee74 */
    if ((int32_t)rd32(m, r->a[0] + 10u) >= 0) {
        /* 0x05EE64 jsr $3fbe.l */
        push_long(m, r, 0x0005EE6Au);
        if (Kk_003FBE(m, r) != 0) return -1;
    } else {
        /* 0x05EE74 jsr $3f94.l */
        push_long(m, r, 0x0005EE7Au);
        if (Kk_003F94(m, r) != 0) return -1;
    }
    /* 0x05EE6A/0x05EE7A lea.l $a(a7), a7 */
    r->a[7] += 10u;
    /* 0x05EE6E/0x05EE7E movem.l (a7)+, d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x05EE72/0x05EE82 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_055C24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x055C24u: goto L_055C24;
    case 0x055E1Au: goto L_055E1A;
    case 0x055E5Cu: goto L_055E5C;
    case 0x055E7Eu: goto L_055E7E;
    case 0x055ED0u: goto L_055ED0;
    default: return -1;
    }

L_055C24:
    /* 0x055C24 movem.l (a7)+, d0 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x055C28 clr.b $635e(a5) */
    wr8(m, a5 + 0x635Eu, 0u);
    /* 0x055C2C tst.b d0 ; 0x055C2E beq.w $55c80 */
    if ((r->d[0] & 0xFFu) == 0u) {
        /* 0x055C80 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x055C32 bra.w $55e4c */
    /* 0x055E4C move.l #$fee00000, -$7ed4(a5) */
    wr32(m, a5 - 0x7ED4u, 0xFEE00000u);
    /* 0x055E54 move.w #$8, -(a7) */
    push_word(m, r, 0x0008u);
    /* 0x055E58 jsr $a86.w */
    push_long(m, r, 0x00055E5Cu);
    r->pc = 0x000A86u;
    return 0;

L_055E1A:
    /* 0x055E1A addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x055E1C cmpi.w #$ff70, -$7ed4(a5) ; 0x055E22 ble.w $55e12 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) <= (int16_t)0xFF70u) {
        /* 0x055E12 move.w #$1, -(a7) */
        push_word(m, r, 0x0001u);
        /* 0x055E16 jsr $a86.w */
        push_long(m, r, 0x00055E1Au);
        r->pc = 0x000A86u;
        return 0;
    }
    /* 0x055E26 (no capture reaches it yet, not counted) */
    return -1;

L_055E5C:
    /* 0x055E5C addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x055E5E lea.l $31cc(a5), a3 */
    r->a[3] = a5 + 0x31CCu;
    /* 0x055E62 move.w $56(a3), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[3] + 0x56u);
    /* 0x055E66 addi.w #$4e, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] + 0x4Eu) & 0xFFFFu);
    /* 0x055E6A jsr $5edce.l */
    push_long(m, r, 0x00055E70u);
    if (helper_05EDCE(m, r) != 0) return -1;
    /* 0x055E70 jsr $54d40.l */
    push_long(m, r, 0x00055E76u);
    if (Kk_054D40(m, r) != 0) return -1;
    /* 0x055E76 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x055E7A jsr $a86.w */
    push_long(m, r, 0x00055E7Eu);
    r->pc = 0x000A86u;
    return 0;

L_055E7E:
    /* 0x055E7E addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x055E80 move.l #$2610000, $6328(a5) */
    wr32(m, a5 + 0x6328u, 0x02610000u);
    /* 0x055E88 move.l #$55e12, -(a7) */
    push_long(m, r, 0x00055E12u);
    /* 0x055E8E move.w #$3, -(a7) */
    push_word(m, r, 0x0003u);
    /* 0x055E92 jsr $cdc.w */
    push_long(m, r, 0x00055E96u);
    if (Kk_000CDC(m, r) != 0) return -1;
    /* 0x055E96 addq.l #$6, a7 */
    r->a[7] += 6u;
    /* 0x055E98 jsr $55c36(pc) */
    push_long(m, r, 0x00055E9Cu);
    if (Kk_055C36(m, r) != 0) return -1;
    /* 0x055E9C moveq #$0, d5 */
    r->d[5] = 0u;
    /* 0x055E9E move.l #$e800, d4 */
    r->d[4] = 0x0000E800u;
    goto L_055EA4;

L_055EA4:
    /* 0x055EA4 move.w #$0, d3 */
    r->d[3] = r->d[3] & 0xFFFF0000u;
    /* 0x055EA8 tst.w -$1e96(a5) ; 0x055EAC beq.b $55eb2 */
    if (rd16(m, a5 - 0x1E96u) != 0u) {
        /* 0x055EAE move.w #$1, d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0001u;
    }
    for (;;) {
        /* 0x055EB2 add.l d4, d5 */
        r->d[5] += r->d[4];
        /* 0x055EB4 add.l d5, -$7ed4(a5) */
        wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + r->d[5]);
        /* 0x055EB8 subi.l #$800, d4 ; 0x055EBE beq.b $55eda */
        r->d[4] -= 0x00000800u;
        if (r->d[4] == 0u) {
            /* 0x055EDA (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x055EC0 dbra d3, $55eb2 */
        {
            uint16_t d3w = (uint16_t)(r->d[3] & 0xFFFFu);
            d3w = (uint16_t)(d3w - 1u);
            r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
            if (d3w == 0xFFFFu) break;
        }
    }
    /* 0x055EC4 jsr $54f28(pc) */
    push_long(m, r, 0x00055EC8u);
    if (Kk_054F28(m, r) != 0) return -1;
    /* 0x055EC8 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x055ECC jsr $a86.w */
    push_long(m, r, 0x00055ED0u);
    r->pc = 0x000A86u;
    return 0;

L_055ED0:
    /* 0x055ED0 addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x055ED2 btst.b #$1, $6316(a5) ; 0x055ED8 beq.b $55ea4 */
    if ((rd8(m, a5 + 0x6316u) & 0x02u) == 0u) goto L_055EA4;
    /* 0x055EDA (no capture reaches it yet, not counted) */
    return -1;
}
