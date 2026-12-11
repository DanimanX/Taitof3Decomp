/* ROM 0x0A6310: initialize stage-clear summary panel coordinates, strings, and sprite rows. */
#include "gl_auto.h"

int Gl_0A6310(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;
    uint16_t d6w;

    d0 = rd32(m, a2 - 0x32u);                           /* 0x0A6310 move.l -$32(a2),d0 */
    wr32(m, a2 - 0x3Cu, d0);                            /* 0x0A6314 move.l d0,-$3c(a2) */
    wr32(m, a2 - 0x46u, d0);                            /* 0x0A6318 move.l d0,-$46(a2) */
    wr32(m, a2 - 0x50u, d0);                            /* 0x0A631C move.l d0,-$50(a2) */
    d0 -= 0x3000u;                                      /* 0x0A6320 subi.l #$3000,d0 */
    d0 = (uint32_t)((int32_t)d0 / 0x16);                /* 0x0A6326 divs.l #$16,d0 */
    wr32(m, a2 - 0x58u, d0);                            /* 0x0A632E move.l d0,-$58(a2) */
    d0 <<= 2;                                           /* 0x0A6332 lsl.l #$2,d0 */
    wr32(m, a2 - 0x3Cu, rd32(m, a2 - 0x3Cu) + d0);      /* 0x0A6334 add.l d0,-$3c(a2) */
    wr32(m, a2 - 0x50u, rd32(m, a2 - 0x50u) + d0);      /* 0x0A6338 add.l d0,-$50(a2) */
    d0 <<= 1;                                           /* 0x0A633C lsl.l #$1,d0 */
    wr32(m, a2 - 0x46u, rd32(m, a2 - 0x46u) + d0);      /* 0x0A633E add.l d0,-$46(a2) */
    wr32(m, a2 - 0x50u, rd32(m, a2 - 0x50u) + d0);      /* 0x0A6342 add.l d0,-$50(a2) */

    d0 = rd32(m, a2 - 0x36u);                           /* 0x0A6346 move.l -$36(a2),d0 */
    wr32(m, a2 - 0x40u, d0);                            /* 0x0A634A move.l d0,-$40(a2) */
    wr32(m, a2 - 0x4Au, d0);                            /* 0x0A634E move.l d0,-$4a(a2) */
    wr32(m, a2 - 0x54u, d0);                            /* 0x0A6352 move.l d0,-$54(a2) */
    d0 -= 0x0800u;                                      /* 0x0A6356 subi.l #$800,d0 */
    d0 = (uint32_t)((int32_t)d0 / 0x16);                /* 0x0A635C divs.l #$16,d0 */
    wr32(m, a2 - 0x5Cu, d0);                            /* 0x0A6364 move.l d0,-$5c(a2) */
    d0 <<= 2;                                           /* 0x0A6368 lsl.l #$2,d0 */
    wr32(m, a2 - 0x40u, rd32(m, a2 - 0x40u) + d0);      /* 0x0A636A add.l d0,-$40(a2) */
    wr32(m, a2 - 0x54u, rd32(m, a2 - 0x54u) + d0);      /* 0x0A636E add.l d0,-$54(a2) */
    d0 <<= 1;                                           /* 0x0A6372 lsl.l #$1,d0 */
    wr32(m, a2 - 0x4Au, rd32(m, a2 - 0x4Au) + d0);      /* 0x0A6374 add.l d0,-$4a(a2) */
    wr32(m, a2 - 0x54u, rd32(m, a2 - 0x54u) + d0);      /* 0x0A6378 add.l d0,-$54(a2) */
    r->d[0] = d0;

    d6w = rd16(m, a2 - 0x14u);                          /* 0x0A637C move.w -$14(a2),d6 */
    if (d6w < rd16(m, a2 - 0x16u))                      /* 0x0A6380..0x0A6384 cmp.w -$16(a2),d6 ; bcc */
        d6w = rd16(m, a2 - 0x16u);                      /* 0x0A6386 move.w -$16(a2),d6 */
    r->d[6] = set_word(r->d[6], d6w);

    push_long(m, r, 0x000A638Eu);                       /* 0x0A638A jsr $a6764(pc) */
    if (Gl_0A6764(m, r) < 0)
        return -1;

    d6w = (uint16_t)(r->d[6] - 1u);                     /* 0x0A638E subq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = 0x000A7530u;                              /* 0x0A6390 lea.l $a7530.l,a0 */
    wr32(m, a2 - 0x22u, rd32(m, r->a[0] + (int32_t)(int16_t)d6w * 4)); /* 0x0A6396 */
    r->a[0] = 0x0061C10Eu;                              /* 0x0A639C lea.l $61c10e.l,a0 */
    wr32(m, a2 - 0x26u, r->a[0]);                       /* 0x0A63A2 move.l a0,-$26(a2) */
    wr16(m, a2 - 0x28u, 0x0000u);                       /* 0x0A63A6 move.w #$0,-$28(a2) */
    wr16(m, a2 - 0x2Au, 0x00DCu);                       /* 0x0A63AC move.w #$dc,-$2a(a2) */
    wr16(m, a2 - 0x38u, 0x0104u);                       /* 0x0A63B2 move.w #$104,-$38(a2) */
    wr16(m, a2 - 0x42u, 0x012Cu);                       /* 0x0A63B8 move.w #$12c,-$42(a2) */
    wr16(m, a2 - 0x4Cu, 0x0154u);                       /* 0x0A63BE move.w #$154,-$4c(a2) */
    r->a[1] = 0x000A6C86u;                              /* 0x0A63C4 lea.l $a6c86(pc),a1 */
    wr32(m, a2 - 0x60u, rd32(m, r->a[1] + (int32_t)(int16_t)d6w * 4)); /* 0x0A63C8 */

    r->a[0] = 0x000A6C2Au;                              /* 0x0A63CE lea.l $a6c2a.l,a0 */
    r->d[1] = 0x0000001Eu;                              /* 0x0A63D4 moveq #$1e,d1 */
    r->d[0] = set_word(r->d[0], 0x4904u);               /* 0x0A63D6 move.w #$4904,d0 */
    push_long(m, r, 0x000A63E0u);                       /* 0x0A63DA jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x4A04u);               /* 0x0A63E0 move.w #$4a04,d0 */
    push_long(m, r, 0x000A63EAu);                       /* 0x0A63E4 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x4A84u);               /* 0x0A63EA move.w #$4a84,d0 */
    push_long(m, r, 0x000A63F4u);                       /* 0x0A63EE jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x4B04u);               /* 0x0A63F4 move.w #$4b04,d0 */
    push_long(m, r, 0x000A63FEu);                       /* 0x0A63F8 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                      /* 0x0A63FE rts */
    return 0;
}
