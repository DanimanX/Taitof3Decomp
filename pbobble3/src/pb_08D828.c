/* ROM 0x08D828: draw the region-selected legal/copyright notice screen into text VRAM 0x61C000 via Pb_005688, then push 0xB4 for trap #4 sleep. */
#include "pb_auto.h"

int Pb_08D828(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0008D8AEu;                      /* 0x08D828 lea.l $8d8ae(pc), a0 */
    uint16_t region = rd16(m, 0x001FFFFEu);         /* 0x08D82C move.w $1ffffe.l, d0 */
    uint32_t a4 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)region * 4u); /* 0x08D832 movea.l (a0, d0.w * 4), a4 */
    uint16_t d1w = 0u;                              /* 0x08D836 move.w #$0, d1 */
    uint16_t d2w = rd16(m, a4);                     /* 0x08D83A move.w (a4)+, d2 */
    uint32_t save_sp;
    uint32_t vram;
    int rc;

    a4 += 2u;
    r->d[0] = set_word(r->d[0], region);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = a0;

    save_sp = r->a[7] - 8u;                         /* 0x08D83C movem.l d1-d2, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);

    push_word(m, r, 0x0008u);                       /* 0x08D840 move.w #$8, -(a7) */
    d2w = (uint16_t)(d2w << 7);                     /* 0x08D844 lsl.w #$7, d2 */
    d1w = (uint16_t)(d1w + d1w);                    /* 0x08D846 add.w d1, d1 */
    d1w = (uint16_t)(d1w + d2w);                    /* 0x08D848 add.w d2, d1 */
    vram = (uint32_t)(int32_t)(int16_t)d1w + 0x0061C000u; /* 0x08D84A..0x08D84C ext.l d1 ; addi.l #$61c000, d1 */
    r->d[1] = vram;
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, vram);                          /* 0x08D852 move.l d1, -(a7) */
    push_long(m, r, 0x0008D9AEu);                   /* 0x08D854 move.l #$8d9ae, -(a7) */
    push_long(m, r, 0x0008D860u);                   /* 0x08D85A jsr $5688.l */
    rc = Pb_005688(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 10u;                                 /* 0x08D860 lea.l $a(a7), a7 */

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x08D864 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 8u;

    d2w = (uint16_t)((uint16_t)r->d[2] + rd16(m, a4)); /* 0x08D868 add.w (a4)+, d2 */
    a4 += 2u;
    r->d[2] = set_word(r->d[2], d2w);

    for (;;) {
        uint32_t ptr = rd32(m, a4);                 /* 0x08D86A move.l (a4)+, d0 */
        a4 += 4u;
        r->d[0] = ptr;
        if ((int32_t)ptr < 0) {                     /* 0x08D86C bmi.w $8d8a2 */
            break;
        }
        if (ptr != 0u) {                            /* 0x08D870 beq.w $8d89e */
            r->a[0] = ptr;                          /* 0x08D874 movea.l d0, a0 */
            save_sp = r->a[7] - 8u;                 /* 0x08D876 movem.l d1-d2, -(a7) */
            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, r->d[1]);
            wr32(m, save_sp + 4u, r->d[2]);

            push_word(m, r, 0x0008u);               /* 0x08D87A move.w #$8, -(a7) */
            d2w = (uint16_t)((uint16_t)r->d[2] << 7); /* 0x08D87E lsl.w #$7, d2 */
            d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x08D880 add.w d1, d1 */
            d1w = (uint16_t)(d1w + d2w);            /* 0x08D882 add.w d2, d1 */
            vram = (uint32_t)(int32_t)(int16_t)d1w + 0x0061C000u; /* 0x08D884..0x08D886 */
            r->d[1] = vram;
            r->d[2] = set_word(r->d[2], d2w);
            push_long(m, r, vram);                  /* 0x08D88C move.l d1, -(a7) */
            push_long(m, r, ptr);                   /* 0x08D88E move.l a0, -(a7) */
            push_long(m, r, 0x0008D896u);           /* 0x08D890 jsr $5688.l */
            rc = Pb_005688(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 10u;                         /* 0x08D896 lea.l $a(a7), a7 */

            r->d[1] = rd32(m, save_sp + 0u);        /* 0x08D89A movem.l (a7)+, d1-d2 */
            r->d[2] = rd32(m, save_sp + 4u);
            r->a[7] = save_sp + 8u;
        }
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u)); /* 0x08D89E addq.w #$1, d2 */
    }

    r->a[4] = a4;
    push_long(m, r, 0x000000B4u);                   /* 0x08D8A2 move.l #$b4, -(a7) */
    /* Capture stops at 0x08D8A8 (trap #$4 sleep 180 frames, F3_EXIT=08D8A8 F3_INJECT_ABORT=1). */
    return 0;
}
