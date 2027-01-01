/* ROM 0x04DA10: dead sequence task emitting sound cmds 0x69..0x6B via Pb_003D04, palette fade via Pb_04A97A, and polling Pb_04DA8A (task segments). */
#include "pb_auto.h"

static void trap_frame_04DA10(const f3mem_t *m, f3regs_t *r, uint16_t vec_off, uint32_t ret_pc, uint32_t handler_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, vec_off);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = handler_pc;
}

static int call_4da8a(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    r->sr &= ~0x000Fu;
    push_long(m, r, ret_pc);
    r->pc = 0x0004DA8Au;
    return Pb_04DA8A(m, r);
}

int Pb_04DA10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0004DA28u: goto L_04DA28;
    case 0x0004DA40u: goto L_04DA40;
    case 0x0004DA58u: goto L_04DA58;
    case 0x0004DA6Cu: goto L_04DA6C;
    case 0x0004DA7Cu: goto L_04DA7C;
    case 0x0004DA86u: goto L_04DA86;
    case 0x0004DA88u: goto L_04DA88;
    default: break;
    }

    push_word(m, r, 0x0069u);                       /* 0x04DA10 move.w #$69, -(a7) */
    push_long(m, r, 0x0004DA1Au);                   /* 0x04DA14 jsr $3d04.l */
    if (Pb_003D04(m, r) < 0) return -1;
    r->sr &= ~0x001Fu;                              /* Pb_003C32 ends with 0x003C46 addq.w #$1, d1 (0..0x3FF) clearing XNZVC; pb_003C32.c omits SR */
    r->a[7] += 2u;                                  /* 0x04DA1A lea.l $2(a7), a7 */
    r->d[6] &= 0xFFFFFF00u;                         /* 0x04DA1E sf.b d6 */
    r->d[7] = set_word(r->d[7], 0x003Bu);           /* 0x04DA20 move.w #$3b, d7 */
    return call_4da8a(m, r, 0x0004DA28u);           /* 0x04DA24 bsr.w $4da8a */

L_04DA28:
    push_word(m, r, 0x006Au);                       /* 0x04DA28 move.w #$6a, -(a7) */
    push_long(m, r, 0x0004DA32u);                   /* 0x04DA2C jsr $3d04.l */
    if (Pb_003D04(m, r) < 0) return -1;
    r->sr &= ~0x001Fu;                              /* Pb_003C32 ends with 0x003C46 addq.w #$1, d1 (0..0x3FF) clearing XNZVC; pb_003C32.c omits SR */
    r->a[7] += 2u;                                  /* 0x04DA32 lea.l $2(a7), a7 */
    r->d[6] &= 0xFFFFFF00u;                         /* 0x04DA36 sf.b d6 */
    r->d[7] = set_word(r->d[7], 0x001Du);           /* 0x04DA38 move.w #$1d, d7 */
    return call_4da8a(m, r, 0x0004DA40u);           /* 0x04DA3C bsr.w $4da8a */

L_04DA40:
    push_word(m, r, 0x006Bu);                       /* 0x04DA40 move.w #$6b, -(a7) */
    push_long(m, r, 0x0004DA4Au);                   /* 0x04DA44 jsr $3d04.l */
    if (Pb_003D04(m, r) < 0) return -1;
    r->sr &= ~0x001Fu;                              /* Pb_003C32 ends with 0x003C46 addq.w #$1, d1 (0..0x3FF) clearing XNZVC; pb_003C32.c omits SR */
    r->a[7] += 2u;                                  /* 0x04DA4A lea.l $2(a7), a7 */
    r->d[6] &= 0xFFFFFF00u;                         /* 0x04DA4E sf.b d6 */
    r->d[7] = set_word(r->d[7], 0x003Bu);           /* 0x04DA50 move.w #$3b, d7 */
    return call_4da8a(m, r, 0x0004DA58u);           /* 0x04DA54 bsr.w $4da8a */

L_04DA58:
    wr16(m, a5 - 0x04E0u, 0x0098u);                 /* 0x04DA58 move.w #$98, -$4e0(a5) */
    wr8(m, a5 - 0x04DEu, 0xFFu);                    /* 0x04DA5E st.b -$4de(a5) */
    r->d[6] &= 0xFFFFFF00u;                         /* 0x04DA62 sf.b d6 */
    r->d[7] = set_word(r->d[7], 0x00B3u);           /* 0x04DA64 move.w #$b3, d7 */
    return call_4da8a(m, r, 0x0004DA6Cu);           /* 0x04DA68 bsr.w $4da8a */

L_04DA6C:
    /* Dead/crashing path: 04DA78 calls Pb_04A97A on 7-entry table 04DD28; its mid-fn call 003090 corrupts A0/A6/A7 on entry 1. */
    wr8(m, a5 - 0x04DEu, 0u);                       /* 0x04DA6C sf.b -$4de(a5) (no capture reaches it yet, not counted) */
    r->a[0] = 0x0004DD28u;                          /* 0x04DA70 lea.l $4dd28(pc), a0 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], 0x0006u);           /* 0x04DA74 move.w #$6, d0 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0004DA7Cu);                   /* 0x04DA78 bsr.w $4a97a (no capture reaches it yet, not counted) */
    if (Pb_04A97A(m, r) < 0) return -1;
L_04DA7C:
    r->d[6] &= 0xFFFFFF00u;                         /* 0x04DA7C sf.b d6 */
    r->d[7] = set_word(r->d[7], 0x003Fu);           /* 0x04DA7E move.w #$3f, d7 */
    return call_4da8a(m, r, 0x0004DA86u);           /* 0x04DA82 bsr.w $4da8a */

L_04DA86:
    trap_frame_04DA10(m, r, 0x0094u, 0x0004DA88u, 0x00001108u); /* 0x04DA86 trap #$5 */
    return 0;

L_04DA88:
    r->pc = rd32(m, r->a[7]);                       /* 0x04DA88 rts */
    r->a[7] += 4u;
    return 0;
}
