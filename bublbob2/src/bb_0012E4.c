/* ROM 0x0012E4: start the "insert coin" text task, then repaint and exit:
 *
 *   0012E4  addq.l #$2,a7                 drop the yield word
 *   0012E6  jsr $1c7ae.l                  text loop (one 0x0C-row strip per frame)
 *   0012EC  bsr.w $12f4                   (repaint, only after the loop)
 *   0012F0  dc.w $a012                    task exit
 *
 * 0x1C7AE stops itself when the "message shown" byte A5+0x344 is set; else it
 * sets that byte, resolves the text row 0x201 of the current screen mode
 * through Line-A $A038 (0x0EE180), copies one strip of the 0x1C82E table into
 * it and yields the task through Line-A $A010 (0x1C814). 23 strips later
 * (D7 = 0, 0x0C, ... 0x10C) it runs 0x1C93C, clears A5+0x344 and returns.
 *
 * PREFIX ONLY: the capture (injected call, exit PC 0x1C814, the first $A010
 * yield) observes the first strip only, so the call ends at that yield
 * (SP = entry SP - 4) and 0x1C818 onwards (the rest of the loop, 0x1C824's
 * 0x1C93C path, the 0x0012EC repaint and the $A012 exit) is not reached. The
 * post registers are D0/A0 = the row address 0x62623E, A1 = 0x626240 after the
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * one copied word, A2 = 0x1C87E, D5 = 0xFFFF (dbra), D6 = 0x27, D7 = 0. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038: the column is at A6+0xC, the row at
 * A6+0xE; 0x0EE180 returns the text RAM address in D0 and in the A6-8 slot. */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, 0x2704u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                     /* 0x0EA2D0 andi.w #$7f,d0 */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr 0x0EE180 */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = args_sp;
    return 0;
}

/* ROM 0x1C7AE: one strip of the "insert coin" text, then the $A010 yield. */
static int sub_1C7AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, args_sp, d0;
    uint16_t d5, d6, d7;

    if (rd8(m, a5 + 0x344u) != 0u)             /* 0x1C7AE ; 0x1C7B2 bne.w $1c824 */
        return -1;                             /* 0x1C824 (bsr $1c93c) not captured */
    wr8(m, a5 + 0x344u, 0xFFu);                /* 0x1C7B6 st.b $344(a5) */

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);        /* 0x1C7BA */
    d0 = (d0 & 0xFFFF0000u)
       | rd16(m, 0x0064D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x1C7BE */
    r->d[0] = d0;
    push_word(m, r, 0x0201u);                  /* 0x1C7C6 move.w #$201,-(a7) */
    push_word(m, r, (uint16_t)d0);             /* 0x1C7CA move.w d0,-(a7) */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x01C7D0u, args_sp) < 0) /* 0x1C7CC dc.w $a038 */
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x1C7D0 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x1C7D4 movea.l d0,a0 */
    d7 = 0u;                                   /* 0x1C7D6 moveq #$0,d7 */
    r->d[7] = 0u;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d7;    /* 0x1C7D8 move.w d7,d6 */
    d6 = (uint16_t)(d7 - 0x27u);               /* 0x1C7DA subi.w #$27,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    if ((int16_t)d6 >= 0) {                    /* 0x1C7DE bpl.b $1c7f0 */
        a1 = a0;                               /* 0x1C7F0 */
        a1 = (uint32_t)((int32_t)a1 + (int32_t)(int16_t)d6 * 2);     /* 0x1C7F2 */
        a2 = 0x0001C82Eu;                      /* 0x1C7F6 */
        d5 = 0x0027u;                          /* 0x1C7FA */
    } else {
        a1 = a0;                               /* 0x1C7E0 */
        a2 = 0x0001C82Eu;                      /* 0x1C7E2 */
        d6 = (uint16_t)-d6;                    /* 0x1C7E6 neg.w d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
        a2 = (uint32_t)((int32_t)a2 + (int32_t)(int16_t)d6 * 2);     /* 0x1C7E8 */
        d5 = d7;                               /* 0x1C7EC move.w d7,d5 */
    }
    if ((int16_t)d7 >= 0x00E0) {               /* 0x1C7FE cmpi.w #$e0,d7 ; bmi */
        d5 = 0x00ECu;                          /* 0x1C804 move.w #$ec,d5 */
        d5 = (uint16_t)(d5 - d6);              /* 0x1C808 sub.w d6,d5 */
    }
    for (;;) {                                 /* 0x1C80A move.w (a2)+,(a1)+ ; dbra d5 */
        wr16(m, a1, rd16(m, a2));
        a2 += 2u;
        a1 += 2u;
        d5 = (uint16_t)(d5 - 1u);
        if (d5 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    push_word(m, r, 1u);                       /* 0x1C810 move.w #$1,-(a7) */
    /* 0x1C814 dc.w $a010 -> 0x0E9716: yield; 0x1C818 resumes on a later frame
     * with addq.l #$2,a7 ; addi.w #$c,d7 ; cmpi.w #$114,d7 ; bmi $1c7d8. */
    return 0;
}

int Bb_0012E4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x0012E4 addq.l #$2,a7 */
    push_long(m, r, 0x000012ECu);              /* 0x0012E6 jsr $1c7ae.l */
    if (sub_1C7AE(m, r) < 0)
        return -1;
    /* 0x0012EC bsr $12f4 ; 0x0012F0 dc.w $a012: no capture reaches them (the
     * text loop yields first). */
    return 0;
}
