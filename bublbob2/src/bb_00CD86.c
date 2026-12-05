/* ROM 0x00CD86: task-body step that ends a round-transition block. It yields
 * one frame (Line-A $A010), then - when A5+0x21C is clear or the mode byte
 * A5-0x326B is 2 - posts the pending music command 0xFFFF to A5+0x20C8 and
 * runs the music service 0x045B5C. Then it clears both message lines
 * (0x01C93C), clears A5+0x1FA, stops task slots 5 and 6 (Line-A $A042 ->
 * 0x0E975E), resets the message/object state (0x00E9DA, 0x00D486, 0x00D294),
 * sets text colour 0x0D (0x01C78C), clears the 0x630000 buffer (0x00385A),
 * clears the four text/line sections (0x01B3E0), clears the ten longs at
 * A5-0x7D84 (0x006480), clears the object arrays listed at 0x00BD88
 * (0x017578) and finally sets A5+0x1FA = 1.
 *
 * 0x00CD86 move.w #$1,-(a7) ; 0x00CD8A dc.w $a010 (yield: the harness accounts
 * the frame, nothing observable) ; 0x00CD8C nop ; 0x00CD8E addq.l #$2,a7
 * 0x00CD90 tst.b $21C(a5) ; beq 0x00CD9E ; 0x00CD96 cmpi.b #2,-$326B(a5) ;
 * bne 0x00CDAA ; 0x00CD9E move.w #$FFFF,$20C8(a5) ; jsr 0x045B5C ;
 * 0x00CDAA jsr 0x01C93C ; 0x00CDB0 move.b #0,$1FA(a5) ; 0x00CDB6/0x00CDBA
 * move.w #$5,-(a7) ; $A042 ; 0x00CDC0/0x00CDC4 move.w #$6,-(a7) ; $A042 ;
 * 0x00CDCA bsr 0x00E9DA ; 0x00CDCE bsr 0x00D486 ; 0x00CDD2 bsr 0x00D294 ;
 * 0x00CDD6 move.w #$D,-(a7) ; jsr 0x01C78C ; adda.w #2,a7 ; 0x00CDE4
 * jsr 0x00385A ; 0x00CDEA jsr 0x01B3E0 ; 0x00CDF0 jsr 0x006480 ;
 * 0x00CDF6 pea $00BD88 ; 0x00CDFA jsr 0x017578 ; adda.w #4,a7 ;
 * 0x00CE04 move.b #$1,$1FA(a5) ; 0x00CE0A rts
 *
 * functions.tsv lists the block as 44 bytes; the rts is at 0x00CE0A.
 *
 * Capture: a pair taken at 0x00CD86 itself crosses the $A010 frame (and so
 * carries a whole frame of the other tasks' writes), so the recorded capture
 * injects the call at 0x00CD90 - the instruction after `addq.l #$2,a7`, where
 * SP equals the routine's entry SP (the one-word push and the addq cancel) -
 * and closes at the return address:
 * F3_INJECT=00CD90 F3_INJECT_AT=01B6E0 F3_NOIRQ=1, state P_play2500: 4/4
 * pairs, all +0 frames. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service (opcode & 0x7F picks
 * the handler through the table at 0x0EA2E4; the pushed arguments stay on the
 * stack).  Same model as src/bb_0004BA.c. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0E9784: stop every task whose parent slot (byte +1 of its 0x10-byte
 * record) equals D0, walking the 16 records at A5-0x7FE4. */
static int h_0E9784(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0E975E: Line-A 0xA042 handler.  Stop task slot A6+0xC: if its record
 * has bit 7 set, deactivate it through 0xA013 (0x0E96A2) and then stop its
 * children (0x0E9784). */
static int h_0E975E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7FE4u;                 /* 0x0E9764 lea -$7fe4(a5),a0 */
    uint16_t d0;

    push_long(m, r, r->d[1]);                   /* 0x0E975E move.l d1,-(a7) */
    r->a[0] = a0;
    d0 = rd16(m, r->a[6] + 0x0Cu);              /* 0x0E9760 move.w $c(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(uint16_t)(d0 << 4); /* 0x0E9768/0x0E976A */
    if ((rd8(m, a0 + (uint16_t)(uint16_t)(d0 << 4)) & 0x80u) != 0u) { /* 0x0E976C btst #7 */
        push_word(m, r, d0);                    /* 0x0E9774 move.w d0,-(a7) */
        if (line_a(m, r, 0x000E9776u, 0xA013u, Bb_0E96A2) < 0) /* 0x0E9776 dc.w $a013 */
            return -1;
        r->a[7] += 2u;                          /* 0x0E977A addq.l #2,a7 */
        push_long(m, r, 0x000E9780u);           /* 0x0E977C bsr.w $e9784 */
        if (h_0E9784(m, r) < 0)
            return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0E9780 move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0E9782 rts */
    return 0;
}

static int h_0E9784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint8_t d2 = 0;

    r->a[7] -= 8u;                              /* 0x0E9784 movem.l d1-d2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    r->d[2] = 0u;                               /* 0x0E9788 moveq #$0,d2 */
    r->d[1] = 0x0000000Fu;                      /* 0x0E978A moveq #$f,d1 */
    for (unsigned i = 0; i < 16u; ++i) {
        if ((uint8_t)d0 == rd8(m, a0 + 1u)) {   /* 0x0E978C cmp.b $1(a0),d0 */
            push_word(m, r, d2);                /* 0x0E9792 move.w d2,-(a7) */
            if (line_a(m, r, 0x000E9794u, 0xA042u, h_0E975E) < 0) /* 0x0E9794 */
                return -1;
            r->a[7] += 2u;                      /* 0x0E9798 addq.l #2,a7 */
        }
        d2++;                                   /* 0x0E979A addq.b #1,d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
        a0 += 0x10u;                            /* 0x0E979C adda.w #$10,a0 */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu; /* 0x0E97A0 dbra d1 */
    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7] + 4u);            /* 0x0E97A4 movem.l (a7)+,d1-d2 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->a[7] += 4u;                              /* 0x0E97A8 rts */
    return 0;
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

/* ROM 0x00385A: clear 0x4000 longs at 0x630000 (above the 0x610000-0x62FFFF
 * gfx window).  D0/D1/A0 are saved by movem and restored, so the routine
 * leaves every register unchanged. */
static void h_00385A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    const uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    uint32_t a0 = 0x00630000u;                  /* 0x00385E lea $630000.l,a0 */
    int i;

    for (i = 0x4000; i > 0; i--) {              /* 0x003864-0x00386C dbra d0 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    r->d[0] = sv_d0;                            /* 0x003870 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                          /* 0x003874 rts */
}

int Bb_00CD86(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_word(m, r, 1u);                        /* 0x00CD86 move.w #$1,-(a7) */
    /* 0x00CD8A dc.w $a010 -> 0x0E9716: task yield for one frame; the harness
     * accounts the frame and nothing observable happens before the trap. */
    r->a[7] += 2u;                              /* 0x00CD8E addq.l #$2,a7 (0x00CD8C nop) */

    /* A5+0x21C is 0 in every capture, so only this music branch is exercised;
     * the `A5+0x21C != 0 and mode != 2` skip (0x00CD96/0x00CD9C bne to 0x00CDAA)
     * is no capture reaches it yet, not counted. */
    if (rd8(m, a5 + 0x021Cu) == 0u ||           /* 0x00CD90 tst.b ; 0x00CD94 beq */
        rd8(m, a5 - 0x326Bu) == 2u) {           /* 0x00CD96 cmpi.b #2 ; 0x00CD9C bne */
        wr16(m, a5 + 0x20C8u, 0xFFFFu);         /* 0x00CD9E move.w #$ffff,$20c8(a5) */
        push_long(m, r, 0x0000CDAAu);           /* 0x00CDA4 jsr $45b5c.l */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }

    push_long(m, r, 0x0000CDB0u);               /* 0x00CDAA jsr $1c93c.l */
    h_01C93C(m, r);

    wr8(m, a5 + 0x01FAu, 0u);                   /* 0x00CDB0 move.b #$0,$1fa(a5) */

    push_word(m, r, 5u);                        /* 0x00CDB6 move.w #$5,-(a7) */
    if (line_a(m, r, 0x0000CDBCu, 0xA042u, h_0E975E) < 0) /* 0x00CDBA dc.w $a042 */
        return -1;
    r->a[7] += 2u;                              /* 0x00CDBE addq.l #$2,a7 */

    push_word(m, r, 6u);                        /* 0x00CDC0 move.w #$6,-(a7) */
    if (line_a(m, r, 0x0000CDC6u, 0xA042u, h_0E975E) < 0) /* 0x00CDC4 dc.w $a042 */
        return -1;
    r->a[7] += 2u;                              /* 0x00CDC8 addq.l #$2,a7 */

    push_long(m, r, 0x0000CDCEu);               /* 0x00CDCA bsr.w $e9da */
    if (Bb_00E9DA(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000CDD2u);               /* 0x00CDCE bsr.w $d486 */
    if (Bb_00D486(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000CDD6u);               /* 0x00CDD2 bsr.w $d294 */
    if (Bb_00D294(m, r) < 0)
        return -1;

    push_word(m, r, 0x000Du);                   /* 0x00CDD6 move.w #$d,-(a7) */
    push_long(m, r, 0x0000CDE0u);               /* 0x00CDDA jsr $1c78c.l */
    if (Bb_01C78C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                              /* 0x00CDE0 adda.w #$2,a7 */

    push_long(m, r, 0x0000CDEAu);               /* 0x00CDE4 jsr $385a.l */
    h_00385A(m, r);

    push_long(m, r, 0x0000CDF0u);               /* 0x00CDEA jsr $1b3e0.l */
    if (Bb_01B3E0(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000CDF6u);               /* 0x00CDF0 jsr $6480.l */
    if (Bb_006480(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000BD88u);               /* 0x00CDF6 pea.l $bd88(pc) */
    push_long(m, r, 0x0000CE00u);               /* 0x00CDFA jsr $17578.l */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x00CE00 adda.w #$4,a7 */

    wr8(m, a5 + 0x01FAu, 1u);                   /* 0x00CE04 move.b #$1,$1fa(a5) */

    r->a[7] += 4u;                              /* 0x00CE0A rts */
    return 0;
}
