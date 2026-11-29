/* ROM 0x006D96: reset the two playfield layers (and their row/scroll
 * tables) with six device-clear calls in ROM order. Every callee saves and
 * restores the registers it uses, so this routine changes memory only.
 *
 *   006D96  jsr $6c0e.w   (already translated: Ea_006C0E)
 *   006D9A  jsr $6c66.w   (already translated: Ea_006C66)
 *   006D9E  jsr $6ca2.w   (already translated: Ea_006CA2)
 *   006DA2  jsr $6cde.w   layer 0x614000 (static helper below)
 *   006DA6  jsr $6d3a.w   layer 0x616000 (static helper below)
 *   006DAA  jsr $6eae.w   (already translated: Ea_006EAE)
 *   006DAE  rts
 *
 * 0x006CDE / 0x006D3A are mirror halves: movem.l (mask 0xE0C0) saves
 * D0-D2/A0-A1, then 0x800 longword clears, a 0x100-word clear, 0x100 words
 * of 0x80 plus 0x100 zero words, and four 16-bit A5 fields
 * (disps 0x80FE/0x8102/0x8126/0x812A and 0x8106/0x810A/0x812E/0x8132).
 * Each dbra targets its store instruction, so it runs count+1 times. */
#include "ea_auto.h"

/* 0x006CDE: clear the 0x614000 layer and its row/scroll tables. */
static void s_006CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint32_t i;

    r->a[7] = sp - 20u;                            /* 0x006CDE movem.l d0-d2/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);                /* d0 lands at the lowest address */
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00614000u;                              /* 0x006CE2 lea.l $614000.l,a0 */
    for (i = 0; i < 0x800u; i++) {                 /* 0x006CEE move.l d1,(a0)+ ; dbra d0 */
        wr32(m, a0, 0u);                           /* 0x006CEC moveq #0,d1 (d0=0x7FF) */
        a0 += 4u;
    }

    a0 = 0x0062A400u;                              /* 0x006CF4 lea.l $62A400.l,a0 */
    for (i = 0; i < 0x100u; i++) {                 /* 0x006CFE move.w d1,(a0)+ ; dbra d0 */
        wr16(m, a0, 0u);                           /* d1 still 0, d0=0xFF */
        a0 += 2u;
    }

    a0 = 0x00628400u;                              /* 0x006D04 lea.l $628400.l,a0 */
    a1 = 0x00624400u;                              /* 0x006D0A lea.l $624400.l,a1 */
    for (i = 0; i < 0x100u; i++) {                 /* 0x006D1C/0x006D1E ; dbra d0 (d0=0xFF) */
        wr16(m, a0, 0x0080u);                      /* 0x006D14 move.w #$80,d1 */
        a0 += 2u;
        wr16(m, a1, 0u);                           /* 0x006D18 move.w #0,d2 */
        a1 += 2u;
    }

    wr16(m, a5 - 0x7F02u, 0u);                     /* 0x006D24 3b42 80fe move.w d2,-$7f02(a5) */
    wr16(m, a5 - 0x7EFEu, 0u);                     /* 0x006D28 3b42 8102 */
    wr16(m, a5 - 0x7EDAu, 0u);                     /* 0x006D2C 3b42 8126 */
    wr16(m, a5 - 0x7ED6u, 0u);                     /* 0x006D30 3b42 812a */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x006D34 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x006D38 rts pops the return address */
}

/* 0x006D3A: clear the 0x616000 layer and its row/scroll tables. */
static void s_006D3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint32_t i;

    r->a[7] = sp - 20u;                            /* 0x006D3A movem.l d0-d2/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);

    a0 = 0x00616000u;                              /* 0x006D3E lea.l $616000.l,a0 */
    for (i = 0; i < 0x800u; i++) {                 /* 0x006D4A move.l d1,(a0)+ ; dbra d0 */
        wr32(m, a0, 0u);                           /* 0x006D48 moveq #0,d1 (d0=0x7FF) */
        a0 += 4u;
    }

    a0 = 0x0062A600u;                              /* 0x006D50 lea.l $62A600.l,a0 */
    for (i = 0; i < 0x100u; i++) {                 /* 0x006D5A move.w d1,(a0)+ ; dbra d0 */
        wr16(m, a0, 0u);                           /* d1 still 0, d0=0xFF */
        a0 += 2u;
    }

    a0 = 0x00628600u;                              /* 0x006D60 lea.l $628600.l,a0 */
    a1 = 0x00624600u;                              /* 0x006D66 lea.l $624600.l,a1 */
    for (i = 0; i < 0x100u; i++) {                 /* 0x006D78/0x006D7A ; dbra d0 (d0=0xFF) */
        wr16(m, a0, 0x0080u);                      /* 0x006D70 move.w #$80,d1 */
        a0 += 2u;
        wr16(m, a1, 0u);                           /* 0x006D74 move.w #0,d2 */
        a1 += 2u;
    }

    wr16(m, a5 - 0x7EFAu, 0u);                     /* 0x006D80 3b42 8106 move.w d2,-$7efa(a5) */
    wr16(m, a5 - 0x7EF6u, 0u);                     /* 0x006D84 3b42 810a */
    wr16(m, a5 - 0x7ED2u, 0u);                     /* 0x006D88 3b42 812e */
    wr16(m, a5 - 0x7ECEu, 0u);                     /* 0x006D8C 3b42 8132 */

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x006D90 movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x006D94 rts pops the return address */
}

int Ea_006D96(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x006D9Au);                    /* 0x006D96 jsr $6c0e.w */
    Ea_006C0E(m, r);                               /* returns to 0x006D9A */

    push_long(m, r, 0x006D9Eu);                    /* 0x006D9A jsr $6c66.w */
    Ea_006C66(m, r);                               /* returns to 0x006D9E */

    push_long(m, r, 0x006DA2u);                    /* 0x006D9E jsr $6ca2.w */
    Ea_006CA2(m, r);                               /* returns to 0x006DA2 */

    push_long(m, r, 0x006DA6u);                    /* 0x006DA2 jsr $6cde.w */
    s_006CDE(m, r);                                /* returns to 0x006DA6 */

    push_long(m, r, 0x006DAAu);                    /* 0x006DA6 jsr $6d3a.w */
    s_006D3A(m, r);                                /* returns to 0x006DAA */

    push_long(m, r, 0x006DAEu);                    /* 0x006DAA jsr $6eae.w */
    Ea_006EAE(m, r);                               /* returns to 0x006DAE */

    r->a[7] += 4u;                                 /* 0x006DAE rts */
    return 0;
}
