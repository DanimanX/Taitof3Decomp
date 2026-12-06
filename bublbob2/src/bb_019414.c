/* ROM 0x019414: per-player sprite/animation updater. For each of the two
 * players (objects 0x404948 + 0x80, state bytes A5-0x3280) whose state byte
 * is 2 it picks the colour slot for +0x7A out of 0x1773A, runs one of four
 * animation branches (hit flag A5+0x20B, A5+0x1B0, the A5+0xF8/A5+0x1E2
 * frame tick) that add the per-animation deltas 0x1A08C/0x1A08D/0x1A08E
 * (stride 4, indexed by +0x6E + +0x66) to the sprite-frame bytes
 * A5+0x262/0x25A/0x252, then queues a Line-A 0xA01F DMA job (0x0EA2BC ->
 * Bb_0ED85C) from the sprite table at 0x195EC/0x195F4 + the 0x196F4 offset.
 * d0-d4/a0-a4 are saved on entry and restored.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting); Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM.
 */

#include "bb_auto.h"

static int s_019414(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 0x28u;
    uint32_t a5 = 0x408000u;
    uint32_t a0 = a5 - 0x36B8u;        /* 0x404948: player objects */
    uint32_t a1 = a5 - 0x3280u;        /* 0x404D80: player state bytes */
    uint32_t a2 = 0x445004u;
    uint32_t d0, d1 = (r->d[1] & 0xFFFF0000u) | 0x00000001u, d2 = 0x00000000u, d3, d4;
    /* 0x019414 movem.l d0-d4/a0-a4,-(a7) (saved by the Bb_ wrapper above) */
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_d3 = r->d[3], sv_d4 = r->d[4];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t sv_a3 = r->a[3], sv_a4 = r->a[4];
    uint32_t d3x4, d2w, d3w;

    r->a[7] = sp - 0x28u;
    d2w = (uint32_t)(int32_t)(int16_t)(uint16_t)d2;
    for (;;) {
        /* 0x01942C cmpi.b #$2,(a1)+ ; 0x019430 bne.w 0x195C8 */
        if (rd8(m, a1) != 2u) {
            a1 += 1u;
            goto next_player;
        }
        a1 += 1u;
        /* 0x019434 move.w $6e(a0),d3 ; 0x019438 add.w $66(a0),d3 */
        d3 = (uint16_t)(rd16(m, a0 + 0x6Eu) + rd16(m, a0 + 0x66u));
        d3w = (uint32_t)(int32_t)(int16_t)(uint16_t)d3;
        d3x4 = d3w * 4u;
        /* 0x01943C move.w $7a(a0),d0 ; 0x019440 move.b tbl,$e(a0) */
        d0 = rd16(m, a0 + 0x7Au);
        wr8(m, a0 + 0x0Eu, rd8(m, 0x1773Au + (uint32_t)(int32_t)(int16_t)(uint16_t)d0));
        /* 0x01944A tst.b $20b(a5) ; 0x01944E beq.b 0x19486 */
        if (rd8(m, a5 + 0x20Bu) != 0u) {
            /* 0x019450 cmpi.b #$2,-$326b(a5) ; 0x019456 bne.b 0x19486 */
            if (rd8(m, a5 - 0x326Bu) != 2u)
                goto branch_b;
            /* 0x019458 move.b #$6,$266(a5,d2.w) */
            wr8(m, a5 + 0x266u + d2, 6u);
            /* 0x019460 move.b $25a(a5,d2.w),d4 ; 0x019466 add.b tbl,d4 */
            d4 = (uint32_t)rd8(m, a5 + 0x25Au + d2) +
                 rd8(m, 0x1A08Du + d3x4);
            /* 0x01946C move.b d4,$25e(a5,d2.w) */
            wr8(m, a5 + 0x25Eu + d2, (uint8_t)d4);
            /* 0x019472 move.b #$6,$256(a5,d2.w) */
            wr8(m, a5 + 0x256u + d2, 6u);
            /* 0x01947A move.b #$1,$24e(a5,d2.w) */
            wr8(m, a5 + 0x24Eu + d2, 1u);
            /* 0x019482 bra.w 0x19568 */
            goto l_19568;
        }
    branch_b:
        /* 0x019486 tst.w $1b0(a5) ; 0x01948A beq.b 0x194d6 */
        if (rd16(m, a5 + 0x1B0u) == 0u)
            goto branch_c;
        /* 0x01948C move.b #$6,$266(a5,d2.w) */
        wr8(m, a5 + 0x266u + d2, 6u);
        /* 0x019494 move.b $25a(a5,d2.w),d4 ; 0x01949A add.b tbl,d4 */
        d4 = (uint32_t)rd8(m, a5 + 0x25Au + d2) + rd8(m, 0x1A08Du + d3x4);
        /* 0x0194A0 move.b d4,$25e(a5,d2.w) */
        wr8(m, a5 + 0x25Eu + d2, (uint8_t)d4);
        /* 0x0194A6 move.b $252(a5,d2.w),d4 ; 0x0194AC add.b tbl,d4 */
        d4 = (uint32_t)rd8(m, a5 + 0x252u + d2) + rd8(m, 0x1A08Eu + d3x4);
        /* 0x0194B2 move.b d4,$256(a5,d2.w) */
        wr8(m, a5 + 0x256u + d2, (uint8_t)d4);
        /* 0x0194B8 move.b $24a(a5,d2.w),$24e(a5,d2.w) */
        wr8(m, a5 + 0x24Eu + d2, rd8(m, a5 + 0x24Au + d2));
        /* 0x0194C2 btst.b #$0,-$7ffd(a5) ; 0x0194C8 beq.w 0x19568 */
        if (!(rd8(m, a5 - 0x7FFDu) & 0x01u))
            goto l_19568;
        /* 0x0194CC move.b #$b2,$e(a0) */
        wr8(m, a0 + 0x0Eu, 0xB2u);
        /* 0x0194D2 bra.w 0x19568 */
        goto l_19568;
    branch_c:
        /* 0x0194D6 move.w $f8(a5),d0 ; 0x0194DA cmp.w $1e2(a5),d0 */
        d0 = rd16(m, a5 + 0xF8u);
        if ((int16_t)(uint16_t)d0 != (int16_t)rd16(m, a5 + 0x1E2u))
            goto branch_d;
        /* 0x0194E0 cmpi.w #$1,$6c(a0) ; 0x0194E6 bmi.b 0x19528 */
        if ((int16_t)rd16(m, a0 + 0x6Cu) < 1)
            goto branch_d;
        /* 0x0194E8 move.b $262(a5,d2.w),d4 ; 0x0194EE add.b tbl,d4 */
        d4 = (uint32_t)rd8(m, a5 + 0x262u + d2) + rd8(m, 0x1A08Cu + d3x4);
        /* 0x0194F4 move.b d4,$266(a5,d2.w) */
        wr8(m, a5 + 0x266u + d2, (uint8_t)d4);
        /* 0x0194FA move.b $25a(a5,d2.w),d4 ; 0x019500 add.b tbl,d4 */
        d4 = (uint32_t)rd8(m, a5 + 0x25Au + d2) + rd8(m, 0x1A08Du + d3x4);
        /* 0x019506 move.b d4,$25e(a5,d2.w) */
        wr8(m, a5 + 0x25Eu + d2, (uint8_t)d4);
        /* 0x01950C move.b $252(a5,d2.w),d4 ; 0x019512 add.b tbl,d4 */
        d4 = (uint32_t)rd8(m, a5 + 0x252u + d2) + rd8(m, 0x1A08Eu + d3x4);
        /* 0x019518 move.b d4,$256(a5,d2.w) */
        wr8(m, a5 + 0x256u + d2, (uint8_t)d4);
        /* 0x01951E move.b #$1,$24e(a5,d2.w) */
        wr8(m, a5 + 0x24Eu + d2, 1u);
        /* 0x019526 bra.b 0x19568 */
        goto l_19568;
    branch_d:
        /* 0x019528 ... 0x01955E: the plain (no frame-tick) animation step */
        d4 = (uint32_t)rd8(m, a5 + 0x262u + d2) + rd8(m, 0x1A08Cu + d3x4);
        wr8(m, a5 + 0x266u + d2, (uint8_t)d4);              /* 0x019534 */
        d4 = (uint32_t)rd8(m, a5 + 0x25Au + d2) + rd8(m, 0x1A08Du + d3x4);
        wr8(m, a5 + 0x25Eu + d2, (uint8_t)d4);              /* 0x019546 */
        d4 = (uint32_t)rd8(m, a5 + 0x252u + d2) + rd8(m, 0x1A08Eu + d3x4);
        wr8(m, a5 + 0x256u + d2, (uint8_t)d4);              /* 0x019558 */
        wr8(m, a5 + 0x24Eu + d2, rd8(m, a5 + 0x24Au + d2)); /* 0x01955E */
    l_19568:
        /* 0x019568 move.w d3,d4 ; 0x01956A lsl.w #$4,d4 */
        d4 = (uint16_t)(d3 << 4);
        /* 0x01956C move.b #$0,$286(a5,d2.w) */
        wr8(m, a5 + 0x286u + d2, 0u);
        /* 0x019574 lea.l 0x195F4(pc,d4.w),a3 */
        {
            uint32_t a3 = 0x195F4u + (uint32_t)(int32_t)(int16_t)(uint16_t)d4;
            uint32_t a4;
            /* 0x01957A movea.l 0x195EC(pc,d2.w*4),a4 */
            a4 = rd32(m, 0x195ECu + d2w * 4u);
            /* 0x019580 adda.w 0x196F4(pc,d3.w*2),a4 */
            a4 += (uint32_t)(int32_t)(int16_t)rd16(m, 0x196F4u + d3w * 2u);
            /* 0x019586 tst.b $21e8(a5,d2.w) ; 0x01958C beq.b 0x195a4 */
            if (rd8(m, a5 + 0x21E8u + d2) != 0u) {
                /* 0x01958E move.b 0x195DC(pc,d3.w),$286(a5,d2.w) */
                wr8(m, a5 + 0x286u + d2, rd8(m, 0x195DCu + d3w));
                /* 0x019598 btst.b #$0,-$7ffd(a5) ; 0x01959E beq.b 0x195a4 */
                if (rd8(m, a5 - 0x7FFDu) & 0x01u)
                    a3 += 8u;                                   /* 0x0195A0 */
            }
            /* 0x0195A4 movem.l d1-d2/a0/a2,-(a7) ; 0x0195A8 pea.l (a3) */
            {
                uint32_t sv6 = r->a[6], frame_a6;
                uint32_t args = r->a[7], base;
                uint32_t d1_l = (r->d[1] & 0xFFFF0000u) | (uint16_t)d1;

                /* 0x0195A4 movem.l d1-d2/a0/a2,-(a7) */
                r->a[7] = args - 0x10u;
                base = r->a[7];
                wr32(m, base + 0x0u, d1_l);
                wr32(m, base + 0x4u, d2);
                wr32(m, base + 0x8u, a0);
                wr32(m, base + 0xCu, a2);

                push_long(m, r, a3);                    /* 0x0195A8 */
                push_long(m, r, a4);                    /* 0x0195AA */
                push_word(m, r, 2u);                    /* 0x0195AC */
                push_word(m, r, 4u);                    /* 0x0195B0 */
                push_word(m, r, 4u);                    /* 0x0195B4 */
                push_word(m, r, 4u);                    /* 0x0195B8 */
                /* 0x0195BC dc.w $a01f -> 0x0EA2BC Line-A handler: the CPU
                 * stacks SR, the PC after the opcode and format $28; 0x0EA2BC
                 * then rewrites the stacked PC to opcode+4 (0x0EA2CC). */
                r->a[7] -= 8u;
                wr16(m, r->a[7] + 0u, 0x2000u);
                wr32(m, r->a[7] + 2u, 0x000195BEu);
                wr16(m, r->a[7] + 6u, 0x0028u);
                push_long(m, r, sv6);                   /* 0x0EA2BC link.w a6,#0 */
                frame_a6 = r->a[7];
                r->a[6] = frame_a6;
                r->a[7] -= 8u;                          /* 0x0EA2C0 movem.l d0/a0,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, a0);              /* 0x0EA2C0 movem.l d0/a0 */
                wr32(m, frame_a6 + 6u, 0x000195C0u);    /* 0x0EA2C4-0x0EA2CC resume PC */
                push_long(m, r, 0x000EA2DAu);           /* 0x0EA2D4 jsr 0x0ED85C */
                if (Bb_0ED85C(m, r) < 0)
                    return -1;
                r->a[6] = rd32(m, frame_a6);            /* 0x0EA2E0 unlk ; rte */
                r->a[7] = base;                         /* 0x0195C0 adda.w #$10,a7 */
                /* 0x0195C4 movem.l (a7)+,d1-d2/a0/a2 */
                d1 = rd32(m, base + 0x0u);
                d2 = rd32(m, base + 0x4u);
                a0 = rd32(m, base + 0x8u);
                a2 = rd32(m, base + 0xCu);
                r->a[7] = args;
            }
        }
    next_player:
        /* 0x0195C8 addq.l #$1,d2 */
        d2 += 1u;
        d2w = (uint32_t)(int32_t)(int16_t)(uint16_t)d2;
        /* 0x0195CA lea.l $80(a0),a0 ; 0x0195CE adda.w #$100,a2 */
        a0 += 0x80u;
        a2 += 0x100u;
        /* 0x0195D2 dbra d1,0x1942C */
        d1 = ((d1 - 1u) & 0xFFFFu) | (d1 & 0xFFFF0000u);
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }
    /* 0x0195D6 movem.l (a7)+,d0-d4/a0-a4 */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->d[4] = sv_d4;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
    r->a[3] = sv_a3;
    r->a[4] = sv_a4;
    r->a[7] = sp + 4u;                                  /* 0x0195DA rts */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d4/a0-a4 at entry (movem.l d0-d4/a0-a4,-(a7))
 * and pops it before the rts; the body is s_019414 (unchanged translation). */
int Bb_019414(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x28u;                    /* movem.l d0-d4/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->d[3]);
    wr32(m, r->a[7] + 0x10u, r->d[4]);
    wr32(m, r->a[7] + 0x14u, r->a[0]);
    wr32(m, r->a[7] + 0x18u, r->a[1]);
    wr32(m, r->a[7] + 0x1Cu, r->a[2]);
    wr32(m, r->a[7] + 0x20u, r->a[3]);
    wr32(m, r->a[7] + 0x24u, r->a[4]);
    rc = s_019414(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
