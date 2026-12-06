/* ROM 0x017648: (re)initialise the two player objects at A5-0x36B8 (0x404948):
 * for each player slot whose state byte A5-0x3280+p is 2, clear the object,
 * set it up from the per-character tables (x/y at 0x1772A/0x1772C, controller
 * record at 0x17732, sprite bank byte at 0x1773A), queue its palette via
 * 0x019852 and arm the per-character object script: A0+0x22 / A0+0x32 from
 * the table at 0x1773C/0x17740, whose first long is a code pointer; a null
 * pointer just skips the call.
 *
 * Fixed (full-register check): the routine opens with movem.l d0-d3/d7/a0/a3/a4
 * and closes with the matching movem.l (a7)+, so D0-D3, D7, A0, A3 and A4 must
 * be written back with their entry values (D2/D3 were left at the loop's).
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting); Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM; 0x019852 helper now writes its movem/pea/word pushes.
 */

#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C)
 * for player slot arg2 (dest 0x445000 + (arg2<<8)) and palette arg1
 * (src 0x01988C + (arg1<<7)). Preserves all registers except SP (+4). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8); /* 0x019856-0x01985A */
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7); /* 0x01985C-0x019860 */
    uint32_t frame_a6;

    r->a[7] = sp - 8u;                             /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    push_long(m, r, 0x0001988Cu + SX(w1));          /* 0x019862 pea.l $1988c(pc,d1.w) */
    push_long(m, r, 0x00445000u + SX(w0));          /* 0x019866 pea.l $445000(d0.w) */
    push_word(m, r, 0x0020u);                       /* 0x01986E */
    push_word(m, r, 0x0004u);                       /* 0x019872 */
    push_word(m, r, 0x0004u);                       /* 0x019876 */
    push_word(m, r, 0x0004u);                       /* 0x01987A */
    r->a[7] -= 8u;                                  /* 0x01987E Line-A $A01F frame */
    wr16(m, r->a[7] + 0u, 0x2700u);                 /* SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, 0x00019882u);             /* PC after the opcode (0x0EA2CC) */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                         /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                  /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);                   /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->a[6] = rd32(m, frame_a6);                    /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp - 8u;                              /* 0x019882 adda.w #$10,a7 */
    sv_d0 = rd32(m, r->a[7] + 0u);                  /* 0x019886 movem.l (a7)+,d0-d1 */
    sv_d1 = rd32(m, r->a[7] + 4u);
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                              /* 0x01988A rts */
    return 0;
}

static int s_017648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t sv_d7 = r->d[7], sv_a0 = r->a[0], sv_a3 = r->a[3], sv_a4 = r->a[4];
    uint32_t a0 = a5 - 0x36B8u;                     /* 0x01764C lea */
    uint16_t d1 = 1u, d3 = 0u, d2;
    int16_t counter = (int16_t)d1;

    r->a[0] = a0;
    do {
        wr16(m, a0 + 0x7Au, d3);                    /* 0x017656 */
        if (rd8(m, a5 - 0x3280u + SX(d3)) == 2u) {  /* 0x01765A cmpi.b #2,$CD80(a5,d3.w) */
            wr32(m, a0, 0u);                        /* 0x017666 */
            wr8(m, a0 + 0x0Fu, 0u);                 /* 0x01766C */
            wr8(m, a0, 0x84u);                      /* 0x017672 */
            wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x02u) | ((d3 & 1u) << 1))); /* 0x017676 bfins {6:1} */
            wr8(m, a0 + 3u, (uint8_t)((rd8(m, a0 + 3u) & ~0x01u) | (d3 & 1u))); /* 0x01767A bfins {7:1} */
            wr16(m, a0 + 6u, rd16(m, 0x0001772Au + SX(d3) * 4u));  /* 0x017680 */
            wr16(m, a0 + 0x0Au, rd16(m, 0x0001772Cu + SX(d3) * 4u)); /* 0x017688 */
            wr32(m, a0 + 0x1Au, rd32(m, a0 + 6u));  /* 0x017690 */
            wr32(m, a0 + 0x1Eu, rd32(m, a0 + 0x0Au)); /* 0x017696 */
            wr32(m, a0 + 0x7Cu, rd32(m, 0x00017732u + SX(d3) * 4u)); /* 0x01769C */
            wr16(m, a0 + 0x10u, 0u);                /* 0x0176A4 */
            wr16(m, a0 + 0x12u, 0x0200u);           /* 0x0176AA */
            wr32(m, a0 + 0x40u, 0u);                /* 0x0176B0 */
            wr16(m, a0 + 0x18u, 0x191Fu);           /* 0x0176B8 */
            wr16(m, a0 + 4u, 0u);                   /* 0x0176BE */
            wr8(m, a0 + 0x50u, 0xFFu);              /* 0x0176C4 st.b */
            wr8(m, a5 + 0x0276u + SX(d3), 0u);      /* 0x0176C8 */
            wr8(m, a0 + 0x0Eu, rd8(m, 0x0001773Au + SX(d3))); /* 0x0176D0 */
            d2 = (uint16_t)(rd16(m, a0 + 0x6Eu) + rd16(m, a0 + 0x66u)); /* 0x0176D8-0x0176DC */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)counter; /* dbra d1 counter */
            push_word(m, r, d3);                    /* 0x0176E0 */
            push_word(m, r, d2);                    /* 0x0176E2 */
            push_long(m, r, 0x000176E8u);           /* 0x0176E4 bsr.w 0x019852 */
            if (h_019852(m, r) < 0)
                return -1;
            r->a[7] += 4u;                          /* 0x0176E8 */
            if (rd8(m, a5 + 0x0203u) == 0u)         /* 0x0176EC tst.b ; bne */
                wr16(m, a0 + 0x6Cu, rd16(m, 0x0001779Cu + SX(d2) * 2u)); /* 0x0176F2 */
            {
                uint32_t a4 = rd32(m, 0x0001773Cu + SX(d2) * 8u); /* 0x0176FC */
                uint32_t a3;

                wr32(m, a0 + 0x22u, rd32(m, 0x00017740u + SX(d2) * 8u)); /* 0x017702 */
                a3 = rd32(m, a4);                   /* 0x01770A movea.l (a4)+,a3 */
                a4 += 4u;
                wr32(m, a0 + 0x32u, a4);            /* 0x01770C */
                if (a3 != 0u) {                      /* 0x017710 cmpa.l #0,a3 ; beq */
                    /* 0x017718 jsr (a3): indirect, target not decompiled */
                    return -1;
                }
            }
        }
        a0 += 0x80u;                                /* 0x01771A */
        d3++;                                       /* 0x01771E */
        r->a[0] = a0;
    } while (--counter >= 0);                       /* 0x017720 dbra d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)counter;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    /* 0x017722 movem.l (a7)+,d0-d3/d7/a0/a3/a4: the saved registers come back
     * with their entry values. */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->d[7] = sv_d7;
    r->a[0] = sv_a0;
    r->a[3] = sv_a3;
    r->a[4] = sv_a4;
    r->a[7] = sp + 4u;                              /* 0x017728 rts */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d4/a0/a3-a4 at entry (movem.l d0-d4/a0/a3-a4,-(a7))
 * and pops it before the rts; the body is s_017648 (unchanged translation). */
int Bb_017648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x20u;                    /* movem.l d0-d4/a0/a3-a4,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->d[3]);
    wr32(m, r->a[7] + 0x10u, r->d[4]);
    wr32(m, r->a[7] + 0x14u, r->a[0]);
    wr32(m, r->a[7] + 0x18u, r->a[3]);
    wr32(m, r->a[7] + 0x1Cu, r->a[4]);
    rc = s_017648(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
