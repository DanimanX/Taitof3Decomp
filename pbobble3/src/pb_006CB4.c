/* ROM 0x006CB4: adjust menu cursor index at A5-0x4B6 via Pb_006CEE, wrap 0..7, and draw cursor via sub_006D22. */
#include "pb_auto.h"

/* ROM 0x006D22: draw cursor glyph at ROM 0x006168 into text VRAM 0x61C000 using coords at *(A5-0x562) + (0, D0.w). */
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

int Pb_006CB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t d0_w;

    r->a[7] = sp - 12u;                                 /* 0x006CB4 movem.l d1-d2/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    d0_w = rd16(m, a5 - 0x04B6u);                       /* 0x006CB8 move.w -$4b6(a5), d0 */
    r->d[0] = set_word(r->d[0], d0_w);
    push_long(m, r, 0x00006CC0u);                       /* 0x006CBC bsr.w $6cee */
    if (Pb_006CEE(m, r) < 0) {
        return -1;
    }
    d0_w = (uint16_t)r->d[0];
    if ((int16_t)d0_w < 0) {                            /* 0x006CC0..0x006CC4 cmpi.w #$0, d0 ; bge.w $6cd0 */
        d0_w = (uint16_t)(d0_w + 7u);                   /* 0x006CC8 addq.w #$7, d0 */
        d0_w = (uint16_t)(d0_w - 0u);                   /* 0x006CCA subi.w #$0, d0 */
        d0_w = (uint16_t)(d0_w + 1u);                   /* 0x006CCE addq.w #$1, d0 */
    }
    if ((int16_t)d0_w > 7) {                            /* 0x006CD0..0x006CD4 cmpi.w #$7, d0 ; ble.w $6ce0 */
        d0_w = (uint16_t)(d0_w - 7u);                   /* 0x006CD8 subq.w #$7, d0 */
        d0_w = (uint16_t)(d0_w + 0u);                   /* 0x006CDA addi.w #$0, d0 */
        d0_w = (uint16_t)(d0_w - 1u);                   /* 0x006CDE subq.w #$1, d0 */
    }
    r->d[0] = set_word(r->d[0], d0_w);
    wr16(m, a5 - 0x04B6u, d0_w);                        /* 0x006CE0 move.w d0, -$4b6(a5) */
    push_long(m, r, 0x00006CE8u);                       /* 0x006CE4 bsr.w $6d22 */
    if (sub_006D22(m, r) < 0) {
        return -1;
    }

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x006CE8 movem.l (a7)+, d1-d2/a0 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x006CEC rts */
    return 0;
}
