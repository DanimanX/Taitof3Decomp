/* ROM 0x06D618: second arming entry of the mid-boss "core" brain.
 * Sets $4=0x06D63C, $90=0x06DD3E, $6A=2, runs the 0x04B736 script dispatcher;
 * if step 1 ($142==1) is requested, switches to the second phase at 0x06D658
 * ($4=0x06D680, $14C=A0, $70=0x06D6B8, $6C=0) with a timed $6C/$6A reload
 * from $70; otherwise runs 0x04B8B2, copies $158 into $38, runs 0x06DD0C, and
 * tail-jumps to 0x06D71C. */
#include "gl_auto.h"

/* divs.w: 32-bit dividend in Dn, 16-bit divisor; quotient -> low word,
 * remainder -> high word, Dn unchanged on overflow. */
static uint32_t s_divs_w(uint32_t dv, int16_t div)
{
    int32_t num = (int32_t)dv, q;

    if (div == 0)
        return dv;
    q = num / div;
    if (q < -32768 || q > 32767)
        return dv;
    return ((uint32_t)(num % div) << 16) | (uint32_t)(q & 0xFFFF);
}

/* ROM 0x02A0F0/0x02A104/0x02A118/0x02A12C: divide the (D0,D1) pair by the
 * camera scale word at DIV, subtract the camera base long at SUB from D1, and
 * pick the shade byte of the 0x2EE74 table indexed by the scale word into D4. */
static void s_divshade(const f3mem_t *m, f3regs_t *r, uint32_t div_addr, uint32_t sub_addr)
{
    int16_t div;

    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, div_addr); /* move.w (a5-d16),d2 */
    div = (int16_t)(r->d[2] & 0xFFFFu);
    r->d[0] = s_divs_w(r->d[0], div);              /* divs.w d2,d0 */
    r->d[1] = r->d[1] - rd32(m, sub_addr);         /* sub.l (a5-d16),d1 */
    r->d[1] = s_divs_w(r->d[1], div);              /* divs.w d2,d1 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)div); /* move.b (tbl,d2.w),d4 */
}

/* ROM 0x0308A4: stamp the layer flag byte every 0x1C0 bytes of A1 */
static void s0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0;
    uint16_t d2 = (uint16_t)r->d[2];

    do {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)  /* 0x0308A6 btst.l d1,d0 */
            wr8(m, a1, 0xFFu);                     /* 0x0308AA st.b (a1) */
        a1 += 0x01C0u;                             /* 0x0308AC lea.l $1c0(a1),a1 */
        d1 = (uint16_t)(d1 + 1u);                  /* 0x0308B0 addq.w #$1,d1 */
    } while (d1 < d2);                             /* 0x0308B2 cmp.w d2,d1 ; bcs */
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x0308B6 rts */
}

/* ROM 0x030880: release the object's two collision-layer masks */
static void s030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x003Cu;
    uint8_t  d0;

    r->a[0] = a0;                                  /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 0x00000008u;                         /* 0x030884 moveq #$8,d2 */
    d0 = rd8(m, a0);                               /* 0x030886 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                                /* 0x030888 beq.b $30892 */
        r->a[1] = 0x0040C64Au;                     /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                /* 0x03088E bsr 0x308A4 */
        s0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);                          /* 0x030892 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                                /* 0x030896 beq.b $308A0 */
        r->a[1] = 0x0040D44Au;                     /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                /* 0x03089C bsr 0x308A4 */
        s0308A4(m, r);
    }
    wr32(m, a0, 0u);                               /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                 /* 0x0308A2 rts */
}

/* ROM 0x04B736: fetch the next word of the script at A4+0x14C, store it in
 * A4+0x142 and run the command through the 4-entry table at 0x04B746. */
static int s04B736(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t cmd;

L04B736:
    a0 = rd32(m, a4 + 0x014Cu);                    /* 0x04B736 movea.l $14c(a4),a0 */
    cmd = rd16(m, a0);                             /* 0x04B73A move.w (a0)+,d0 */
    a0 += 2u;
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | cmd;
    wr16(m, a4 + 0x0142u, cmd);                    /* 0x04B73C move.w d0,$142(a4) */
    switch (cmd) {                                 /* 0x04B740 jmp ([$4b746,pc,d0.w*4]) */
    case 0u:
        return Gl_04B766(m, r);                    /* 0x04B766 */
    case 1u:
        r->a[7] += 4u;                             /* 0x04B764 rts */
        return 0;
    case 2u:
        push_long(m, r, 0x04B760u);                /* 0x04B75A jsr 0x30880 */
        s030880(m, r);
        wr16(m, a4, 0u);                           /* 0x04B760 clr.w (a4) */
        r->a[7] += 4u;                             /* 0x04B762 addq.w #$4,a7 */
        r->a[7] += 4u;                             /* 0x04B764 rts */
        return 0;
    case 3u:
        a0 = rd32(m, a0);                          /* 0x04B756 movea.l (a0),a0 */
        goto L04B736;
    default:
        return -1;
    }
}

/* 0x06D71C: per-frame dispatch on A4+0x68, then the body at 0x06D78C. */
static int s06D71C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx;

    r->d[0] = rd32(m, a4 + 0x0008u);               /* 0x06D71C move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x0014u) + 0x00000800u; /* 0x06D720 addi.l #$800,d1 */
    idx = rd16(m, a4 + 0x0068u);                   /* 0x06D72A move.w $68(a4),d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | idx;
    switch (idx) {                                 /* 0x06D72E jmp ([$6d734,pc,d2.w*4]) */
    case 0u:                                       /* 0x06D74C jsr 0x2A0F0 */
        s_divshade(m, r, 0x403904u, 0x403900u);
        return Gl_06D786(m, r);
    case 1u:                                       /* 0x06D754 jsr 0x2A104 */
        s_divshade(m, r, 0x403B04u, 0x403B00u);
        return Gl_06D786(m, r);
    case 2u:                                       /* 0x06D75C jsr 0x2A118 */
        s_divshade(m, r, 0x403D04u, 0x403D00u);
        return Gl_06D786(m, r);
    case 3u:                                       /* 0x06D764 jsr 0x2A12C */
        s_divshade(m, r, 0x403F04u, 0x403F00u);
        return Gl_06D786(m, r);
    case 4u:                                       /* 0x06D76C */
    case 5u:
        return Gl_06D76C(m, r);
    default:
        return -1;
    }
}

int Gl_06D618(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0004u, 0x0006D63Cu);            /* 0x06D618 move.l #$6d63c,$4(a4) */
    wr32(m, a4 + 0x0090u, 0x0006DD3Eu);            /* 0x06D620 move.l #$6dd3e,$90(a4) */
    wr16(m, a4 + 0x006Au, 0x0002u);                /* 0x06D628 move.w #$2,$6a(a4) */

    for (;;) {
        push_long(m, r, 0x06D634u);                /* 0x06D62E jsr 0x4B736 */
        if (s04B736(m, r) < 0)
            return -1;
        if (rd16(m, a4 + 0x0142u) == 0x0001u)      /* 0x06D634 cmpi.w #$1,$142(a4) ; beq */
            goto L06D658;
        if (rd16(m, a4 + 0x0140u) == 0u)           /* 0x06D63C tst.w $140(a4) ; beq */
            continue;
        break;
    }

    push_long(m, r, 0x06D648u);                    /* 0x06D642 jsr 0x4B8B2 */
    if (Gl_04B8B2(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0158u); /* 0x06D648 */
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);        /* 0x06D64C move.b d0,$38(a4) */

    push_long(m, r, 0x06D654u);                    /* 0x06D650 jsr 0x6DD0C */
    if (Gl_06DD0C(m, r) < 0)
        return -1;
    return s06D71C(m, r);                          /* 0x06D654 bra.w $6d71c */

L06D658:
    wr32(m, a4 + 0x0004u, 0x0006D680u);            /* 0x06D658 move.l #$6d680,$4(a4) */
    wr32(m, a4 + 0x014Cu, r->a[0]);                /* 0x06D660 move.l a0,$14c(a4) */
    wr32(m, a4 + 0x0070u, 0x0006D6B8u);            /* 0x06D664 move.l #$6d6b8,$70(a4) */
    wr16(m, a4 + 0x006Cu, 0u);                     /* 0x06D66C clr.w $6c(a4) */

    for (;;) {
        push_long(m, r, 0x06D676u);                /* 0x06D670 jsr 0x4B736 */
        if (s04B736(m, r) < 0)
            return -1;
        if (rd16(m, a4 + 0x0142u) == 0x0001u)      /* 0x06D676 cmpi.w #$1,$142(a4) ; beq */
            return s06D71C(m, r);
        if (rd16(m, a4 + 0x0140u) == 0u)           /* 0x06D680 tst.w $140(a4) ; beq */
            continue;
        break;
    }

    push_long(m, r, 0x06D68Cu);                    /* 0x06D686 jsr 0x4B8B2 */
    if (Gl_04B8B2(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0158u); /* 0x06D68C */
    wr8(m, a4 + 0x0038u, (uint8_t)r->d[0]);        /* 0x06D690 move.b d0,$38(a4) */

    if (rd16(m, a4 + 0x006Au) != 0u) {             /* 0x06D694 tst.w $6a(a4) ; beq */
        uint16_t c = (uint16_t)(rd16(m, a4 + 0x006Cu) - 1u); /* 0x06D69A subq.w #$1,$6c(a4) */
        wr16(m, a4 + 0x006Cu, c);
        if ((int16_t)c < 0) {                      /* 0x06D69E bpl.b $6d6b0 */
            uint32_t a0 = rd32(m, a4 + 0x0070u);   /* 0x06D6A0 movea.l $70(a4),a0 */
            wr16(m, a4 + 0x006Cu, rd16(m, a0));    /* 0x06D6A4 move.w (a0)+,$6c(a4) */
            a0 += 2u;
            wr16(m, a4 + 0x006Au, rd16(m, a0));    /* 0x06D6A8 move.w (a0)+,$6a(a4) */
            a0 += 2u;
            r->a[0] = a0;
            wr32(m, a4 + 0x0070u, a0);             /* 0x06D6AC move.l a0,$70(a4) */
        }
    }

    push_long(m, r, 0x06D6B4u);                    /* 0x06D6B0 jsr 0x6DD0C */
    if (Gl_06DD0C(m, r) < 0)
        return -1;
    return s06D71C(m, r);                          /* 0x06D6B4 bra.w $6d71c */
}
