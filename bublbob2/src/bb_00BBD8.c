/* ROM 0x00BBD8: resumes the stage-clear sequence after the $A011 yield at
 * 0x00BBD4 (the `addq.l #8,a7` here drops that call's 8 argument bytes).
 * D7 >= 0 means the caller loops back to 0x00BBB0 (not decompiled here), so
 * this half only runs for D7 < 0: it repaints the title/message block
 * (0x01C7AE through the $A038 text service), clears A5+0x2A2, sets the text
 * colour 0x0D (0x01C78C), clears the 0x630000 line buffer (0x00385A), rebuilds
 * the object list (0x01B3E0, 0x006480) and installs the script at 0x00BD88
 * (0x017578), then yields with argument 1 through $A010 at 0x00BC1C. */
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

int Bb_00BBD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 8u;                               /* 0x00BBD8 addq.l #8,a7 */

    if ((r->d[7] & 0x8000u) == 0u)               /* 0x00BBDA tst.w d7 ; 0x00BBDC bpl $bbb0 */
        return -1;                               /* the 0x00BBB0 loop above is not decompiled */

    push_long(m, r, 0x0000BBE4u);                /* 0x00BBDE jsr $1c7ae.l */
    if (0) return -1;
    h_01C7AE(m, r);

    wr8(m, a5 + 0x02A2u, 0u);                    /* 0x00BBE4 move.b #0,$2a2(a5) */

    push_word(m, r, 0x000Du);                    /* 0x00BBEA move.w #$d,-(a7) */
    push_long(m, r, 0x0000BBF4u);                /* 0x00BBEE jsr $1c78c.l */
    Bb_01C78C(m, r);
    r->a[7] += 2u;                               /* 0x00BBF4 adda.w #2,a7 */

    push_long(m, r, 0x0000BBFEu);                /* 0x00BBF8 jsr $385a.l */
    h_00385A(m, r);

    push_long(m, r, 0x0000BC04u);                /* 0x00BBFE jsr $1b3e0.l */
    if (Bb_01B3E0(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000BC0Au);                /* 0x00BC04 jsr $6480.l */
    if (Bb_006480(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000BD88u);                /* 0x00BC0A pea.l $bd88(pc) */
    push_long(m, r, 0x0000BC14u);                /* 0x00BC0E jsr $17578.l */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x00BC14 adda.w #4,a7 */

    push_word(m, r, 0x0001u);                    /* 0x00BC18 move.w #1,-(a7) */
    /* 0x00BC1C dc.w $a010: task yield, the captured segment ends here */
    return 0;
}
