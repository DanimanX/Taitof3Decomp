/* ROM 0x17063E: the entry block of a test-mode screen (caller 0x0A3EC2). It
 * clears the layers through 0x006D96, decodes the two "recently used" records
 * at 0x4077BE / 0x40809A into their MRU list at A5+0x4E3A (0x171058 returns the
 * 1-based slot it landed in, 0 when the list does not move), stores the two slot
 * numbers in A5+0x4E30 / A5+0x4E38, advances / wraps the cursor and, when the
 * sum of the two slots is non-zero, enters the screen's draw loop at 0x170696
 * (a 1379-pass loop that ends with trap #5 and returns through 0x170AB8).
 *
 *   17063E  jsr 0x006D96
 *   170644  A0 = 0x4077BE ; jsr 0x171058 ; word A5+0x4E30 = D1.w
 *   170654  A0 = 0x40809A ; jsr 0x171058 ; word A5+0x4E38 = D1.w
 *   170664  if D1.w == 0 -> 0x17068A
 *   170668  if word A5+0x4E30 == 0 -> 0x17068A
 *   170670  if D1.w > word A5+0x4E30 -> 0x17068A
 *   170678  word A5+0x4E30 += 1 ; if > 10 -> 0
 *   17068A  D0.w = A5+0x4E30 + A5+0x4E38 ; if 0 -> 0x170AB8 (tail, not translated)
 *   170696  the screen setup and draw loop
 *
 * The captured pairs stop at 0x170696, so the draw loop is out of scope; the
 * 0x170AB8 tail (two 0x170E3A list fixes plus the 1128-byte screen drawer
 * 0x16FEE8) is reported as undecompiled. */
#include "ea_auto.h"

/* 0x006F3A: fill 0xE8 words of D0 at (A1)+, then skip 0x30 bytes. */
static void h_6f3a(const f3mem_t *m, uint16_t d0, uint32_t *a1)
{
    uint16_t d1 = 0x00E7u;

    do {
        wr16(m, *a1, d0);
        *a1 += 2u;
        d1 = (uint16_t)(d1 - 1u);
    } while (d1 != 0xFFFFu);
    *a1 += 0x30u;
}

/* 0x006C0E: clear the 0x61C000 text layer (0x800 longs) and 5 A5 counters. */
static void h_6c0e(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x0061C000u;
    uint16_t d0 = 0x07FFu;

    do {
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7EF2u, 0u);
    wr16(m, a5 - 0x7EEEu, 0u);
    wr32(m, a5 - 0x7ECAu, 0u);
    wr16(m, a5 - 0x7EC6u, 0u);
}

/* 0x006C66: clear the 0x610000 layer and the 0x62A000 row. */
static void h_6c66(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x00610000u;
    uint16_t d0;

    d0 = 0x07FFu;
    do {
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A000u;
    d0 = 0x00FFu;
    do {
        wr16(m, a0, 0u);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7F12u, 0u);
    wr16(m, a5 - 0x7F0Eu, 0u);
    wr16(m, a5 - 0x7EEAu, 0u);
    wr16(m, a5 - 0x7EE6u, 0u);
}

/* 0x006CA2: clear the 0x612000 layer and the 0x62A200 row. */
static void h_6ca2(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x00612000u;
    uint16_t d0;

    d0 = 0x07FFu;
    do {
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A200u;
    d0 = 0x00FFu;
    do {
        wr16(m, a0, 0u);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7F0Au, 0u);
    wr16(m, a5 - 0x7F06u, 0u);
    wr16(m, a5 - 0x7EE2u, 0u);
    wr16(m, a5 - 0x7EDEu, 0u);
}

/* 0x006CDE: clear 0x614000 + 0x62A400, 0x628400 = 0x80, 0x624400 = 0. */
static void h_6cde(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0, a1;
    uint16_t d0;

    a0 = 0x00614000u;
    d0 = 0x07FFu;
    do {
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A400u;
    d0 = 0x00FFu;
    do {
        wr16(m, a0, 0u);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x00628400u;
    a1 = 0x00624400u;
    d0 = 0x00FFu;
    do {
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0u);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7F02u, 0u);
    wr16(m, a5 - 0x7EFEu, 0u);
    wr16(m, a5 - 0x7EDAu, 0u);
    wr16(m, a5 - 0x7ED6u, 0u);
}

/* 0x006D3A: the same for 0x616000 + 0x62A600 and 0x628600 / 0x624600. */
static void h_6d3a(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0, a1;
    uint16_t d0;

    a0 = 0x00616000u;
    d0 = 0x07FFu;
    do {
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x0062A600u;
    d0 = 0x00FFu;
    do {
        wr16(m, a0, 0u);
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    a0 = 0x00628600u;
    a1 = 0x00624600u;
    d0 = 0x00FFu;
    do {
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0u);
        a1 += 2u;
        d0 = (uint16_t)(d0 - 1u);
    } while (d0 != 0xFFFFu);
    wr16(m, a5 - 0x7EFAu, 0u);
    wr16(m, a5 - 0x7EF6u, 0u);
    wr16(m, a5 - 0x7ED2u, 0u);
    wr16(m, a5 - 0x7ECEu, 0u);
}

/* 0x006EAE: fill the eight 0x624000 column bands from the 0x006F4A table,
 * then the eight 0x620000 row groups, then set the 0x626000 scroller word. */
static void h_6eae(const f3mem_t *m, uint32_t a5, uint32_t d2in)
{
    uint32_t a0 = 0x00006F4Au, a1;
    uint32_t d0, d2 = d2in;
    uint16_t d3;

    a1 = 0x00624000u;
    d3 = 7u;
    d0 = 0u;
    if (rd8(m, a5 - 0x7EC2u) == 0u)
        d0 = 0x00000030u;
    a1 += d0;
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);
    do {
        unsigned k;

        for (k = 0; k < 4u; k++) {
            d0 = rd16(m, a0);
            a0 += 2u;
            h_6f3a(m, (uint16_t)d0, &a1);
        }
        a1 += 0x800u;
        d3 = (uint16_t)(d3 - 1u);
    } while (d3 != 0xFFFFu);

    a1 = 0x00620000u;
    d3 = 7u;
    d0 = 0x00624000u;
    d0 >>= 8;
    d0 >>= 4;
    d0 <<= 8;
    d0 <<= 2;
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x000Fu);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 & 0x7FFFu);
    do {
        uint16_t d1 = 0x00FFu;

        do {
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
            d1 = (uint16_t)(d1 - 1u);
        } while (d1 != 0xFFFFu);
        d2 = (d2 >> 4) | (d2 << 28);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x0400u);
        d3 = (uint16_t)(d3 - 1u);
    } while (d3 != 0xFFFFu);

    if (rd16(m, a5 - 0x7EC2u) != 0u)
        wr16(m, 0x006261FEu, 0x0800u);
    else
        wr16(m, 0x00626000u, 0x0800u);
}

/* 0x006D96: the six layer clears. */
static void h_6d96(const f3mem_t *m, uint32_t a5)
{
    h_6c0e(m, a5);
    h_6c66(m, a5);
    h_6ca2(m, a5);
    h_6cde(m, a5);
    h_6d3a(m, a5);
    h_6eae(m, a5, 0x00171CA0u);                    /* D2 at the call site */
}

/* 0x171058: insert the record timestamped (A0)+0x5E into the 11-slot MRU list
 * at A5+0x4E3A (12 bytes per slot, descending), shifting the older slots down.
 * D1 = the 1-based slot used, 0 when the timestamp is not newer than the list. */
static uint32_t h_171058(const f3mem_t *m, uint32_t a5, uint32_t a0,
                         uint32_t *a1out, uint32_t *a2out)
{
    uint32_t d0 = rd32(m, a0 + 0x5Eu);             /* 0x171058 move.l $5e(a0),d0 */
    uint32_t a1 = a5 + 0x4E3Au;                    /* 0x17105C lea.l $4e3a(a5),a1 */
    uint32_t a2;
    uint16_t d1 = 1u;                              /* 0x171060 moveq #$1,d1 */

    for (;;) {
        if ((int32_t)d0 > (int32_t)rd32(m, a1))    /* 0x171062 cmp.l (a1),d0 ; bgt */
            break;
        d1 = (uint16_t)(d1 + 1u);                  /* 0x171068 */
        a1 += 0x0Cu;                               /* 0x17106A lea.l $c(a1),a1 */
        if ((int16_t)d1 > 0x0A) {                  /* 0x17106E cmpi.w #$a,d1 ; ble */
            d1 = 0u;                               /* 0x171074 clr.w d1 */
            *a1out = a1;
            return d1;                             /* 0x171076 bra -> rts */
        }
    }

    /* 0x17107A..0x1710AA: shift the slots from 0x40CEA6 down to the found one */
    a2 = 0x0040CEA6u;
    for (;;) {
        if (a2 == 0x0040CE3Au)                     /* 0x171080 cmpa.l #$40ce3a,a2 */
            break;
        if (a2 == a1)                              /* 0x17108A cmpa.l a1,a2 */
            break;
        wr32(m, a2 + 0u, rd32(m, a2 - 0x0Cu));     /* 0x171090 */
        wr16(m, a2 + 4u, rd16(m, a2 - 0x08u));     /* 0x171094 */
        wr16(m, a2 + 6u, rd16(m, a2 - 0x06u));     /* 0x17109A */
        wr32(m, a2 + 8u, rd32(m, a2 - 0x04u));     /* 0x1710A0 */
        a2 -= 0x0Cu;                               /* 0x1710A6 lea.l -$c(a2),a2 */
    }
    *a2out = a2;
    wr32(m, a1 + 0u, d0);                          /* 0x1710AC move.l d0,(a1) */
    wr16(m, a1 + 4u, rd16(m, a5 - 0x6104u));       /* 0x1710AE */
    wr16(m, a1 + 6u, rd16(m, a0 + 0x06u));         /* 0x1710B4 move.w $6(a0),$6(a1) */
    wr32(m, a1 + 8u, 0u);                          /* 0x1710BA move.l #0,$8(a1) */
    *a1out = a1;
    return d1;                                     /* 0x1710C2 rts */
}

int Ea_17063E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1, a1 = r->a[1];
    uint16_t w;

    push_long(m, r, 0x00170644u);                  /* 0x17063E jsr $6d96.l */
    h_6d96(m, a5);
    r->a[7] += 4u;                                 /* 0x006DAE rts */

    /* 0x170644..0x170650 */
    r->a[0] = 0x004077BEu;                         /* 0x170644 lea.l $4077be.l,a0 */
    d1 = h_171058(m, a5, r->a[0], &a1, &r->a[2]);            /* 0x17064A jsr $171058(pc) */
    r->d[1] = d1;
    r->d[0] = rd32(m, r->a[0] + 0x5Eu);            /* D0 = the timestamp, left by 0x171058 */
    r->a[1] = a1;
    wr16(m, a5 + 0x4E30u, (uint16_t)d1);           /* 0x170650 move.w d1,$4e30(a5) */

    /* 0x170654..0x170660 */
    r->a[0] = 0x0040809Au;                         /* 0x170654 lea.l $40809a.l,a0 */
    d1 = h_171058(m, a5, r->a[0], &a1, &r->a[2]);            /* 0x17065A jsr $171058(pc) */
    r->d[1] = d1;
    r->d[0] = rd32(m, r->a[0] + 0x5Eu);
    r->a[1] = a1;
    wr16(m, a5 + 0x4E38u, (uint16_t)d1);           /* 0x170660 move.w d1,$4e38(a5) */

    if ((uint16_t)d1 != 0u) {                      /* 0x170664 beq.w $17068a */
        if (rd16(m, a5 + 0x4E30u) != 0u) {         /* 0x170668 tst.w ; beq */
            if ((int16_t)d1 <= (int16_t)rd16(m, a5 + 0x4E30u)) { /* 0x170670 bgt */
                w = (uint16_t)(rd16(m, a5 + 0x4E30u) + 1u);      /* 0x170678 addq.w */
                wr16(m, a5 + 0x4E30u, w);
                if ((int16_t)w > 0x0A)         /* 0x17067C cmpi.w #$a ; ble */
                    wr16(m, a5 + 0x4E30u, 0u); /* 0x170686 clr.w */
            }
        }
    }

    /* 0x17068A move.w $4e30(a5),d0 ; 0x17068E add.w $4e38(a5),d0 ; beq $170ab8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)(rd16(m, a5 + 0x4E30u) + rd16(m, a5 + 0x4E38u));
    if ((uint16_t)r->d[0] != 0u) {
        /* 0x170696: the screen setup, the 1379-pass draw loop and the
         * 0x170AB8 tail are not translated. */
        r->pc = 0x00170696u;
        return 0;
    }
    return -1;
}
