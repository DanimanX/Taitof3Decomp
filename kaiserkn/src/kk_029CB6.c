/* ROM 0x029CB6: warning screen task of the region 2 (USA) version; the region word 0x1FFFFE of this ROM is 3, so here it returns at once. Entered at 0x029CC2 in the captures of the rest. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* ROM 0x0024D6: clear the playfield RAM at 0x610000 and fill the line RAM block at 0x62A000 through 0x001FC4. */
static int sub_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x610000u;                                             /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x1000u;                                               /* 0x0024DC move.l #$1000, d1 */
    CALL(Kk_001FC4, 0x001FC4u, 0x0024E8u);                           /* 0x0024E2 jsr $1fc4.l */
    r->a[0] = 0x62A000u;                                             /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x200u;                                                /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x3Fu);                              /* 0x0024F4 move.w #$3f, d0 */
    goto L_001FC6;                                                   /* 0x0024F8 jmp $1fc6.l */
L_001FC6:
    r->d[1] = r->d[1] >> 1;                                          /* 0x001FC6 lsr.l #$1, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FC8 subq.w #$1, d1 */
L_001FCA:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x001FCA move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x001FCC dbra d1, $1fca */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_001FCA;
    r->pc = rd32(m, r->a[7]);                                        /* 0x001FD0 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_029CB6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x029CC2u: goto L_029CC2;          /* region 2: start of the warning screen */
    case 0x029CE2u: goto L_029CE2;
    case 0x029CF0u: goto L_029CF0;
    case 0x029D1Au: goto L_029D1A;
    case 0x029D2Eu: goto L_029D2E;
    case 0x029D78u: goto L_029D78;
    case 0x029D8Cu: goto L_029D8C;
    case 0x029DA4u: goto L_029DA4;
    default: break;
    }
    if (rd16(m, 0x1FFFFEu) != 2u) goto L_029DA6;                     /* 0x029CB6 cmpi.w #$2, $1ffffe.l ; 0x029CBE bne.w $29da6 */
L_029CC2:
    r->d[0] = 0u;                                                    /* 0x029CC2 moveq #$0, d0 */
    wr32(m, r->a[5] - 0x7EE4u, r->d[0]);                             /* 0x029CC4 move.l d0, -$7ee4(a5) */
    wr32(m, r->a[5] - 0x7EE0u, r->d[0]);                             /* 0x029CC8 move.l d0, -$7ee0(a5) */
    wr32(m, r->a[5] - 0x7EECu, r->d[0]);                             /* 0x029CCC move.l d0, -$7eec(a5) */
    CALL(sub_0024D6, 0x0024D6u, 0x029CD4u);                           /* 0x029CD0 jsr $24d6.w */
    CALL(Kk_00276A, 0x00276Au, 0x029CDAu);                           /* 0x029CD4 jsr $276a.l */
    push_word(m, r, 2u);                                             /* 0x029CDA move.w #$2, -(a7) */
    push_long(m, r, 0x029CE2u);                                      /* 0x029CDE jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_029CE2:
    r->a[7] += 2u;                                                   /* 0x029CE2 addq.l #$2, a7 */
    CALL(Kk_0003D2, 0x0003D2u, 0x029CE8u);                           /* 0x029CE4 jsr $3d2.w */
    push_word(m, r, 1u);                                             /* 0x029CE8 move.w #$1, -(a7) */
    push_long(m, r, 0x029CF0u);                                      /* 0x029CEC jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_029CF0:
    r->a[7] += 2u;                                                   /* 0x029CF0 addq.l #$2, a7 */
    r->a[0] = 0x0A0020u;                                             /* 0x029CF2 lea.l $a0020.l, a0 */
    r->a[1] = 0x61E020u;                                             /* 0x029CF8 lea.l $61e020.l, a1 */
    r->d[0] = set_word(r->d[0], 0xB7u);                              /* 0x029CFE move.w #$b7, d0 */
L_029D02:
    wr32(m, r->a[1], rd32(m, r->a[0]));                              /* 0x029D02 move.l (a0)+, (a1)+ */
    r->a[0] += 4u;
    r->a[1] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));           /* 0x029D04 dbra d0, $29d02 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_029D02;
    r->d[0] = 0x110000Fu;                                            /* 0x029D08 move.l #$110000f, d0 */
    CALL(Kk_002812, 0x002812u, 0x029D12u);                           /* 0x029D0E jsr $2812.w */
    push_word(m, r, 1u);                                             /* 0x029D12 move.w #$1, -(a7) */
    push_long(m, r, 0x029D1Au);                                      /* 0x029D16 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_029D1A:
    r->a[7] += 2u;                                                   /* 0x029D1A addq.l #$2, a7 */
    r->d[0] = 0x110000Fu;                                            /* 0x029D1C move.l #$110000f, d0 */
    CALL(Kk_002812, 0x002812u, 0x029D26u);                           /* 0x029D22 jsr $2812.w */
    push_word(m, r, 1u);                                             /* 0x029D26 move.w #$1, -(a7) */
    push_long(m, r, 0x029D2Eu);                                      /* 0x029D2A jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_029D2E:
    r->a[7] += 2u;                                                   /* 0x029D2E addq.l #$2, a7 */
    push_word(m, r, 0xC411u);                                        /* 0x029D30 move.w #$c411, -(a7) */
    push_long(m, r, 0x610750u);                                      /* 0x029D34 pea.l $610750.l */
    push_long(m, r, 0x10D336u);                                      /* 0x029D3A pea.l $10d336.l */
    CALL(Kk_003FBE, 0x003FBEu, 0x029D44u);                           /* 0x029D40 jsr $3fbe.w */
    r->a[7] += 0xAu;                                                 /* 0x029D44 adda.l #$a, a7 */
    r->d[6] = set_word(r->d[6], 0xA300u);                            /* 0x029D4A move.w #$a300, d6 */
    r->a[0] = 0x61C4AEu;                                             /* 0x029D4E lea.l $61c4ae.l, a0 */
    r->d[6] = set_byte(r->d[6], 1u);                                 /* 0x029D54 move.b #$1, d6 */
    r->d[1] = 0x16u;                                                 /* 0x029D58 moveq #$16, d1 */
L_029D5A:
    r->a[0] -= 2u;                                                   /* 0x029D5A move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] + 1u));            /* 0x029D5C addq.b #$1, d6 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x029D5E dbra d1, $29d5a */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_029D5A;
    r->d[0] = 0x110000Fu;                                            /* 0x029D62 move.l #$110000f, d0 */
    r->a[0] = 0x0289C2u;                                             /* 0x029D68 lea.l $289c2(pc), a0 */
    CALL(Kk_0027FA, 0x0027FAu, 0x029D70u);                           /* 0x029D6C jsr $27fa.w */
    push_word(m, r, 0xB4u);                                          /* 0x029D70 move.w #$b4, -(a7) */
    push_long(m, r, 0x029D78u);                                      /* 0x029D74 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_029D78:
    r->a[7] += 2u;                                                   /* 0x029D78 addq.l #$2, a7 */
    r->d[0] = 0x110000Fu;                                            /* 0x029D7A move.l #$110000f, d0 */
    CALL(Kk_002812, 0x002812u, 0x029D84u);                           /* 0x029D80 jsr $2812.w */
    push_word(m, r, 1u);                                             /* 0x029D84 move.w #$1, -(a7) */
    push_long(m, r, 0x029D8Cu);                                      /* 0x029D88 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_029D8C:
    r->a[7] += 2u;                                                   /* 0x029D8C addq.l #$2, a7 */
    CALL(sub_0024D6, 0x0024D6u, 0x029D92u);                           /* 0x029D8E jsr $24d6.w */
    CALL(Kk_0025DA, 0x0025DAu, 0x029D96u);                           /* 0x029D92 jsr $25da.w */
    CALL(Kk_007C76, 0x007C76u, 0x029D9Cu);                           /* 0x029D96 jsr $7c76.l */
    push_word(m, r, 1u);                                             /* 0x029D9C move.w #$1, -(a7) */
    push_long(m, r, 0x029DA4u);                                      /* 0x029DA0 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_029DA4:
    r->a[7] += 2u;                                                   /* 0x029DA4 addq.l #$2, a7 */
L_029DA6:
    r->pc = rd32(m, r->a[7]);                                        /* 0x029DA6 rts */
    r->a[7] += 4u;
    return 0;
}
