/* ROM 0x098A3A: fade in the screen palettes via 0x08ABB4 and 0x099136 and advance the state pointer to 0x098A58. */
#include "pb_auto.h"

/* ROM 0x002FF4: C-callable wrapper for Pb_002F00 fading from black (0x0031FA) to target palette arg0. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;
    uint16_t d0w;
    int rc;

    wr32(m, a6_frame, r->a[6]);                 /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                          /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);           /* 0x002FFC movea.l $8(a6), a1 */
    d0w = rd16(m, a6_frame + 0x0Cu);            /* 0x003000 move.w $c(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                      /* 0x00300C lea.l $31fa(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w << 6)); /* 0x003010 lsl.w #$6, d0 */

    push_long(m, r, 0x00003016u);               /* 0x003012 jsr $2f00(pc) */
    if ((rc = Pb_002F00(m, r)) < 0) {
        return rc;
    }

    r->d[0] = r->a[0];                          /* 0x003016 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);            /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                          /* 0x00301E rts */
    return 0;
}

/* ROM 0x08ABB4: iterate (ptr, pal_idx, count) entries at A0 until ptr == 0, calling 0x002FF4 with shift D0.w. */
static int sub_08ABB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0 = r->a[0];
    uint16_t d4w = (uint16_t)r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3;
    int rc;

    r->a[7] = save_sp;                          /* 0x08ABB4 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    r->d[4] = set_word(r->d[4], d4w);           /* 0x08ABB8 move.w d0, d4 */

    for (;;) {
        uint16_t d1w, d2w;
        d3 = rd32(m, a0);                       /* 0x08ABBA move.l (a0)+, d3 */
        a0 += 4u;
        if (d3 == 0u) {                         /* 0x08ABBC beq.b $8abda */
            break;
        }
        d1 = 0u;                                /* 0x08ABBE moveq #$0, d1 */
        d2 = 0u;                                /* 0x08ABC0 moveq #$0, d2 */
        d1w = rd16(m, a0);                      /* 0x08ABC2 move.w (a0)+, d1 */
        a0 += 2u;
        d2w = rd16(m, a0);                      /* 0x08ABC4 move.w (a0)+, d2 */
        a0 += 2u;
        d1 = set_word(d1, d1w);
        d2 = set_word(d2, d2w);
        r->a[0] = a0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;

        push_word(m, r, d2w);                   /* 0x08ABC6 move.w d2, -(a7) */
        push_word(m, r, d4w);                   /* 0x08ABC8 move.w d4, -(a7) */
        push_word(m, r, d1w);                   /* 0x08ABCA move.w d1, -(a7) */
        push_long(m, r, d3);                    /* 0x08ABCC move.l d3, -(a7) */
        push_long(m, r, 0x0008ABD4u);           /* 0x08ABCE jsr $2ff4.l */
        if ((rc = sub_002FF4(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                         /* 0x08ABD4 lea.l $a(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);            /* 0x08ABDA movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                          /* 0x08ABDE rts */
    return 0;
}

/* ROM 0x099136: fade palette 0x1AF for player A5+0x30D0 using the byte at *table[d0]. */
static int sub_099136(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0009916Eu;                  /* 0x099136 lea.l $9916e.l, a0 */
    uint32_t a1 = 0x00099270u;                  /* 0x09913C lea.l $99270.l, a1 */
    uint16_t d0w = rd16(m, r->a[5] + 0x30D0u);  /* 0x099142 move.w $30d0(a5), d0 */
    uint32_t a2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x099146 */
    uint32_t d1 = (uint32_t)rd8(m, a2);         /* 0x09914A-0x09914C moveq #$0, d1 ; move.b (a2), d1 */
    uint16_t d1w = (uint16_t)(((uint16_t)d1 << 1) + d0w); /* 0x09914E-0x099150 lsl.w #$1, d1 ; add.w d0, d1 */
    int rc;

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(d1, d1w);

    push_word(m, r, 0x0010u);                   /* 0x099152 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                   /* 0x099156 move.w #$5, -(a7) */
    push_word(m, r, 0x01AFu);                   /* 0x09915A move.w #$1af, -(a7) */
    push_long(m, r, rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d1w * 4u)); /* 0x09915E */
    push_long(m, r, 0x00099168u);               /* 0x099162 jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 10u;                             /* 0x099168 lea.l $a(a7), a7 */
    r->a[7] += 4u;                              /* 0x09916C rts */
    return 0;
}

int Pb_098A3A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[0] = 0x000992F0u;                      /* 0x098A3A lea.l $992f0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0005u);       /* 0x098A40 move.w #$5, d0 */

    push_long(m, r, 0x00098A4Au);               /* 0x098A44 jsr $8abb4.l */
    if ((rc = sub_08ABB4(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x00098A4Eu);               /* 0x098A4A bsr.w $99136 */
    if ((rc = sub_099136(m, r)) < 0) {
        return rc;
    }

    wr32(m, r->a[5] - 0x03DAu, 0x00098A58u);    /* 0x098A4E move.l #$98a58, -$3da(a5) */
    r->a[7] += 4u;                              /* 0x098A56 rts */
    return 0;
}
