/* ROM 0x0364BC: AI handlers 0x0364BC-0x03650F (targets of the weight table 0x0361DE), ending in 0x0337C8 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* ROM 0x001FF4: two PRNG steps: D0 = first word in the high half, second word in the low half. */
static int s_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                    /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    return Kk_001FFA(m, r);                                        /* falls into 0x001FFA */
}

int Kk_0364BC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0364ECu: goto L_0364EC;
    case 0x0364FAu: goto L_0364FA;
    case 0x03650Cu: goto L_03650C;
    default: goto L_0364BC;
    }

L_0364BC:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x0364BC move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x0364C0 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0364B4u + (uint32_t)(int16_t)r->d[0])); /* 0x0364C2 move.w $364b4(pc, d0.w), d0 */
    if ((int16_t)r->d[2] > (int16_t)r->d[0]) return leave(r, 0x0337C8u); /* 0x0364C6 cmp.w d0, d2; 0x0364C8 bgt.w $337c8 */
    if ((uint16_t)r->d[2] > 0x7Au) goto L_0364FA;                      /* 0x0364CC cmpi.w #$7a, d2; 0x0364D0 bhi.w $364fa */
    if ((r->d[6] & 0x20000000u) == 0u) goto L_0364FA;                  /* 0x0364D4 btst.b #$1d, d6; 0x0364D8 beq.w $364fa */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) > 0) goto L_0364F0;          /* 0x0364DC tst.l $3c(a3); 0x0364E0 bgt.b $364f0 */
    r->d[0] = set_word(r->d[0], 0x1Bu);                                /* 0x0364E2 move.w #$1b, d0 */
    push_long(m, r, 0x0364ECu);                                        /* 0x0364E6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0364EC:
    goto L_0364FA;                                                     /* 0x0364EC bra.w $364fa */
L_0364F0:
    r->d[0] = set_word(r->d[0], 7u);                                   /* 0x0364F0 move.w #$7, d0 */
    push_long(m, r, 0x0364FAu);                                        /* 0x0364F4 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0364FA:
    push_long(m, r, 0x0364FEu);                                        /* 0x0364FA jsr $1ff4.w */
    if (s_001FF4(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x0364FE andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x38u));          /* 0x036502 addi.w #$38, d0 */
    push_long(m, r, 0x03650Cu);                                        /* 0x036506 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03650C:
    return leave(r, 0x0337C8u);                                        /* 0x03650C bra.w $337c8 */
}
