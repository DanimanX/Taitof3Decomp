/* ROM 0x047B50: set up perspective/scale lookup tables at 0x628400/0x62A400 and queue initial DMA/copy jobs */
#include "kk_auto.h"

/* 0x002C92 helper for 0x002C68 */
static int Kk_002C92_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t ret = rd32(m, r->a[7]);
    uint16_t cnt;
    int zero;

    /* 0x002C92 move.l (a7)+, d1 */
    r->a[7] += 4u;
    r->d[1] = ret;
    /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    /* 0x002C98 move.l d1, -(a7) */
    push_long(m, r, r->d[1]);
    /* 0x002C9A lea.l -$28c(a5), a0 */
    r->a[0] = r->a[5] - 0x28Cu;
    /* 0x002C9E moveq #$f, d1 */
    r->d[1] = 0x0000000Fu;

    for (;;) {
        /* 0x002CA0 tst.l (a0) */
        zero = (rd32(m, r->a[0]) == 0u);
        /* 0x002CA2 beq.b $2cac */
        if (zero)
            break;
        /* 0x002CA4 lea.l $12(a0), a0 */
        r->a[0] += 0x12u;
        /* 0x002CA8 dbra d1, $2ca0 */
        cnt = (uint16_t)((int16_t)((uint16_t)r->d[1] - 1u));
        r->d[1] = (r->d[1] & 0xFFFF0000u) | cnt;
        if ((int16_t)cnt == -1)
            break;
    }

    /* 0x002CAC rts */
    r->a[7] += 4u;
    return zero;
}

/* 0x002CAE helper for 0x002C68 */
static void Kk_002CAE_helper(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;

    /* 0x002CAE addq.l #$4, a0 */
    r->a[0] += 4u;
    /* 0x002CB0 move.w -$16c(a5), d1 */
    d1w = rd16(m, r->a[5] - 0x16Cu);
    /* 0x002CB4 addq.w #$1, d1 */
    d1w = (uint16_t)(d1w + 1u);
    /* 0x002CB6 bne.b $2cba */
    if (d1w == 0u) {
        /* 0x002CB8 moveq #$1, d1 */
        r->d[1] = 1u;
        d1w = 1u;
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    }
    /* 0x002CBA move.w d1, -$16c(a5) */
    wr16(m, r->a[5] - 0x16Cu, d1w);
    /* 0x002CBE move.w d1, (a0) */
    wr16(m, r->a[0], d1w);
    /* 0x002CC0 rts */
    r->a[7] += 4u;
}

/* ROM 0x002C68: enqueue a word-copy job (handler 0x002DAA) in the 16-entry table at A5-0x28C */
static void Kk_002C68_helper(const f3mem_t *m, f3regs_t *r)
{
    /* 0x002C68 bsr.b $2c92 */
    push_long(m, r, 0x002C6Au);
    if (!Kk_002C92_helper(m, r)) {
        /* 0x002C6A bne.b $2c8c */
        /* 0x002C8C movem.l (a7)+, a0-a1 */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        /* 0x002C90 rts */
        r->a[7] += 4u;
        return;
    }
    /* 0x002C6C lea.l $2daa(pc), a1 */
    r->a[1] = 0x00002DAAu;
    /* 0x002C70 move.l d0, $6(a0) */
    wr32(m, r->a[0] + 6u, r->d[0]);
    /* 0x002C74 move.l (a7), $a(a0) */
    wr32(m, r->a[0] + 0xAu, rd32(m, r->a[7]));
    /* 0x002C78 move.l $4(a7), $e(a0) */
    wr32(m, r->a[0] + 0xEu, rd32(m, r->a[7] + 4u));
    /* 0x002C7E bsr.b $2cae */
    push_long(m, r, 0x002C80u);
    Kk_002CAE_helper(m, r);
    /* 0x002C80 move.l a1, -$4(a0) */
    wr32(m, r->a[0] - 4u, r->a[1]);
    /* 0x002C84 moveq #$0, d1 */
    r->d[1] = 0u;
    /* 0x002C86 addq.w #$4, a7 */
    r->a[7] += 4u;
    /* 0x002C88 movea.l (a7)+, a1 */
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x002C8A rts */
    r->a[7] += 4u;
}

int Kk_047B50(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w, d3w, d4w, d5w, d6w, d7w;
    int16_t s5, cnt;
    uint32_t ptr, q, rem;

    /* 0x047B50 move.l #$415254, $4(a2) */
    wr32(m, r->a[2] + 4u, 0x00415254u);
    /* 0x047B58 lea.l $628400.l, a0 */
    r->a[0] = 0x00628400u;
    /* 0x047B5E lea.l $62a400.l, a1 */
    r->a[1] = 0x0062A400u;
    /* 0x047B64 bra.b $47b8e */

    /* 0x047B8E move.w -$7ef8(a5), d0 */
    d0w = rd16(m, r->a[5] - 0x7EF8u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x047B92 adda.w d0, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)d0w;
    /* 0x047B94 adda.w d0, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)d0w;
    /* 0x047B96 move.l a0, $8(a2) */
    wr32(m, r->a[2] + 8u, r->a[0]);
    /* 0x047B9A move.l a1, $c(a2) */
    wr32(m, r->a[2] + 0xCu, r->a[1]);
    /* 0x047B9E move.w #$1e, -$4(a2) */
    wr16(m, r->a[2] - 4u, 0x001Eu);
    /* 0x047BA4 move.l #$47ca0, -$c(a2) */
    wr32(m, r->a[2] - 0xCu, 0x00047CA0u);
    /* 0x047BAC movea.l -$8(a2), a4 */
    r->a[4] = rd32(m, r->a[2] - 8u);
    /* 0x047BB0 move.l #$10000000, d2 */
    r->d[2] = 0x10000000u;
    /* 0x047BB6 move.w (a4)+, d4 */
    d4w = rd16(m, r->a[4]); r->a[4] += 2u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    /* 0x047BB8 move.w (a4)+, d5 */
    d5w = rd16(m, r->a[4]); r->a[4] += 2u;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    /* 0x047BBA moveq #$0, d7 */
    /* 0x047BBC move.w d4, d7 */
    /* 0x047BBE swap d7 */
    r->d[7] = ((uint32_t)d4w) << 16;
    /* 0x047BC0 subi.w #$80, d4 */
    d4w = (uint16_t)(d4w - 0x0080u);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    /* 0x047BC4 bmi.b $47bdc */
    if ((int16_t)d4w >= 0) {
        /* 0x047BC6 movea.l (a2), a0 */
        r->a[0] = rd32(m, r->a[2]);
        /* 0x047BC8 movea.l $4(a2), a1 */
        r->a[1] = rd32(m, r->a[2] + 4u);
        /* 0x047BCC lea.l $100(a0, d4.w * 2), a0 */
        r->a[0] += (uint32_t)((int32_t)(int16_t)d4w * 2 + 0x100);
        /* 0x047BD2 lea.l $100(a1, d4.w * 2), a1 */
        r->a[1] += (uint32_t)((int32_t)(int16_t)d4w * 2 + 0x100);
        /* 0x047BD8 moveq #$2, d6 */
        r->d[6] = 2u;
        /* 0x047BDA bra.b $47bf2 */
    } else {
        /* 0x047BDC movea.l (a2), a0 */
        r->a[0] = rd32(m, r->a[2]);
        /* 0x047BDE movea.l $4(a2), a1 */
        r->a[1] = rd32(m, r->a[2] + 4u);
        /* 0x047BE2 lea.l $fe(a0, d4.w * 2), a0 */
        r->a[0] += (uint32_t)((int32_t)(int16_t)d4w * 2 + 0xFE);
        /* 0x047BE8 lea.l $fe(a1, d4.w * 2), a1 */
        r->a[1] += (uint32_t)((int32_t)(int16_t)d4w * 2 + 0xFE);
        /* 0x047BEE moveq #$fe, d6 */
        r->d[6] = 0xFFFFFFFEu;
        /* 0x047BF0 neg.w d4 */
        d4w = (uint16_t)(0u - d4w);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    }

    for (;;) {
        /* 0x047BF2 ext.l d4 */
        r->d[4] = (uint32_t)(int32_t)(int16_t)r->d[4];
        /* 0x047BF4 add.w d5, d7 */
        d7w = (uint16_t)(r->d[7] + r->d[5]);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        /* 0x047BF6 subq.w #$1, d5 */
        d5w = (uint16_t)(r->d[5] - 1u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        /* 0x047BF8 move.l d2, d3 */
        r->d[3] = r->d[2];
        /* 0x047BFA divu.l d4, d3 */
        if (r->d[4] == 0u) return -1; /* a zero divide is an endless trap of the game */
        r->d[3] = r->d[3] / r->d[4];
        /* 0x047BFE move.l d3, d0 */
        /* 0x047C00 lsr.l #$1, d0 */
        r->d[0] = r->d[3] >> 1;
        /* 0x047C02 add.l d0, d2 */
        r->d[2] += r->d[0];

        do {
            /* 0x047C04 move.l #$10000000, d0 */
            r->d[0] = 0x10000000u;
            /* 0x047C0A swap d2 */
            r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);
            /* 0x047C0C divu.w d2, d0 */
            d2w = (uint16_t)r->d[2];
            if (d2w == 0u) return -1; /* a zero divide is an endless trap of the game */
            q = r->d[0] / d2w;
            rem = r->d[0] % d2w;
            if (q <= 0xFFFFu)                    /* on overflow d0 keeps its value */
                r->d[0] = (rem << 16) | q;
            d0w = (uint16_t)r->d[0];
            /* 0x047C0E swap d2 */
            r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);
            /* 0x047C10 neg.w d0 */
            d0w = (uint16_t)(0u - d0w);
            /* 0x047C12 move.b #$80, d0 */
            d0w = (uint16_t)((d0w & 0xFF00u) | 0x0080u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            /* 0x047C16 jsr (a6) */
            if (r->a[6] != 0x00047D2Cu) return -1; /* impossible, A6 holds only this routine here */
            push_long(m, r, 0x047C18u);
            if (Kk_047D2C(m, r) != 0) return -1;
            /* 0x047C18 lsl.l #$6, d1 */
            r->d[1] <<= 6;
            /* 0x047C1A swap d1 */
            r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
            /* 0x047C1C eori.w #$3f, d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | ((uint16_t)r->d[1] ^ 0x003Fu);
            /* 0x047C20 move.w d0, (a0) */
            wr16(m, r->a[0], (uint16_t)r->d[0]);
            /* 0x047C22 move.w d1, (a1) */
            wr16(m, r->a[1], (uint16_t)r->d[1]);
            /* 0x047C24 adda.w d6, a0 */
            r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[6];
            /* 0x047C26 adda.w d6, a1 */
            r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[6];
            /* 0x047C28 add.l d3, d2 */
            r->d[2] += r->d[3];
            /* 0x047C2A addq.w #$1, d4 */
            d4w = (uint16_t)(r->d[4] + 1u);
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
            /* 0x047C2C dbra d5, $47c04 */
            cnt = (int16_t)((uint16_t)r->d[5] - 1u);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)cnt;
        } while (cnt != -1);

        /* 0x047C30 move.l d3, d0 */
        /* 0x047C32 lsr.l #$1, d0 */
        r->d[0] = r->d[3] >> 1;
        /* 0x047C34 sub.l d0, d2 */
        r->d[2] -= r->d[0];
        /* 0x047C36 move.w (a4)+, d5 */
        d5w = rd16(m, r->a[4]); r->a[4] += 2u;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        s5 = (int16_t)d5w;
        /* 0x047C38 ble.b $47c6c */
        if (s5 <= 0)
            break;

        /* 0x047C3A add.w d5, d7 */
        d7w = (uint16_t)(r->d[7] + d5w);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        /* 0x047C3C subq.w #$1, d5 */
        d5w = (uint16_t)(d5w - 1u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        /* 0x047C3E move.l #$10000000, d0 */
        r->d[0] = 0x10000000u;
        /* 0x047C44 swap d2 */
        r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);
        /* 0x047C46 divu.w d2, d0 */
        d2w = (uint16_t)r->d[2];
        if (d2w == 0u) return -1; /* a zero divide is an endless trap of the game */
        q = r->d[0] / d2w;
        rem = r->d[0] % d2w;
        if (q <= 0xFFFFu)                    /* on overflow d0 keeps its value */
            r->d[0] = (rem << 16) | q;
        d0w = (uint16_t)r->d[0];
        /* 0x047C48 swap d2 */
        r->d[2] = (r->d[2] >> 16) | (r->d[2] << 16);
        /* 0x047C4A neg.w d0 */
        d0w = (uint16_t)(0u - d0w);
        /* 0x047C4C move.b #$80, d0 */
        d0w = (uint16_t)((d0w & 0xFF00u) | 0x0080u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        /* 0x047C50 jsr (a6) */
        if (r->a[6] != 0x00047D2Cu) return -1; /* impossible, A6 holds only this routine here */
        push_long(m, r, 0x047C52u);
        if (Kk_047D2C(m, r) != 0) return -1;
        /* 0x047C52 lsl.l #$6, d1 */
        r->d[1] <<= 6;
        /* 0x047C54 swap d1 */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);
        /* 0x047C56 eori.w #$3f, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | ((uint16_t)r->d[1] ^ 0x003Fu);

        do {
            /* 0x047C5A move.w d0, (a0) */
            wr16(m, r->a[0], (uint16_t)r->d[0]);
            /* 0x047C5C move.w d1, (a1) */
            wr16(m, r->a[1], (uint16_t)r->d[1]);
            /* 0x047C5E adda.w d6, a0 */
            r->a[0] += (uint32_t)(int32_t)(int16_t)r->d[6];
            /* 0x047C60 adda.w d6, a1 */
            r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[6];
            /* 0x047C62 addq.w #$1, d4 */
            d4w = (uint16_t)(r->d[4] + 1u);
            r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
            /* 0x047C64 dbra d5, $47c5a */
            cnt = (int16_t)((uint16_t)r->d[5] - 1u);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)cnt;
        } while (cnt != -1);

        /* 0x047C68 move.w (a4)+, d5 */
        d5w = rd16(m, r->a[4]); r->a[4] += 2u;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        /* 0x047C6A bgt.b $47bf2 */
        if ((int16_t)d5w <= 0)
            break;
    }

    /* 0x047C6C move.w d7, d3 */
    d3w = (uint16_t)r->d[7];
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    /* 0x047C6E swap d7 */
    r->d[7] = (r->d[7] >> 16) | (r->d[7] << 16);
    /* 0x047C70 move.w d7, d2 */
    d2w = (uint16_t)r->d[7];
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    /* 0x047C72 tst.w d6 */
    /* 0x047C74 bpl.b $47c78 */
    if ((int16_t)r->d[6] < 0) {
        /* 0x047C76 neg.w d3 */
        d3w = (uint16_t)(0u - d3w);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    }
    /* 0x047C78 add.w d2, d3 */
    d3w = (uint16_t)(d3w + d2w);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    /* 0x047C7A cmp.w d2, d3 */
    /* 0x047C7C bcc.b $47c80 */
    if (d3w < d2w) {
        /* 0x047C7E exg.l d2, d3 */
        uint32_t tmp = r->d[2];
        r->d[2] = r->d[3];
        r->d[3] = tmp;
        d2w = (uint16_t)r->d[2];
        d3w = (uint16_t)r->d[3];
    }
    /* 0x047C80 move.w d2, $16(a2) */
    wr16(m, r->a[2] + 0x16u, d2w);
    /* 0x047C84 move.w d3, $18(a2) */
    wr16(m, r->a[2] + 0x18u, d3w);
    /* 0x047C88 move.w ([$10, a2]), d0 */
    ptr = rd32(m, r->a[2] + 0x10u);
    d0w = rd16(m, ptr);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x047C8E move.w d0, $14(a2) */
    wr16(m, r->a[2] + 0x14u, d0w);
    /* 0x047C92 move.w d2, d6 */
    d6w = d2w;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    /* 0x047C94 move.w d3, d7 */
    d7w = d3w;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x047C96 sub.w d0, d6 */
    d6w = (uint16_t)(d6w - d0w);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    /* 0x047C98 sub.w d0, d7 */
    d7w = (uint16_t)(d7w - d0w);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    /* 0x047C9A move.w d6, d4 */
    d4w = d6w;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    /* 0x047C9C move.w d7, d5 */
    d5w = d7w;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    /* 0x047C9E bra.b $47cc0 */

    /* the signed branches below test N^V (compare the operands), not the sign of the result */
    /* 0x047CC0 sub.w d6, d4 */
    d4w = (uint16_t)(d4w - d6w);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    /* 0x047CC2 bge.b $47cc8 */
    if ((int16_t)(d4w + d6w) < (int16_t)d6w) {
        /* 0x047CC4 add.w d4, d2 */
        d2w = (uint16_t)(d2w + d4w);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        /* 0x047CC6 add.w d4, d6 */
        d6w = (uint16_t)(d6w + d4w);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    }
    /* 0x047CC8 sub.w d7, d5 */
    d5w = (uint16_t)(d5w - d7w);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    /* 0x047CCA ble.b $47cd0 */
    if ((int16_t)(d5w + d7w) > (int16_t)d7w) {
        /* 0x047CCC add.w d5, d3 */
        d3w = (uint16_t)(d3w + d5w);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        /* 0x047CCE add.w d5, d7 */
        d7w = (uint16_t)(d7w + d5w);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    }
    /* 0x047CD0 move.w d6, d4 */
    d4w = d6w;
    /* 0x047CD2 subi.w #$10, d4 */
    d4w = (uint16_t)(d4w - 0x0010u);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    /* 0x047CD6 bge.b $47cdc */
    if ((int16_t)d6w < 0x0010) {
        /* 0x047CD8 sub.w d4, d2 */
        d2w = (uint16_t)(d2w - d4w);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        /* 0x047CDA sub.w d4, d6 */
        d6w = (uint16_t)(d6w - d4w);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    }
    /* 0x047CDC move.w d7, d5 */
    d5w = d7w;
    /* 0x047CDE subi.w #$f0, d5 */
    d5w = (uint16_t)(d5w - 0x00F0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    /* 0x047CE2 ble.b $47ce8 */
    if ((int16_t)d7w > 0x00F0) {
        /* 0x047CE4 sub.w d5, d3 */
        d3w = (uint16_t)(d3w - d5w);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        /* 0x047CE6 sub.w d5, d7 */
        d7w = (uint16_t)(d7w - d5w);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    }
    /* 0x047CE8 sub.w d2, d3 */
    d3w = (uint16_t)(d3w - d2w);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    /* 0x047CEA ble.b $47d2a */
    if ((int16_t)(d3w + d2w) <= (int16_t)d2w) {
        /* 0x047D2A rts */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x047CEC move.w d6, $1a(a2) */
    wr16(m, r->a[2] + 0x1Au, d6w);
    /* 0x047CF0 move.w d7, $1c(a2) */
    wr16(m, r->a[2] + 0x1Cu, d7w);
    /* 0x047CF4 subq.w #$1, d3 */
    d3w = (uint16_t)(d3w - 1u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    /* 0x047CF6 moveq #$1, d0 */
    /* 0x047CF8 swap d0 */
    /* 0x047CFA move.w d3, d0 */
    r->d[0] = 0x00010000u | d3w;
    /* 0x047CFC movea.l (a2), a0 */
    r->a[0] = rd32(m, r->a[2]);
    /* 0x047CFE movea.l $8(a2), a1 */
    r->a[1] = rd32(m, r->a[2] + 8u);
    /* 0x047D02 lea.l (a0, d2.w * 2), a0 */
    r->a[0] += (uint32_t)((int32_t)(int16_t)d2w * 2);
    /* 0x047D06 lea.l -$20(a1, d6.w * 2), a1  (ext 0x62e0: d6.w, scale 2, disp -0x20) */
    r->a[1] += (uint32_t)((int32_t)(int16_t)d6w * 2 - 0x20);
    /* 0x047D0A jsr $2c68.w */
    push_long(m, r, 0x047D0Eu);
    Kk_002C68_helper(m, r);
    /* 0x047D0E moveq #$1, d0 */
    /* 0x047D10 swap d0 */
    /* 0x047D12 move.w d3, d0 */
    r->d[0] = 0x00010000u | d3w;
    /* 0x047D14 movea.l $4(a2), a0 */
    r->a[0] = rd32(m, r->a[2] + 4u);
    /* 0x047D18 movea.l $c(a2), a1 */
    r->a[1] = rd32(m, r->a[2] + 0xCu);
    /* 0x047D1C lea.l (a0, d2.w * 2), a0 */
    r->a[0] += (uint32_t)((int32_t)(int16_t)d2w * 2);
    /* 0x047D20 lea.l -$20(a1, d6.w * 2), a1  (ext 0x62e0: d6.w, scale 2, disp -0x20) */
    r->a[1] += (uint32_t)((int32_t)(int16_t)d6w * 2 - 0x20);
    /* 0x047D24 jsr $2c68.w */
    push_long(m, r, 0x047D28u);
    Kk_002C68_helper(m, r);
    /* 0x047D28 rts */
    r->a[7] += 4u;
    return 0;
}
