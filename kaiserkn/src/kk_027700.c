/* ROM 0x027700: palette fade-down and fade-up task using sine lookup Kk_06FC8A, Kk_02A0F2, and Kk_027818. */
#include "kk_auto.h"

int Kk_027700(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    switch (r->pc) {
    case 0x027700u: goto L_027700;
    case 0x027708u: goto L_027708;
    case 0x02777Cu: goto L_02777C;
    case 0x02778Au: goto L_02778A;
    case 0x027798u: goto L_027798;
    case 0x0277E4u: goto L_0277E4;
    case 0x0277F2u: goto L_0277F2;
    case 0x027800u: goto L_027800;
    default: return -1;
    }

L_027700:
    /* 0x027700 (no capture reaches it yet, not counted) */
    push_word(m, r, 1u);                                           /* 0x027700 move.w #$1, -(a7) */
    push_long(m, r, 0x00027708u);                                  /* 0x027704 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027708:
    /* 0x027708 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x027708 addq.l #$2, a7 */
    {
        uint16_t d0w = rd16(m, r->a[4]);                           /* 0x02770A move.w (a4), d0 */
        uint32_t addr = a5 + 0x40E4u + (uint32_t)(int32_t)(int16_t)d0w * 2u;
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, addr, (uint8_t)(rd8(m, addr) | 0x20u));             /* 0x02770C bset.b #$5, $40e4(a5, d0.w * 2) */
        r->d[2] = 4u;                                              /* 0x027714 moveq #$4, d2 */
        r->d[3] = 6u;                                              /* 0x027716 moveq #$6, d3 */
        if (rd16(m, r->a[4]) != 3u) {                              /* 0x027718..0x02771C cmpi.w #$3, (a4) ; beq.b $27720 */
            uint32_t t = r->d[2];                                  /* 0x02771E exg.l d2, d3 */
            r->d[2] = r->d[3];
            r->d[3] = t;
        }
        wr16(m, a5 + 0x40E8u, (uint16_t)((rd16(m, a5 + 0x40E8u) & 0xFFF0u) | (uint16_t)r->d[2])); /* 0x027720, 0x02772C */
        wr16(m, a5 + 0x40EAu, (uint16_t)((rd16(m, a5 + 0x40EAu) & 0xFFF0u) | (uint16_t)r->d[3])); /* 0x027726, 0x027730 */
        r->d[7] = 0u;                                              /* 0x027734 moveq #$0, d7 */
        r->a[1] = a6 - 0x80u;                                      /* 0x027736 lea.l -$80(a6), a1 */
        d0w = (uint16_t)(rd16(m, r->a[4] + 2u) << 6);              /* 0x02773A..0x02773E move.w $2(a4), d0 ; lsl.w #$6, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = 0x1Fu;                                           /* 0x027740 moveq #$1f, d1 */
        r->a[0] = rd32(m, r->a[4] + 4u);                           /* 0x027742 movea.l $4(a4), a0 */
        r->d[6] = 0x3Eu;                                           /* 0x027746 moveq #$3e, d6 */
    }
L_027748:
    push_long(m, r, r->a[0]);                                      /* 0x027748 movem.l d0/a0, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                /* 0x02774C move.w d6, d0 */
    push_long(m, r, 0x00027754u);                                  /* 0x02774E jsr $6fc8a.l */
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    {
        uint16_t d0w = (uint16_t)((int16_t)r->d[0] >> 6);          /* 0x027754 asr.w #$6, d0 */
        d0w = (uint16_t)(0u - d0w);                                /* 0x027756 neg.w d0 */
        d0w = (uint16_t)(d0w + 0x0100u);                           /* 0x027758 addi.w #$100, d0 */
        if (d0w >= 0x00FFu) {                                      /* 0x02775C..0x027760 cmpi.w #$ff, d0 ; bcs.b $27766 */
            d0w = 0x00FFu;                                         /* 0x027762 move.w #$ff, d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[2] = set_word(r->d[2], d0w);                          /* 0x027766 move.w d0, d2 */
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x027768 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_long(m, r, 0x00027770u);                                  /* 0x02776C jsr $2a0f2(pc) */
    if (Kk_02A0F2(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00027774u);                                  /* 0x027770 jsr $27818(pc) */
    if (Kk_027818(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x027774 move.w #$1, -(a7) */
    push_long(m, r, 0x0002777Cu);                                  /* 0x027778 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02777C:
    /* 0x02777C (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x02777C addq.l #$2, a7 */
    push_long(m, r, 0x00027782u);                                  /* 0x02777E jsr $27818(pc) */
    if (Kk_027818(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x027782 move.w #$1, -(a7) */
    push_long(m, r, 0x0002778Au);                                  /* 0x027786 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02778A:
    /* 0x02778A (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x02778A addq.l #$2, a7 */
    push_long(m, r, 0x00027790u);                                  /* 0x02778C jsr $27818(pc) */
    if (Kk_027818(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x027790 move.w #$1, -(a7) */
    push_long(m, r, 0x00027798u);                                  /* 0x027794 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027798:
    /* 0x027798 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x027798 addq.l #$2, a7 */
    {
        uint16_t d6w = (uint16_t)((uint16_t)r->d[6] - 2u);         /* 0x02779A subq.w #$2, d6 */
        r->d[6] = set_word(r->d[6], d6w);
        if ((int16_t)d6w >= 0) {                                   /* 0x02779C bpl.b $27748 */
            goto L_027748;
        }
    }
    r->a[1] = a6 - 0x80u;                                          /* 0x02779E lea.l -$80(a6), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[4] + 2u) << 6)); /* 0x0277A2..0x0277A6 */
    r->d[1] = 0x1Fu;                                               /* 0x0277A8 moveq #$1f, d1 */
    r->a[0] = rd32(m, r->a[4] + 4u);                               /* 0x0277AA movea.l $4(a4), a0 */
    r->d[6] = 0u;                                                  /* 0x0277AE moveq #$0, d6 */
L_0277B0:
    push_long(m, r, r->a[0]);                                      /* 0x0277B0 movem.l d0/a0, -(a7) */
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                /* 0x0277B4 move.w d6, d0 */
    push_long(m, r, 0x000277BCu);                                  /* 0x0277B6 jsr $6fc8a.l */
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    {
        uint16_t d0w = (uint16_t)((int16_t)r->d[0] >> 6);          /* 0x0277BC asr.w #$6, d0 */
        d0w = (uint16_t)(0u - d0w);                                /* 0x0277BE neg.w d0 */
        d0w = (uint16_t)(d0w + 0x0100u);                           /* 0x0277C0 addi.w #$100, d0 */
        if (d0w >= 0x00FFu) {                                      /* 0x0277C4..0x0277C8 cmpi.w #$ff, d0 ; bcs.b $277ce */
            d0w = 0x00FFu;                                         /* 0x0277CA move.w #$ff, d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);
        r->d[2] = set_word(r->d[2], d0w);                          /* 0x0277CE move.w d0, d2 */
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0277D0 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    push_long(m, r, 0x000277D8u);                                  /* 0x0277D4 jsr $2a0f2(pc) */
    if (Kk_02A0F2(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000277DCu);                                  /* 0x0277D8 jsr $27818(pc) */
    if (Kk_027818(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x0277DC move.w #$1, -(a7) */
    push_long(m, r, 0x000277E4u);                                  /* 0x0277E0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0277E4:
    r->a[7] += 2u;                                                 /* 0x0277E4 addq.l #$2, a7 */
    push_long(m, r, 0x000277EAu);                                  /* 0x0277E6 jsr $27818(pc) */
    if (Kk_027818(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x0277EA move.w #$1, -(a7) */
    push_long(m, r, 0x000277F2u);                                  /* 0x0277EE jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0277F2:
    r->a[7] += 2u;                                                 /* 0x0277F2 addq.l #$2, a7 */
    push_long(m, r, 0x000277F8u);                                  /* 0x0277F4 jsr $27818(pc) */
    if (Kk_027818(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x0277F8 move.w #$1, -(a7) */
    push_long(m, r, 0x00027800u);                                  /* 0x0277FC jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_027800:
    r->a[7] += 2u;                                                 /* 0x027800 addq.l #$2, a7 */
    {
        uint16_t d6w = (uint16_t)((uint16_t)r->d[6] + 2u);         /* 0x027802 addq.w #$2, d6 */
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w <= 0x0040u) {                                      /* 0x027804..0x027808 cmpi.w #$40, d6 ; bls.b $277b0 */
            goto L_0277B0;
        }
    }
    /* 0x02780A (no capture reaches it yet, not counted) */
    {
        uint16_t d0w = rd16(m, r->a[4]);                           /* 0x02780A move.w (a4), d0 */
        uint32_t addr = a5 + 0x40E4u + (uint32_t)(int32_t)(int16_t)d0w * 2u;
        r->d[0] = set_word(r->d[0], d0w);
        wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x20u));            /* 0x02780C bclr.b #$5, $40e4(a5, d0.w * 2) */
    }
    /* 0x027814 jsr $cfe.w (no capture reaches it yet, not counted; callee not in kk_auto.h) */
    return -1;
}
