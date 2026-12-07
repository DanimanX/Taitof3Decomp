/* ROM 0x1741D6: stage-end screen setup (a task entry, so it never rts: the
 * prologue falls through into the 0x174238 per-frame loop through
 * `bra.w 0x1742B8`). It wipes every playfield/text/char block with the 0x006D96
 * chain, sets A2 = 0x0069F4 (the text writer) and A3 = 0x61C000 (text RAM),
 * then writes the four end-of-stage strings from ROM with 0x0069F4:
 *   5, 0x61C0A4, 0x174809 | 8, 0x61C41C, 0x174A5D |
 *   5, 0x61CC94, 0x1749B2 | 5, 0x61CD94, 0x1749C8.
 * The capture is an ABORT pair (F3_EXIT=1742B8), so the translation stops at the
 * `bra.w` and leaves A7 16 below the entry (the opening movem). */
#include "ea_auto.h"

/* 0x0006F3A: write D0 into 0xE8 words at A1, then skip 0x30 bytes. */
static uint32_t sub_6F3A(const f3mem_t *m, uint32_t a1, uint16_t w)
{
    int i;

    for (i = 0; i <= 0xE7; i++) {                    /* 0x006F3A..0x006F40 dbra */
        wr16(m, a1, w);
        a1 += 2u;
    }
    return a1 + 0x30u;                               /* 0x006F44 lea $30(a1),a1 */
}

/* 0x0006C0E: clear the 0x61C000 text block (0x800 longs) and the four text
 * scroll words at A5-0x7EF2/0x7EEE/0x7ECA/0x7EC6. D0/D1/A0 are saved. */
static void sub_6C0E(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x0061C000u;                       /* 0x006C12 */
    int i;

    for (i = 0; i <= 0x7FF; i++) {                   /* 0x006C18 move.w #$7ff,d0 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    wr16(m, a5 - 0x7EF2u, 0u);                       /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, 0u);                       /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, 0u);                       /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, 0u);                       /* 0x006C30 */
}

/* 0x0006C66: clear 0x610000 (0x800 longs) and 0x62A000 (0x100 words), then
 * the scroll words A5-0x7F12/0x7F0E/0x7EEA/0x7EE6. */
static void sub_6C66(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x00610000u;                       /* 0x006C6A */
    int i;

    for (i = 0; i <= 0x7FF; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A000u;                                /* 0x006C7C */
    for (i = 0; i <= 0xFF; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F12u, 0u);                       /* 0x006C8C */
    wr16(m, a5 - 0x7F0Eu, 0u);                       /* 0x006C90 */
    wr16(m, a5 - 0x7EEAu, 0u);                       /* 0x006C94 */
    wr16(m, a5 - 0x7EE6u, 0u);                       /* 0x006C98 */
}

/* 0x0006CA2: clear 0x612000 (0x800 longs) and 0x62A200 (0x100 words), then
 * the scroll words A5-0x7F0A/0x7F06/0x7EE2/0x7EDE. */
static void sub_6CA2(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x00612000u;                       /* 0x006CA6 */
    int i;

    for (i = 0; i <= 0x7FF; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A200u;                                /* 0x006CB8 */
    for (i = 0; i <= 0xFF; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F0Au, 0u);                       /* 0x006CC8 */
    wr16(m, a5 - 0x7F06u, 0u);                       /* 0x006CCC */
    wr16(m, a5 - 0x7EE2u, 0u);                       /* 0x006CD0 */
    wr16(m, a5 - 0x7EDEu, 0u);                       /* 0x006CD4 */
}

/* 0x0006CDE: clear 0x614000 (0x800 longs) and 0x62A400 (0x100 words), fill
 * 0x628400 with 0x80 words and 0x624400 with zeros (0x100 words), then the
 * scroll words A5-0x7F02/0x7EFE/0x7EDA/0x7ED6. */
static void sub_6CDE(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x00614000u;                       /* 0x006CE2 */
    uint32_t a1;
    int i;

    for (i = 0; i <= 0x7FF; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A400u;                                /* 0x006CF4 */
    for (i = 0; i <= 0xFF; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x00628400u;                                /* 0x006D04 */
    a1 = 0x00624400u;                                /* 0x006D0A */
    for (i = 0; i <= 0xFF; i++) {                    /* 0x006D10 move.w #$ff,d0 */
        wr16(m, a0, 0x0080u);                        /* 0x006D1C */
        a0 += 2u;
        wr16(m, a1, 0u);                             /* 0x006D1E */
        a1 += 2u;
    }
    wr16(m, a5 - 0x7F02u, 0u);                       /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, 0u);                       /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, 0u);                       /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, 0u);                       /* 0x006D30 */
}

/* 0x0006D3A: same shape for 0x616000 / 0x62A600 / 0x628600 / 0x624600 and the
 * scroll words A5-0x7EFA/0x7EF6/0x7ED2/0x7ECE. */
static void sub_6D3A(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x00616000u;                       /* 0x006D3E */
    uint32_t a1;
    int i;

    for (i = 0; i <= 0x7FF; i++) {
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x0062A600u;                                /* 0x006D50 */
    for (i = 0; i <= 0xFF; i++) {
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x00628600u;                                /* 0x006D60 */
    a1 = 0x00624600u;                                /* 0x006D66 */
    for (i = 0; i <= 0xFF; i++) {
        wr16(m, a0, 0x0080u);                        /* 0x006D78 */
        a0 += 2u;
        wr16(m, a1, 0u);                             /* 0x006D7A */
        a1 += 2u;
    }
    wr16(m, a5 - 0x7EFAu, 0u);                       /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, 0u);                       /* 0x006D84 */
    wr16(m, a5 - 0x7ED2u, 0u);                       /* 0x006D88 */
    wr16(m, a5 - 0x7ECEu, 0u);                       /* 0x006D8C */
}

/* 0x0006EAE: lay out the 32 playfield rows of the end-of-stage screen from the
 * ROM word table at 0x6F4A (4 words per block, 8 blocks, 0xE8 words each at
 * 0x624000+A5-0x7EC0, 0x200-byte row pitch) and fill the 8 line blocks at
 * 0x620000 with 0x100F+0x400*k, then set 0x626000 (or 0x6261FE) to 0x800. */
static void sub_6EAE(const f3mem_t *m, uint32_t a5)
{
    uint32_t a0 = 0x00006F4Au;                       /* 0x006EB2 lea $6f4a(pc) */
    uint32_t a1 = 0x00624000u;                       /* 0x006EB6 */
    uint32_t d0;
    uint16_t fill;
    int blk, row, i;

    d0 = (rd8(m, a5 - 0x7EC2u) == 0u) ? 0x30u : 0u;  /* 0x006EC0..0x006EC6 */
    a1 += d0;                                        /* 0x006EC8 adda.l d0,a1 */
    wr16(m, a5 - 0x7EC0u, (uint16_t)d0);             /* 0x006ECA */

    for (blk = 0; blk <= 7; blk++) {                 /* 0x006EBC moveq #$7,d3 */
        for (row = 0; row < 4; row++) {              /* 0x006ECE..0x006EDC */
            uint16_t w = rd16(m, a0);

            a0 += 2u;
            a1 = sub_6F3A(m, a1, w);
        }
        a1 += 0x800u;                                /* 0x006EDE lea $800(a1) */
    }

    /* 0x006EE6..0x006F08: (0x624000 >> 12) << 10 + 0xF, masked to 15 bits */
    a1 = 0x00620000u;
    d0 = 0x00624000u;
    d0 >>= 8;
    d0 >>= 4;
    d0 <<= 8;
    d0 <<= 2;
    d0 = (d0 + 0x0Fu) & 0x7FFFu;                     /* 0x006EFC/0x006F00 */
    for (blk = 0; blk <= 7; blk++) {                 /* 0x006EEC moveq #$7,d3 */
        fill = (uint16_t)d0;
        for (i = 0; i <= 0xFF; i++) {                /* 0x006F04 move.w #$ff,d1 */
            wr16(m, a1, fill);
            a1 += 2u;
        }
        d0 = (uint16_t)(d0 + 0x0400u);               /* 0x006F10 addi.w #$400,d0 */
    }

    if (rd16(m, a5 - 0x7EC2u) == 0u)
        wr16(m, 0x00626000u, 0x0800u);               /* 0x006F20 */
    else
        wr16(m, 0x006261FEu, 0x0800u);               /* 0x006F2C */
}

/* 0x0006D96: the six block wipes that clear the stage screen. */
static void sub_6D96(const f3mem_t *m, uint32_t a5)
{
    sub_6C0E(m, a5);                                 /* 0x006D96 */
    sub_6C66(m, a5);                                 /* 0x006D9A */
    sub_6CA2(m, a5);                                 /* 0x006D9E */
    sub_6CDE(m, a5);                                 /* 0x006DA2 */
    sub_6D3A(m, a5);                                 /* 0x006DA6 */
    sub_6EAE(m, a5);                                 /* 0x006DAA */
}

/* 0x0069F4, written here instead of calling Ea_0069F4: that verified draft
 * ends its `unlk a6` with `r->a[7] = rd32(m, a6)`, which stores the RETURN
 * ADDRESS into A7 instead of the frame top (the checker's ALLREGS does not
 * compare A7, so its own capture never caught it), and a corrupted A7 breaks
 * the argument chaining of the four calls below. Text writer: copy the
 * zero-terminated string at src to dst, prefixing every byte with the fill byte
 * (0x69F4 doubles D7 first), and leave D0 = the first free dst address. */
static void sub_69F4(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst,
                     uint16_t fill)
{
    uint32_t a0 = src, a1 = dst;
    uint8_t f = (uint8_t)(fill << 1);                /* 0x006A08 add.w d7,d7 */

    for (;;) {
        uint8_t c = rd8(m, a0);                      /* 0x006A0A move.b (a0)+,d0 */
        a0 += 1u;
        if (c == 0u)                                 /* 0x006A0C beq.b $6a14 */
            break;
        wr8(m, a1, f);                               /* 0x006A0E move.b d7,(a1)+ */
        a1 += 1u;
        wr8(m, a1, c);                               /* 0x006A10 move.b d0,(a1)+ */
        a1 += 1u;
    }
    r->d[0] = a1;                                    /* 0x006A14 move.l a1,d0 */
}

int Ea_1741D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3];
    uint32_t a2, a3;

    /* 0x1741D6 movem.l d2-d3/a2-a3,-(a7) (never popped: the routine is a task
     * body and this capture stops at the bra.w below) */
    r->a[7] = sp - 16u;
    wr32(m, sp - 16u, d2);
    wr32(m, sp - 12u, d3);
    wr32(m, sp - 8u, r->a[2]);
    wr32(m, sp - 4u, r->a[3]);

    a2 = 0x000069F4u;                                /* 0x1741DA movea.l #$69f4,a2 */
    a3 = 0x0061C000u;                                /* 0x1741E0 movea.l #$61c000,a3 */
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[2] = 0u;                                    /* 0x1741E6 moveq #$0,d2 */
    r->d[3] = 0u;                                    /* 0x1741E8 moveq #$0,d3 */

    sub_6D96(m, a5);                                 /* 0x1741EA jsr $6d96.l */

    /* 0x1741F0..0x17422E: push (fill, dst, src), jsr (a2) = 0x0069F4, four
     * times; the ten argument bytes of each call stay on the stack until the
     * lea.l $28(a7),a7 below. */
    sub_69F4(m, r, 0x00174809u, a3 + 0x0A4u, 0x0005u);   /* 0x1741F0..0x1741FE */
    sub_69F4(m, r, 0x00174A5Du, a3 + 0x041Cu, 0x0008u);  /* 0x174200..0x17420E */
    sub_69F4(m, r, 0x001749B2u, a3 + 0x0C94u, 0x0005u);  /* 0x174210..0x17421E */
    sub_69F4(m, r, 0x001749C8u, a3 + 0x0D94u, 0x0005u);  /* 0x174220..0x17422E */

    r->a[7] = sp - 16u;                              /* 0x174230 lea.l $28(a7),a7 drops the 4 x 10 argument bytes */
    r->pc = 0x00174234u;                             /* the host goes on at the bra.w */
    /* 0x174234 bra.w $1742B8: beyond this PC is the 0x174238 per-frame loop,
     * which this ABORT capture does not cover. */
    return 0;
}
