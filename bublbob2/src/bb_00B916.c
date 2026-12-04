/* ROM 0x00B916: "stage over" coroutine half (resumed after a $A010 yield; the
 * `addq.l #2,a7` drops that yield's argument): clears A5+0x1FA, resets the
 * text/sound buffers (0x0EDD60, 0x045DD2, 0x0F456E), repaints the message block
 * (0x01C7AE, 0x01C6F2, 0x00D294, 0x00D486), resets the object list and the
 * split-screen words A5+0x49C/0x49E, rebuilds the display twice (0x006480 +
 * 0x017578(0x00BD88)) with colour 0x0D (0x01C78C) and a cleared 0x630000
 * buffer (0x00385A), then clears A5+0x20C8 via 0x0045B5C, zeroes A5+0x4A0 via
 * 0x0045AFA and returns (rts at 0x00B9C0).
 *
 * Capture note: 0x01C7AE yields ($A010) unless A5+0x344 is already set, which
 * would make the pair span frames and be dropped, so it was captured with
 * F3_POKE8=408344=01 (text already drawn); the repaint loop below is written
 * from the bytes and is not covered by a capture. */
#include "bb_auto.h"

/* ROM 0x00385A: zero the 0x4000 longs at 0x630000. */
static void h_00385A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00630000u;                  /* 0x00385E lea $630000.l,a0 */
    int i;

    for (i = 0x4000; i > 0; i--) {              /* 0x003864-0x00386C dbra */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    (void)r;
    r->a[7] += 4u;                              /* 0x003874 rts */
}

/* One `move.w #code,-(a7) ; move.w d0,-(a7) ; dc.w $a038` text-RAM service
 * (Line-A 0x0EA2BC -> 0x0EE180): returns the line-RAM cell in D0 and leaves
 * the two pushed words for the caller's `adda.w #4,a7`. */
static uint32_t text_cell(const f3mem_t *m, f3regs_t *r, uint32_t code, uint32_t row)
{
    uint32_t sv_a6 = r->a[6], frame, y, cell;

    push_word(m, r, (uint16_t)code);
    push_word(m, r, (uint16_t)row);
    y = r->a[7];
    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, 0u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                      /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    Bb_0EE180(m, r);
    cell = rd32(m, frame - 8u);                 /* 0x0EA2DC the cell 0x0EE180 stored at A6-8 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    r->d[0] = cell;
    return cell;
}

/* ROM 0x01C93C: clear the two message lines: the cell of message 0x201 (A0)
 * and 0x202 (A1), row = 16-word table 0x0064D4[A5-0x8000 word]; fill 0xE0
 * words of A0 with 0xFFFF and AND 0xE0 words of A1 with 0xFE00, then clear
 * A5+0x344. */
static void h_01C93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1, d0;
    int i;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C93C-0x01C940 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a0 = text_cell(m, r, 0x0201u, d0);           /* 0x01C948 */
    r->a[7] += 4u;                               /* 0x01C952 adda.w #4,a7 */
    r->a[0] = a0;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C958 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a1 = text_cell(m, r, 0x0202u, d0);           /* 0x01C964 */
    r->a[7] += 4u;                               /* 0x01C96E adda.w #4,a7 */
    r->a[1] = a1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu; /* 0x01C974 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {                 /* 0x01C978-0x01C980 dbra */
        wr16(m, a0, 0xFFFFu);
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u));
        a1 += 2u;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a5 + 0x0344u, 0u);                    /* 0x01C984 */
    r->a[7] += 4u;                               /* 0x01C988 rts */
}

/* ROM 0x01C7AE: repaint the message block: take the 0x201 line cell, then for
 * D7 = 0, 0xC, 0x18 ... < 0x114 copy words from the pair table at 0x01C82E
 * into the line (wrapping at column 0x27 into the following rows) and yield
 * through $A010 after each row, finally clear both lines (0x01C93C) and
 * A5+0x344. */
static void h_01C7AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, d0, d5, d6, d7;

    if (rd8(m, a5 + 0x0344u) != 0u)              /* 0x01C7AE tst.b ; 0x01C7B2 bne -> 0x1C824 */
        goto clear;
    wr8(m, a5 + 0x0344u, 0xFFu);                 /* 0x01C7B6 st.b */

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C7BA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a0 = text_cell(m, r, 0x0201u, d0);           /* 0x01C7C6 */
    r->a[7] += 4u;                               /* 0x01C7D0 adda.w #4,a7 */
    r->a[0] = a0;

    d7 = (r->d[7] & 0xFFFF0000u) | 0x0000u;      /* 0x01C7D6 moveq #$0,d7 */
    for (;;) {                                   /* 0x01C7D8 */
        d6 = (d7 & 0xFFFFu) - 0x27u;             /* 0x01C7D8-0x01C7DA subi.w #$27,d6 */
        d6 = (d6 & 0x8000u) ? (0xFFFF0000u | (d6 & 0xFFFFu)) : (d6 & 0xFFFFu);
        if ((int32_t)d6 < 0) {                   /* 0x01C7DE bpl */
            a1 = a0;                             /* 0x01C7E0 */
            a2 = 0x0001C82Eu;                    /* 0x01C7E2 lea $1c82e(pc),a2 */
            d6 = (uint32_t)(-(int32_t)d6);       /* 0x01C7E6 neg.w d6 */
            d6 &= 0xFFFFu;
            a2 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d6 * 2u; /* 0x01C7E8 */
            d5 = d7 & 0xFFFFu;                   /* 0x01C7EC move.w d7,d5 */
        } else {
            a1 = a0 + (uint32_t)(uint16_t)d6 * 2u; /* 0x01C7F0-0x01C7F2 */
            a2 = 0x0001C82Eu;                    /* 0x01C7F6 */
            d5 = 0x0027u;                        /* 0x01C7FA move.w #$27,d5 */
        }
        if ((d7 & 0xFFFFu) >= 0x00E0u) {         /* 0x01C7FE-0x01C802 bmi */
            d5 = 0x00ECu;                        /* 0x01C804 move.w #$ec,d5 */
            d5 = (d5 - (d6 & 0xFFFFu)) & 0xFFFFu; /* 0x01C808 sub.w d6,d5 */
        }
        for (;;) {                               /* 0x01C80A copy loop */
            wr16(m, a1, rd16(m, a2));            /* 0x01C80A move.w (a2)+,(a1)+ */
            a1 += 2u;
            a2 += 2u;
            d5 = (d5 - 1u) & 0xFFFFu;            /* 0x01C80C dbra d5 */
            if (d5 == 0xFFFFu)
                break;
        }
        push_word(m, r, 0x0001u);                /* 0x01C810 move.w #1,-(a7) */
        /* 0x01C814 dc.w $a010: yield (the capture resumes at 0x01C818) */
        r->a[7] += 2u;                           /* 0x01C818 addq.l #2,a7 */
        d7 = (d7 & 0xFFFF0000u) | (((d7 & 0xFFFFu) + 0x0Cu) & 0xFFFFu); /* 0x01C81A */
        if ((d7 & 0xFFFFu) >= 0x0114u)           /* 0x01C81E-0x01C822 bmi */
            break;
    }
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[1] = a1;
    r->a[2] = a2;

clear:
    push_long(m, r, 0x0001C828u);                /* 0x01C824 bsr.w $1c93c */
    h_01C93C(m, r);
    wr8(m, a5 + 0x0344u, 0u);                    /* 0x01C828 clr.b $344(a5) */
    r->a[7] += 4u;                               /* 0x01C82C rts */
}


/* ROM 0x00EDD60: copy the 0x50-byte table at 0x0EDD74 to A5-0x791C. */
static void h_0EDD60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x791Cu;            /* 0x0EDD60 */
    uint32_t a1 = 0x000EDD74u;                  /* 0x0EDD64 lea $edd74(pc),a1 */
    int i;

    r->d[1] = 0x0000004Fu;                      /* 0x0EDD6A moveq #$4f,d1 (clears the high word) */
    for (i = 0x50; i > 0; i--) {                /* 0x0EDD6C-0x0EDD6E dbra d1 */
        wr8(m, a0, rd8(m, a1));
        a0 += 1u;
        a1 += 1u;
    }
    r->d[1] = 0x0000FFFFu;                      /* dbra leaves the counter at -1 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x0EDD72 rts */
}

/* ROM 0x01C6F2: clear the 0xE0 words of message line 0x602 (cell from the
 * 16-word table 0x0064D4[A5-0x8000 word]) through the $A038 service. */
static void h_01C6F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, d0;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    int i;

    d0 = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C6FA-0x01C6FE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    a0 = text_cell(m, r, 0x0602u, d0);           /* 0x01C706 */
    r->a[7] += 4u;                               /* 0x01C710 adda.w #4,a7 */
    r->a[0] = a0;
    for (i = 0; i < 0xE0; i++) {                 /* 0x01C716-0x01C71A dbra d1 */
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    r->d[0] = sv_d0;                             /* 0x01C71E movem.l (a7)+,d0-d1/a0 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    (void)a0;
    (void)i;
    r->a[7] += 4u;                               /* 0x01C722 rts */
}

/* ROM 0x0F456E: sound volume update: volume = DPRAM 0xC00480 >> 1; for each of
 * the 5 channels x 8 sub-slots flush the pending record of A5+0x8E06 (word) /
 * A5+0x8DE7 (byte) through 0x0F4238; finally write volume*2 to 0xC00480. */
static int h_0F456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a1 = 0x00C00000u;                   /* 0x0F4572 lea $c00000.l,a1 */
    uint32_t d0, d1, d2, d3, d4, a2, a3;
    uint32_t sv[8];
    int i;

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2]; sv[3] = r->d[3];
    sv[4] = r->d[4]; sv[5] = r->a[0]; sv[6] = r->a[1]; sv[7] = r->a[2];
    r->a[7] = sp - 32u;                          /* 0x0F456E movem.l d0-d4/a0-a3,-(a7) */
    for (i = 0; i < 8; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    d1 = rd16(m, a1 + 0x0480u);                  /* 0x0F4578 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((d1 >> 1) & 0xFFFFu); /* 0x0F457C lsr.w #1 */
    r->d[1] = d1;
    /* 0x0F457E bra.w $f45ca */

    d2 = (r->d[2] & 0xFFFF0000u) | 0x0001u;      /* 0x0F45CA move.w #1,d2 */
    d4 = (r->d[4] & 0xFFFF0000u) | 0x0004u;      /* 0x0F45CE move.w #4,d4 */
    r->d[2] = d2; r->d[4] = d4;

    for (;;) {                                   /* 0x0F45D4 outer dbra d4 */
        d3 = (r->d[3] & 0xFFFF0000u) | 0x0001u;  /* 0x0F45D4 moveq #1,d3 */
        r->d[3] = d3;
        for (;;) {                               /* 0x0F45D6 inner */
            d0 = (d2 & 0xFFFFu) - 1u;            /* 0x0F45D6-0x0F45D8 subi.w #1,d0 */
            d0 = (d0 << 3) & 0xFFFFu;            /* 0x0F45DC asl.w #3,d0 */
            d0 = (d0 & 0xFF00u) | (((d0 & 0xFFu) + (d3 & 0xFFu)) & 0xFFu); /* 0x0F45DE add.b d3,d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            a3 = (uint32_t)((int32_t)(a5 - 0x71FAu) + (int32_t)(int16_t)(uint16_t)d0 * 2); /* 0x0F45E0 lea $8e06(a5,d0.w*2) (signed disp) */
            if (rd16(m, a3) != 0u) {             /* 0x0F45E6 tst.w (a3) ; 0x0F45E8 beq */
                a2 = (uint32_t)((int32_t)(a5 - 0x7219u) + (int32_t)(int16_t)(uint16_t)d0); /* 0x0F45EA lea $8de7(a5,d0.w) (signed disp) */
                d0 = rd8(m, a2);                 /* 0x0F45F0 move.b (a2),d0 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                if (d0 != 0u) {                  /* 0x0F45F2 beq */
                    wr16(m, a3, 0u);             /* 0x0F45F4 */
                    wr8(m, a2, 0u);              /* 0x0F45F6 */
                    a2 = a5 - 0x72C0u;           /* 0x0F45F8 */
                    wr16(m, a2, 0x058Fu);        /* 0x0F45FC */
                    wr8(m, a2 + 2u, (uint8_t)(d2 & 0xFFu)); /* 0x0F4600 */
                    wr8(m, a2 + 3u, (uint8_t)(d3 & 0xFFu)); /* 0x0F4602 */
                    wr8(m, a2 + 4u, (uint8_t)(d0 & 0xFFu)); /* 0x0F4604 */
                    push_long(m, r, 0x000F460Au); /* 0x0F4606 bsr.w $f4238 */
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);
                    r->a[1] = a1;
                    if (Bb_0F4238(m, r) < 0)
                        return -1;
                    d1 = (d1 & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
                    a1 = r->a[1];
                }
            }
            d3 = (d3 & 0xFFFF0000u) | (((d3 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x0F460A */
            r->d[3] = d3;
            if ((d3 & 0xFFFFu) > 0x0008u)         /* 0x0F460C-0x0F4610 bls */
                break;
        }
        d2 = (d2 & 0xFFFF0000u) | (((d2 & 0xFFFFu) + 1u) & 0xFFFFu); /* 0x0F4612 */
        r->d[2] = d2;
        d4 = (d4 - 1u) & 0xFFFFu;                 /* 0x0F4614 dbra d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
        if (d4 == 0xFFFFu)
            break;
    }

    d1 = (d1 & 0xFFFF0000u) | (((d1 & 0xFFFFu) + (d1 & 0xFFFFu)) & 0xFFFFu); /* 0x0F4618 */
    r->d[1] = d1;
    wr16(m, a1 + 0x0480u, (uint16_t)d1);          /* 0x0F461A */

    for (i = 0; i < 8; i++)                       /* 0x0F461E movem.l (a7)+ */
        sv[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->d[4] = sv[4]; r->a[0] = sv[5]; r->a[1] = sv[6]; r->a[2] = sv[7];
    r->a[7] = sp;
    r->a[7] += 4u;                                /* 0x0F4622 rts */
    return 0;
}

int Bb_00B916(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                               /* 0x00B916 addq.l #2,a7 */
    wr8(m, a5 + 0x01FAu, 0u);                    /* 0x00B918 */

    push_long(m, r, 0x0000B924u);                /* 0x00B91E jsr $edd60.l */
    h_0EDD60(m, r);

    push_long(m, r, 0x0000B92Au);                /* 0x00B924 jsr $45dd2.l */
    if (Bb_045DD2(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000B930u);                /* 0x00B92A jsr $f456e.l */
    if (h_0F456E(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000B936u);                /* 0x00B930 jsr $1c7ae.l */
    h_01C7AE(m, r);

    push_long(m, r, 0x0000B93Cu);                /* 0x00B936 jsr $1c6f2.l */
    h_01C6F2(m, r);

    push_long(m, r, 0x0000B940u);                /* 0x00B93C jsr $d294(pc) */
    if (Bb_00D294(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000B944u);                /* 0x00B940 bsr.w $d486 */
    if (Bb_00D486(m, r) < 0)
        return -1;

    wr32(m, a5 - 0x3280u, 0u);                   /* 0x00B944 */
    wr16(m, a5 + 0x049Cu, 0u);                   /* 0x00B94C */
    wr16(m, a5 + 0x049Eu, 0u);                   /* 0x00B952 */

    push_long(m, r, 0x0000B95Eu);                /* 0x00B958 jsr $6480.l */
    if (Bb_006480(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BD88u);                /* 0x00B95E pea.l $bd88(pc) */
    push_long(m, r, 0x0000B968u);                /* 0x00B962 jsr $17578.l */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x00B968 adda.w #4,a7 */

    push_word(m, r, 0x000Du);                    /* 0x00B96C move.w #$d,-(a7) */
    push_long(m, r, 0x0000B976u);                /* 0x00B970 jsr $1c78c.l */
    if (Bb_01C78C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                               /* 0x00B976 adda.w #2,a7 */

    push_long(m, r, 0x0000B980u);                /* 0x00B97A jsr $385a.l */
    h_00385A(m, r);

    push_long(m, r, 0x0000B986u);                /* 0x00B980 jsr $1b3e0.l */
    if (Bb_01B3E0(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000B98Cu);                /* 0x00B986 jsr $6480.l */
    if (Bb_006480(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BD88u);                /* 0x00B98C pea.l $bd88(pc) */
    push_long(m, r, 0x0000B996u);                /* 0x00B990 jsr $17578.l */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x00B996 adda.w #4,a7 */

    if (rd8(m, a5 + 0x021Cu) == 0u ||            /* 0x00B99A-0x00B9A6 */
        rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 + 0x20C8u, 0xFFFFu);          /* 0x00B9A8 */
        push_long(m, r, 0x0000B9B4u);            /* 0x00B9AE jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }

    wr16(m, a5 + 0x04A0u, 0u);                   /* 0x00B9B4 */
    push_long(m, r, 0x0000B9C0u);                /* 0x00B9BA jsr $45afa.l */
    if (Bb_045AFA(m, r) < 0)
        return -1;

    r->a[7] += 4u;                               /* 0x00B9C0 rts */
    return 0;
}
