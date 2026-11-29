/* ROM 0x130C4E: table-driven sprite-row stepper.
 *
 * A word timer at A5+0x34E8 counts down; when it expires (result <= 0) the
 * next word is pulled from the ROM table at 0x130CE8 with the cursor
 * A5+0x34EC as word index (D0.w*2) into A5+0x34EA.  A negative entry
 * (the 0xFFFF terminator) ends the sequence; otherwise the timer re-arms to
 * 1 and the cursor advances.  Each entry then seeds x = entry*8 - 0x20 and
 * 18-byte sprite records (tag 0x2281E for the first, 0x22842 for the rest)
 * are linked backwards from the pointer at A5+0x1D1C at 32-pixel steps while
 * x < 0x140 and the free-slot counter A5+0x1CFE is non-zero.
 *
 *   130C4E  movem.l d0/a0,-(SP)              ; D0/A0 saved, A1 is not
 *   130C52  subq.w #1,A5+0x34E8 ; bgt 130C76
 *   130C5A  D0.w = A5+0x34EC ; A5+0x34EA = table[D0.w] (PC-relative)
 *   130C68  bmi 130CE2                       ; 0xFFFF entry = done
 *   130C6C  A5+0x34E8 = 1 ; A5+0x34EC += 1
 *   130C76  D0.w = (A5+0x34EA << 3) - 0x20
 *   130C80  if A5+0x1CFE != 0: emit record (tag 0x2281E)
 *   130CAA  loop: D0.w += 0x20 ; if >= 0x140 rts ; emit record (tag 0x22842)
 *   130CE2  movem.l (SP)+,d0/a0 ; rts
 *
 * Only A1, the A5 work fields and the stack (save area) survive; A1 holds the
 * last record pointer when the routine returns. */
#include "ea_auto.h"

/* 0x130C8A..0x130CA0 (and 0x130CC0..0x130CD6): build one sprite record with
 * predecrement word writes at A1 -- 0, 0, 0x1C0, 0x50, x, 0, 0, tag -- and
 * return the new A1 (18 bytes lower). */
static uint32_t ea130c4e_rec(const f3mem_t *m, uint32_t a1, uint16_t x,
                             uint32_t tag)
{
    a1 -= 2u; wr16(m, a1, 0x0000u);   /* 130C8A/130CC0 clr.w -(a1) */
    a1 -= 2u; wr16(m, a1, 0x0000u);   /* 130C8C/130CC2 clr.w -(a1) */
    a1 -= 2u; wr16(m, a1, 0x01C0u);   /* 130C8E/130CC4 move.w #$1c0 */
    a1 -= 2u; wr16(m, a1, 0x0050u);   /* 130C92/130CC8 move.w #$50 */
    a1 -= 2u; wr16(m, a1, x);         /* 130C96/130CCC move.w d0 */
    a1 -= 2u; wr16(m, a1, 0x0000u);   /* 130C98/130CCE clr.w -(a1) */
    a1 -= 2u; wr16(m, a1, 0x0000u);   /* 130C9A/130CD0 clr.w -(a1) */
    a1 -= 4u; wr32(m, a1, tag);       /* 130C9C/130CD2 move.l #tag */
    return a1;
}

int Ea_130C4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1 = r->a[1];                     /* A1 is not saved by the movem */
    uint16_t d0, v;

    r->a[7] = sp - 8u;                        /* 0x130C4E movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    v = (uint16_t)(rd16(m, a5 + 0x34E8u) - 1u); /* 0x130C52 subq.w #1 */
    wr16(m, a5 + 0x34E8u, v);
    if ((int16_t)v <= 0) {                    /* 0x130C56 bgt.w 130C76 not taken */
        /* 0x130C5A move.w 0x34ec(a5),d0 */
        uint16_t idx = rd16(m, a5 + 0x34ECu);
        /* 0x130C5E full-format PC-relative indexed read:
         * move.w 0x88(PC,D0.w*2),0x34ea(a5)
         * The format word 0x0320 is at 0x130C60 (D0.w index, scale 2) and the
         * base displacement 0x0088 follows, so the table is
         * 0x130C60 + 0x88 = 0x130CE8. */
        uint32_t addr = 0x130CE8u + (uint32_t)((int32_t)(int16_t)idx * 2);
        uint16_t val = rd16(m, addr);

        wr16(m, a5 + 0x34EAu, val);
        if ((int16_t)val < 0) {               /* 0x130C68 bmi.w 130CE2 */
            goto done;
        }
        wr16(m, a5 + 0x34E8u, 0x0001u);       /* 0x130C6C move.w #$1 */
        wr16(m, a5 + 0x34ECu, (uint16_t)(idx + 1u)); /* 0x130C72 addq.w #1 */
    }

    /* 0x130C76 move.w 0x34ea(a5),d0 ; lsl.w #3 ; subi.w #$20 */
    d0 = (uint16_t)(rd16(m, a5 + 0x34EAu) << 3);
    d0 = (uint16_t)(d0 - 0x0020u);

    if (rd16(m, a5 + 0x1CFEu) != 0) {         /* 0x130C80 tst.w / beq 130CAA */
        a1 = rd32(m, a5 + 0x1D1Cu);           /* 0x130C86 movea.l */
        a1 = ea130c4e_rec(m, a1, d0, 0x0002281Eu);
        wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 130CA2 */
        wr32(m, a5 + 0x1D1Cu, a1);            /* 0x130CA6 move.l a1 */
    }

    for (;;) {
        /* 0x130CAA addi.w #$20,d0 ; 0x130CAE cmpi.w #$140 ; bge.w 130CE2 */
        d0 = (uint16_t)(d0 + 0x0020u);
        if ((int16_t)d0 >= 0x0140) {
            break;
        }
        if (rd16(m, a5 + 0x1CFEu) != 0) {     /* 0x130CB6 tst.w / beq 130CE0 */
            a1 = rd32(m, a5 + 0x1D1Cu);       /* 0x130CBC movea.l */
            a1 = ea130c4e_rec(m, a1, d0, 0x00022842u);
            wr16(m, a5 + 0x1CFEu,
                 (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 0x130CD8 */
            wr32(m, a5 + 0x1D1Cu, a1);        /* 0x130CDC move.l a1 */
        }
        /* 0x130CE0 bra.b 130CAA */
    }

done:
    r->d[0] = rd32(m, r->a[7] + 0u);          /* 0x130CE2 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = a1;                             /* A1 is not restored by the movem */
    r->a[7] = sp + 4u;                        /* rts pops the caller's PC */
    return 0;
}
