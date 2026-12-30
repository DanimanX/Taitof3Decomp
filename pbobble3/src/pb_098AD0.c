/* ROM 0x098AD0: wait for flag A5+0x30CF or D7 countdown, then fade palettes via 0x08AC38/0x099176 and advance A5-0x3DA to 0x098AFA. */
#include "pb_auto.h"

/* ROM 0x08AC38: iterate (ptr, pal_idx, count) entries at A0 until ptr == 0, calling Pb_003078 with shift D0.w. */
static int sub_08AC38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0 = r->a[0];
    uint16_t d4w = (uint16_t)r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3;
    int rc;

    r->a[7] = save_sp;                          /* 0x08AC38 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    r->d[4] = set_word(r->d[4], d4w);           /* 0x08AC3C move.w d0, d4 */

    for (;;) {
        uint16_t d1w, d2w;
        d3 = rd32(m, a0);                       /* 0x08AC3E move.l (a0)+, d3 */
        a0 += 4u;
        if (d3 == 0u) {                         /* 0x08AC40 beq.b $8ac5e */
            break;
        }
        d1 = 0u;                                /* 0x08AC42 moveq #$0, d1 */
        d2 = 0u;                                /* 0x08AC44 moveq #$0, d2 */
        d1w = rd16(m, a0);                      /* 0x08AC46 move.w (a0)+, d1 */
        a0 += 2u;
        d2w = rd16(m, a0);                      /* 0x08AC48 move.w (a0)+, d2 */
        a0 += 2u;
        d1 = set_word(d1, d1w);
        d2 = set_word(d2, d2w);
        r->a[0] = a0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;

        push_word(m, r, d2w);                   /* 0x08AC4A move.w d2, -(a7) */
        push_word(m, r, d4w);                   /* 0x08AC4C move.w d4, -(a7) */
        push_word(m, r, d1w);                   /* 0x08AC4E move.w d1, -(a7) */
        push_long(m, r, d3);                    /* 0x08AC50 move.l d3, -(a7) */
        push_long(m, r, 0x0008AC58u);           /* 0x08AC52 jsr $3078.l */
        if ((rc = Pb_003078(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                         /* 0x08AC58 lea.l $a(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);            /* 0x08AC5E movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                          /* 0x08AC62 rts */
    return 0;
}

/* ROM 0x099176: fade palette 0x1AF to white for player A5+0x30D0 using character byte at *0x9916E[d0]. */
static int sub_099176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0009916Eu;                  /* 0x099176 lea.l $9916e.l, a0 */
    uint32_t a1 = 0x00099270u;                  /* 0x09917C lea.l $99270.l, a1 */
    uint16_t d0w = rd16(m, r->a[5] + 0x30D0u);  /* 0x099182 move.w $30d0(a5), d0 */
    uint32_t a2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x099186 */
    uint32_t d1 = (uint32_t)rd8(m, a2);         /* 0x09918A..0x09918C moveq #$0, d1 ; move.b (a2), d1 */
    uint16_t d1w = (uint16_t)(((uint16_t)d1 << 1) + d0w); /* 0x09918E..0x099190 */
    int rc;

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(d1, d1w);

    push_word(m, r, 0x0010u);                   /* 0x099192 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                   /* 0x099196 move.w #$5, -(a7) */
    push_word(m, r, 0x01AFu);                   /* 0x09919A move.w #$1af, -(a7) */
    push_long(m, r, rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d1w * 4u)); /* 0x09919E */
    push_long(m, r, 0x000991A8u);               /* 0x0991A2 jsr $3078.l */
    if ((rc = Pb_003078(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 10u;                             /* 0x0991A8 lea.l $a(a7), a7 */
    r->a[7] += 4u;                              /* 0x0991AC rts */
    return 0;
}

int Pb_098AD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x30CFu) == 0u) {           /* 0x098AD0..0x098AD4 tst.b $30cf(a5) ; dbne d7, $98ac6 */
        uint16_t d7w = (uint16_t)(r->d[7] - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            wr32(m, a5 - 0x03DAu, 0x00098AD0u); /* 0x098AC6 move.l #$98ad0, -$3da(a5) */
            r->a[7] += 4u;                      /* 0x098ACE rts */
            return 0;
        }
    }

    r->a[0] = 0x000992F0u;                      /* 0x098AD8 lea.l $992f0.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0005u);       /* 0x098ADE move.w #$5, d0 */
    push_long(m, r, 0x00098AE8u);               /* 0x098AE2 jsr $8ac38.l */
    if ((rc = sub_08AC38(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x00098AECu);               /* 0x098AE8 bsr.w $99176 */
    if ((rc = sub_099176(m, r)) < 0) {
        return rc;
    }

    r->d[7] = set_word(r->d[7], 0x001Fu);       /* 0x098AEC move.w #$1f, d7 */
    wr32(m, a5 - 0x03DAu, 0x00098AFAu);         /* 0x098AF0 move.l #$98afa, -$3da(a5) */
    r->a[7] += 4u;                              /* 0x098AF8 rts */
    return 0;
}
