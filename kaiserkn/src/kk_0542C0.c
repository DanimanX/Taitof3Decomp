/* ROM 0x0542C0: clear the variables of the post-match presentation and jump to the handler of result D0 (table 0x05433A); a task body */
#include "kk_auto.h"

/* ROM 0x0024D6: clear the character layer 0x610000 and its line scroll */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x00610000u;                                             /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                             /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                      /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                             /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                             /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                              /* 0x0024F4 move.w #$3f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_001FC6(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x0024F8 jmp $1fc6.l */
}


int Kk_0542C0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000542C0u: goto L_0542C0;
    case 0x0005431Au: goto L_05431A;
    case 0x00054312u: goto L_054312;
    case 0x0005430Cu: goto L_05430C;
    default: goto L_0542C0;
    }

L_0542C0:
    r->a[0] = 0x00627600u;                                             /* 0x0542C0 lea.l $627600.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x0542C6 adda.w -$7ef8(a5), a0 */
    wr16(m, a5 + 0x6360u, rd16(m, r->a[0]));                           /* 0x0542CA move.w (a0), $6360(a5) */
    push_long(m, r, 0x000542D4u);                                      /* 0x0542CE jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0) return -1;
    wr8(m, a5 + 0x631Bu, 0u);                                          /* 0x0542D4 clr.b $631b(a5) */
    wr32(m, a5 + 0x632Cu, 0u);                                         /* 0x0542D8 clr.l $632c(a5) */
    wr32(m, a5 + 0x6330u, 0u);                                         /* 0x0542DC clr.l $6330(a5) */
    wr32(m, a5 + 0x6320u, 0u);                                         /* 0x0542E0 clr.l $6320(a5) */
    wr8(m, a5 + 0x6324u, 0u);                                          /* 0x0542E4 clr.b $6324(a5) */
    wr16(m, a5 + 0x631Eu, 0u);                                         /* 0x0542E8 clr.w $631e(a5) */
    wr16(m, a5 + 0x6328u, 0u);                                         /* 0x0542EC clr.w $6328(a5) */
    wr8(m, a5 + 0x6334u, 0u);                                          /* 0x0542F0 clr.b $6334(a5) */
    wr32(m, a5 + 0x633Au, 0u);                                         /* 0x0542F4 clr.l $633a(a5) */
    wr32(m, a5 + 0x633Eu, 0u);                                         /* 0x0542F8 clr.l $633e(a5) */
    wr16(m, a5 + 0x6342u, 0u);                                         /* 0x0542FC clr.w $6342(a5) */
    wr16(m, a5 + 0x6344u, 0u);                                         /* 0x054300 clr.w $6344(a5) */
    wr8(m, a5 + 0x6346u, 0u);                                          /* 0x054304 clr.b $6346(a5) */
    push_long(m, r, 0x0005430Cu);                                      /* 0x054308 jsr $5635c(pc) */
    if (Kk_05635C(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_05430C:
    push_long(m, r, 0x00054312u);                                      /* 0x05430C jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0) return -1;
L_054312:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x054312 movem.l (a7)+, d0 */
    push_long(m, r, 0x0005431Au);                                      /* 0x054316 jsr $56324(pc) */
    r->pc = 0x00056324u;
    if (Kk_056324(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_05431A:
    wr8(m, a5 + 0x631Bu, (uint8_t)r->d[0]);                            /* 0x05431A move.b d0, $631b(a5) */
    r->a[2] = a5 + 0x31CCu;                                            /* 0x05431E lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                            /* 0x054322 lea.l $33cc(a5), a3 */
    wr16(m, r->a[2] + 0x1Eu, 0u);                                      /* 0x054326 clr.w $1e(a2) */
    wr16(m, r->a[3] + 0x1Eu, 0u);                                      /* 0x05432A clr.w $1e(a3) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x05432E move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x054330 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x054332 add.w d1, d1 */
    r->a[0] = rd32(m, 0x0005433Au + (uint32_t)(int32_t)(int16_t)r->d[1]); /* 0x054334 movea.l $5433a(pc, d1.w), a0 */
    r->pc = r->a[0];                                                   /* 0x054338 jmp (a0) */
    return 0;
}
