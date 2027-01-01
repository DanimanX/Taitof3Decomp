/* ROM 0x006EB4: KEY/switch selector submenu task (table 0x006C34) yielding via trap #$5. */
#include "pb_auto.h"

/* helper 0x006D22: draw cursor glyph at ROM 0x6168 into text VRAM 0x61C000 using coords at *(A5-0x562) + (0, D0.w). */
static int sub_006D22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d1_w, d2_w;
    int32_t offset;

    r->a[7] = sp - 16u;                                 /* 0x006D22 movem.l d0-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    a0 = rd32(m, a5 - 0x0562u);                         /* 0x006D26 movea.l -$562(a5), a0 */
    d1_w = rd16(m, a0);                                 /* 0x006D2A move.w (a0)+, d1 */
    a0 += 2u;
    d2_w = rd16(m, a0);                                 /* 0x006D2C move.w (a0)+, d2 */
    a0 += 2u;
    d1_w = (uint16_t)(d1_w + 1u);                       /* 0x006D2E addq.w #$1, d1 */
    d2_w = (uint16_t)(d2_w + 1u);                       /* 0x006D30 addq.w #$1, d2 */
    d2_w = (uint16_t)(d2_w + (uint16_t)r->d[0]);        /* 0x006D32 add.w d0, d2 */

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1_w);
    r->d[2] = set_word(r->d[2], d2_w);

    r->a[7] -= 8u;                                      /* 0x006D34 movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    push_word(m, r, 0x0005u);                           /* 0x006D38 move.w #$5, -(a7) */
    d2_w = (uint16_t)(d2_w << 7);                       /* 0x006D3C lsl.w #$7, d2 */
    d1_w = (uint16_t)(d1_w + d1_w);                     /* 0x006D3E add.w d1, d1 */
    d1_w = (uint16_t)(d1_w + d2_w);                     /* 0x006D40 add.w d2, d1 */
    offset = (int32_t)(int16_t)d1_w;                    /* 0x006D42 ext.l d1 */
    r->d[1] = (uint32_t)offset + 0x0061C000u;           /* 0x006D44 addi.l #$61c000, d1 */
    r->d[2] = set_word(r->d[2], d2_w);
    push_long(m, r, r->d[1]);                           /* 0x006D4A move.l d1, -(a7) */
    push_long(m, r, 0x00006168u);                       /* 0x006D4C move.l #$6168, -(a7) */
    push_long(m, r, 0x00006D58u);                       /* 0x006D52 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                     /* 0x006D58 lea.l $a(a7), a7 */

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x006D5C movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x006D60 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                  /* 0x006D64 rts */
    return 0;
}

int Pb_006EB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a4;
    uint16_t d0w, d1w, d2w;
    int rc;

    switch (r->pc) {
    case 0x00006EB4u: goto L_006EB4;
    case 0x00006EBAu: goto L_006EBA;
    default: return -1;
    }

L_006EB4:
    wr16(m, a5 - 0x04B0u, 0u);                          /* 0x006EB4 clr.w -$4b0(a5) */
    r->pc = 0x00006EB8u;                                /* 0x006EB8 trap #$5 */
    return 0;

L_006EBA:
    a0 = rd32(m, a5 - 0x0562u);                         /* 0x006EBA movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                                /* 0x006EBE move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                           /* 0x006EC0 move.w #$6, -(a7) */
    push_word(m, r, 0x0007u);                           /* 0x006EC4 move.w #$7, -(a7) */
    push_word(m, r, 0x000Fu);                           /* 0x006EC8 move.w #$f, -(a7) */
    push_long(m, r, 0x00006ED2u);                       /* 0x006ECC jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                     /* 0x006ED2 lea.l $a(a7), a7 */

    a0 = r->a[0];
    d1w = rd16(m, a0);                                  /* 0x006ED6 move.w (a0)+, d1 */
    d2w = rd16(m, a0 + 2u);                             /* 0x006ED8 move.w (a0)+, d2 */
    a0 += 4u;
    r->a[0] = a0;
    d1w = (uint16_t)(d1w + 2u);                         /* 0x006EDA addq.w #$2, d1 */
    d2w = (uint16_t)(d2w + 1u);                         /* 0x006EDC addq.w #$1, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x00006EE2u);                       /* 0x006EDE bsr.w $6f8a */
    if ((rc = Pb_006F8A(m, r)) < 0) return rc;

    d0w = rd16(m, a5 - 0x04B0u);                        /* 0x006EE2 move.w -$4b0(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00006EEAu);                       /* 0x006EE6 bsr.w $6cee */
    if ((rc = Pb_006CEE(m, r)) < 0) return rc;
    d0w = (uint16_t)r->d[0];

    if ((int16_t)d0w < 0) {                             /* 0x006EEA..0x006EEE cmpi.w #$0, d0 ; bge.w $6efa */
        d0w = (uint16_t)(d0w + 4u);                     /* 0x006EF2 addq.w #$4, d0 */
        d0w = (uint16_t)(d0w - 0u);                     /* 0x006EF4 subi.w #$0, d0 */
        d0w = (uint16_t)(d0w + 1u);                     /* 0x006EF8 addq.w #$1, d0 */
    }
    if ((int16_t)d0w > 4) {                             /* 0x006EFA..0x006EFE cmpi.w #$4, d0 ; ble.w $6f0a */
        d0w = (uint16_t)(d0w - 4u);                     /* 0x006F02 subq.w #$4, d0 */
        d0w = (uint16_t)(d0w + 0u);                     /* 0x006F04 addi.w #$0, d0 */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x006F08 subq.w #$1, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x04B0u, d0w);                         /* 0x006F0A move.w d0, -$4b0(a5) */

    push_long(m, r, 0x00006F12u);                       /* 0x006F0E bsr.w $6d22 */
    if ((rc = sub_006D22(m, r)) < 0) return rc;

    d1w = (uint16_t)(r->d[1] - 1u);                     /* 0x006F12 subq.w #$1, d1 */
    d2w = (uint16_t)(r->d[2] + (uint16_t)r->d[0]);      /* 0x006F14 add.w d0, d2 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    a0 = r->a[0];
    wr16(m, a0, d1w);                                   /* 0x006F16 move.w d1, (a0)+ */
    a0 += 2u;
    wr16(m, a0, d2w);                                   /* 0x006F18 move.w d2, (a0)+ */
    a0 += 2u;
    r->a[0] = a0;

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) != 0u) {         /* 0x006F1A..0x006F20 btst.b #$5, -$6ab(a5) ; bne.w $6f46 */
        goto L_006F46;
    }
    if ((rd8(m, a5 - 0x06ABu) & 0x10u) == 0u) {         /* 0x006F24..0x006F2A btst.b #$4, -$6ab(a5) ; beq.b $6eb8 */
        r->pc = 0x00006EB8u;                            /* 0x006EB8 trap #$5 */
        return 0;
    }

    a0 = 0x00006C34u;                                   /* 0x006F2C lea.l $6c34(pc), a0 */
    d0w = rd16(m, a5 - 0x04B0u);                        /* 0x006F30 move.w -$4b0(a5), d0 */
    r->d[0] = (uint32_t)d0w * 0x000Cu;                  /* 0x006F34 mulu.w #$c, d0 */
    a0 += (uint32_t)(int32_t)(int16_t)r->d[0];          /* 0x006F38 adda.w d0, a0 */
    r->a[0] = a0;
    a4 = rd32(m, a5 - 0x04B4u);                         /* 0x006F3A movea.l -$4b4(a5), a4 */
    r->a[4] = a4;
    wr8(m, a4 + 6u, rd8(m, a0));                        /* 0x006F3E move.b (a0), $6(a4) */
    wr32(m, a4, rd32(m, a0 + 4u));                      /* 0x006F42 move.l $4(a0), (a4) */

L_006F46:
    a0 = rd32(m, a5 - 0x0562u);                         /* 0x006F46 movea.l -$562(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                                /* 0x006F4A move.l a0, -(a7) */
    push_word(m, r, 0x0007u);                           /* 0x006F4C move.w #$7, -(a7) */
    push_word(m, r, 0x000Fu);                           /* 0x006F50 move.w #$f, -(a7) */
    push_long(m, r, 0x00006F5Au);                       /* 0x006F54 jsr $604a.l */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                      /* 0x006F5A lea.l $8(a7), a7 */
    r->pc = 0x00006F5Eu;                                /* 0x006F5E trap #$5 */
    return 0;
}
