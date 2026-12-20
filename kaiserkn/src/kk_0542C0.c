/* ROM 0x0542C0: stage intro task setup: clear scroll/text RAM and state fields, load palette via 0x056324/0x05C570 (yielding at 0x05C5B0). */
#include "kk_auto.h"

/* ROM 0x0024D6: clear 0x610000 (0x1000 bytes) via 0x001FC4 and fill 0x62A000 (0x200 bytes) with 0x003F via 0x001FC6. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                         /* 0x0024D6 lea.l $610000.l,a0 */
    r->d[1] = 0x00001000u;                                         /* 0x0024DC move.l #$1000,d1 */
    push_long(m, r, 0x000024E8u);                                  /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x0062A000u;                                         /* 0x0024E8 lea.l $62a000.l,a0 */
    r->d[1] = 0x00000200u;                                         /* 0x0024EE move.l #$200,d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                          /* 0x0024F4 move.w #$3f,d0 */
    return Kk_001FC6(m, r);                                        /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x05C570: decompress first asset from table 0x05C626 and unpack palette slot A5+0x6732 into A5+0x6366, then yield via jsr $A86. */
static int sKk_05C570(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    int i;
    uint16_t d1w;

    r->a[7] -= 52u;                                                /* 0x05C570 movem.l d0-d7/a0-a4,-(a7) */
    sp = r->a[7];
    for (i = 0; i < 8; i++) {
        wr32(m, sp + (uint32_t)(i * 4), r->d[i]);
    }
    for (i = 0; i < 5; i++) {
        wr32(m, sp + 32u + (uint32_t)(i * 4), r->a[i]);
    }

    r->a[0] = 0x0005C626u;                                         /* 0x05C574 lea.l $5c626(pc),a0 */
    push_long(m, r, r->a[0]);                                      /* 0x05C578 movem.l a0,-(a7) */
    r->d[0] = rd32(m, r->a[0]);                                    /* 0x05C57C move.l (a0),d0 */
    push_long(m, r, 0x0005C584u);                                  /* 0x05C57E jsr $72b96.l */
    if (Kk_072B96(m, r) < 0) {
        return -1;
    }
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x05C584 movem.l (a7)+,a0 */
    r->a[7] += 4u;

    push_long(m, r, r->a[0]);                                      /* 0x05C588 movem.l a0,-(a7) */
    r->a[1] = a5 + 0x6366u;                                        /* 0x05C58C lea.l $6366(a5),a1 */
    d1w = (uint16_t)(rd16(m, a5 + 0x6732u) << 5);                  /* 0x05C590..0x05C594 move.w $6732(a5),d1 ; lsl.w #$5,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = (uint32_t)(0x000A2000 + (int32_t)(int16_t)d1w);      /* 0x05C596..0x05C59C lea.l $a2000.l,a0 ; adda.w d1,a0 */
    r->d[1] = set_word(r->d[1], 0x001Fu);                          /* 0x05C59E move.w #$1f,d1 */
    push_long(m, r, 0x0005C5A8u);                                  /* 0x05C5A2 jsr $72bbc.l */
    if (Kk_072BBC(m, r) < 0) {
        return -1;
    }
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x05C5A8 movem.l (a7)+,a0 */
    r->a[7] += 4u;

    push_word(m, r, 0x0001u);                                      /* 0x05C5AC move.w #$1,-(a7) */
    push_long(m, r, 0x0005C5B4u);                                  /* 0x05C5B0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x056324: select palette index from 0x05634E (indexed by D0*2 + (region != 1)) and call 0x05C570. */
static int sKk_056324(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;

    push_long(m, r, r->d[0]);                                      /* 0x056324 movem.l d0,-(a7) */
    d0w = (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0]);       /* 0x056328 add.w d0,d0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x05632A..0x056332 cmpi.w #$1,$1ffffe.l ; beq.b $56336 */
        d0w = (uint16_t)(d0w + 1u);                                /* 0x056334 addq.w #$1,d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    d1w = (uint16_t)rd8(m, (uint32_t)(0x0005634E + (int32_t)(int16_t)d0w)); /* 0x056336..0x05633A move.b $5634e(pc,d0.w),d1 ; andi.w #$ff,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr16(m, a5 + 0x6732u, d1w);                                    /* 0x05633E move.w d1,$6732(a5) */
    push_long(m, r, 0x00056348u);                                  /* 0x056342 jsr $5c570.l */
    return sKk_05C570(m, r);
}

int Kk_0542C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t off;

    if (r->pc != 0x0542C0u) {
        return -1;
    }

    off = (int16_t)rd16(m, a5 - 0x7EF8u);                          /* 0x0542C0..0x0542C6 lea.l $627600.l,a0 ; adda.w -$7ef8(a5),a0 */
    r->a[0] = (uint32_t)(0x00627600 + (int32_t)off);
    wr16(m, a5 + 0x6360u, rd16(m, r->a[0]));                       /* 0x0542CA move.w (a0),$6360(a5) */

    push_long(m, r, 0x000542D4u);                                  /* 0x0542CE jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0) {
        return -1;
    }

    wr8(m, a5 + 0x631Bu, 0u);                                      /* 0x0542D4 clr.b $631b(a5) */
    wr32(m, a5 + 0x632Cu, 0u);                                     /* 0x0542D8 clr.l $632c(a5) */
    wr32(m, a5 + 0x6330u, 0u);                                     /* 0x0542DC clr.l $6330(a5) */
    wr32(m, a5 + 0x6320u, 0u);                                     /* 0x0542E0 clr.l $6320(a5) */
    wr8(m, a5 + 0x6324u, 0u);                                      /* 0x0542E4 clr.b $6324(a5) */
    wr16(m, a5 + 0x631Eu, 0u);                                     /* 0x0542E8 clr.w $631e(a5) */
    wr16(m, a5 + 0x6328u, 0u);                                     /* 0x0542EC clr.w $6328(a5) */
    wr8(m, a5 + 0x6334u, 0u);                                      /* 0x0542F0 clr.b $6334(a5) */
    wr32(m, a5 + 0x633Au, 0u);                                     /* 0x0542F4 clr.l $633a(a5) */
    wr32(m, a5 + 0x633Eu, 0u);                                     /* 0x0542F8 clr.l $633e(a5) */
    wr16(m, a5 + 0x6342u, 0u);                                     /* 0x0542FC clr.w $6342(a5) */
    wr16(m, a5 + 0x6344u, 0u);                                     /* 0x054300 clr.w $6344(a5) */
    wr8(m, a5 + 0x6346u, 0u);                                      /* 0x054304 clr.b $6346(a5) */

    push_long(m, r, 0x0005430Cu);                                  /* 0x054308 jsr $5635c(pc) */
    if (Kk_05635C(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00054312u);                                  /* 0x05430C jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x054312 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0005431Au);                                  /* 0x054316 jsr $56324(pc) */
    return sKk_056324(m, r);
}
