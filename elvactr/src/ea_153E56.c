/* ROM 0x153E56: publish A0+0x14 and D0.w into the A5-0x60C6 staging words,
 * run the kernel tick 0x393C, then either drop the object out of view
 * (0x150B26 off-screen test) or play its map-cell sound (0x0BDE8C cell
 * attribute -> word table at 0x153EA6 -> 0x2F3A), and finally run the shared
 * visible-object tail at 0x153F12 (velocity push, off-screen death hand-off
 * to 0x0A6954/A5+0x1C, hit scan 0x0A66EC, sprite hand-off 0x14F316 and
 * 0x3AAC):
 *
 *   153E56  move.w $14(a0),-$60C6(a5)
 *   153E5C  move.w d0,-$60C4(a5) ; move.w #$15a,-$60C2(a5)
 *   153E66  jsr $393c               ; kernel object tick
 *   153E6C  movem.l {D0 D1 A0},-(SP)
 *   153E70  jsr $150b26             ; on-screen? D0 = 0 yes / -1 no
 *   153E76  bne.w -> 153EB6 (skip the sound)
 *   153E7A  D1.w = (A4+$4A) ; D0.w = (A4+$46) ; jsr $0bde8c -> cell nibble
 *   153E88  D1.w = 3
 *   153E8C  A0 = 0x153EA6 (16-byte word table, 8 entries of 0 or $E0)
 *   153E92  D0.w = table[D0.w] ; add.w D0,D1 ; push.w D1 ; jsr $2f3a (sound)
 *   153EB6  tst.w #$3                (4-byte filler the bne lands on)
 *   153EBA  movem.l (SP)+,{D0 D1 A0} ; bra 153F12
 *   153F12  ... shared tail, ending in jmp $3aac (which carries the rts)
 *
 * Both paths converge on the 0x153F12 tail, which is the same code the
 * neighbouring entry 0x153EC0 runs; only the sound id base (3 here, $14 at
 * 0x153EDC) and its table (0x153EA6 here, 0x153EFA there) differ. */
#include "ea_auto.h"

/* 0x15DA7C: the object script that 0x00393C's type table 0x0A6352 picks for
 * the id this routine stages (id 0x15A -> index 0x59 -> 0x15DA7C). It runs
 * inside the 0x393C call, but Ea_00393C carries the table entries for the
 * other ids only and lets this one fall to its `default: rts`, so the spawn's
 * last step is replayed here on the object 0x393C hands back in D0:
 *
 *   15DA7C  bchg.b #$0,$ad(a4)        flip the parity byte
 *   15DA82  move.w #$fff8,$52(a4)     drive down at -8
 *   15DA90  move.w #$8,$54(a4)
 *   15DA96  move.l #$15dace,$1c(a4)   park it on script 0x15DACE
 *   15DA9E  $20(a4) = a4+$34 ; clr.w $44(a4)
 *   15DAAA  jsr $a6954              release the anim block taken at spawn
 *   15DAB0  $4(a4) = 0 ; $4e(a4) = 1 ; $5e(a4) = 0 ; $56(a4) = 0
 *   15DAC8  jmp $3a4a              (arm the four handler slots + 0x3A7A)
 *
 * 0x0039B2 then restores D0 from the stack and 0x0039BA restores
 * D1-D2/A0-A2, so every register 0x393C saves is put back here; A6 keeps the
 * 0x3A7A the 0x3A4A tail loads. */
static void s_15DA7C(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a4 = r->a[4];

    r->a[4] = obj;
    wr8(m, obj + 0x00ADu, (uint8_t)(rd8(m, obj + 0x00ADu) ^ 0x01u)); /* 0x15DA7C */
    wr16(m, obj + 0x0052u, 0xFFF8u);                /* 0x15DA82 */
    /* 0x15DA88 bra.b $15da90 */
    wr16(m, obj + 0x0054u, 0x0008u);                /* 0x15DA90 */
    wr32(m, obj + 0x001Cu, 0x0015DACEu);            /* 0x15DA96 */
    r->a[0] = obj + 0x0034u;                        /* 0x15DA9E lea $34(a4),a0 */
    wr32(m, obj + 0x0020u, r->a[0]);                /* 0x15DAA2 */
    wr16(m, obj + 0x0044u, 0u);                     /* 0x15DAA6 clr.w $44(a4) */
    push_long(m, r, 0x0015DAB0u);                   /* 0x15DAAA jsr $a6954 */
    Ea_0A6954(m, r);
    wr32(m, obj + 0x0004u, 0u);                     /* 0x15DAB0 */
    wr16(m, obj + 0x004Eu, 0x0001u);                /* 0x15DAB8 */
    wr16(m, obj + 0x005Eu, 0u);                     /* 0x15DABE */
    wr16(m, obj + 0x0056u, 0u);                     /* 0x15DAC2 */
    /* 0x15DAC8 jmp $3a4a: hand the object its four handler thunks and the
     * 0x3A7A script loop. */
    wr32(m, obj + 0x000Cu, 0x003A9Au);              /* 0x003A4A */
    wr32(m, obj + 0x0010u, 0x003AA0u);              /* 0x003A52 */
    wr32(m, obj + 0x0014u, 0x003AA6u);              /* 0x003A5A */
    wr32(m, obj + 0x0018u, 0x003AACu);              /* 0x003A62 */
    r->a[0] = obj + 0x0034u;                        /* 0x003A6A lea $34(a4),a0 */
    wr32(m, obj + 0x0020u, r->a[0]);                /* 0x003A6E */
    r->a[6] = 0x003A7Au;                            /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, obj + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */

    r->d[0] = d0;                                   /* 0x0039B2 movem.l (a7)+,d0 */
    r->d[1] = d1;                                   /* 0x0039BA movem.l (a7)+ */
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[4] = a4;
}

int Ea_153E56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4, a5 = r->a[5];

    /* 0x153E56: stamp A0+0x14, D0.w and the constant $15A into the three
     * staging words below A5 (0x401F3A/0x401F3C/0x401F3E). */
    wr16(m, a5 - 0x60C6u, rd16(m, r->a[0] + 0x14u));  /* 0x153E56 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[0]);          /* 0x153E5C */
    wr16(m, a5 - 0x60C2u, 0x015Au);                    /* 0x153E60 */

    /* 0x153E66 jsr $393c: spawn from the staged record (x = A0+0x14,
     * y = D0.w, id = 0x15A); D0 = the new object, 0 when a pool ran dry.
     * When the anim block was attached (+4 set) the ROM's initialiser for
     * id 0x15A still has to run: Ea_00393C does not carry that table entry. */
    push_long(m, r, 0x153E6Cu);
    if (Ea_00393C(m, r) != 0) return -1;
    if (r->d[0] != 0u && rd32(m, r->d[0] + 0x0004u) != 0u)
        s_15DA7C(m, r, r->d[0]);

    /* 0x153E6C movem.l d0-d1/a0,-(a7): A0 at SP-4, D1 at SP-8, D0 at SP-12. */
    r->a[7] = sp - 12u;
    wr32(m, sp - 4u, r->a[0]);
    wr32(m, sp - 8u, r->d[1]);
    wr32(m, sp - 12u, r->d[0]);

    push_long(m, r, 0x153E76u);                        /* 0x153E70 jsr $150b26 */
    Ea_150B26(m, r);
    if (r->d[0] != 0u)                                 /* 0x153E76 bne.w $153eb6 */
        goto restore;                                  /* off screen: no sound */

    /* 0x153E7A: map cell under the object -> 4-bit attribute in D0.w. */
    a4 = r->a[4];
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x153E7A */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x153E7E */
    push_long(m, r, 0x153E88u);                        /* 0x153E82 jsr $0bde8c */
    Ea_0BDE8C(m, r);

    r->d[1] = set_word(r->d[1], 0x0003u);              /* 0x153E88 move.w #$3,d1 */
    r->a[0] = 0x00153EA6u;                             /* 0x153E8C lea $153ea6(pc),a0 */
    /* 0x153E90 nop ; 0x153E92 move.w (a0,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0],
                       rd16(m, 0x00153EA6u +
                            (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)));
    r->d[1] = set_word(r->d[1],                            /* 0x153E96 add.w d0,d1 */
                       (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0]));
    push_word(m, r, (uint16_t)r->d[1]);                    /* 0x153E98 */
    push_long(m, r, 0x153EA0u);                            /* 0x153E9A jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                         /* 0x153EA0 lea 2(a7),a7 */
    /* 0x153EA4 bra.b $153eba falls into the restore below. */

restore:
    /* 0x153EBA movem.l (a7)+,d0-d1/a0 ; 0x153EBE bra.b $153f12 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp;                                      /* frame released */

    /* ---- 0x153F12 shared tail (also reached from 0x153EC0) ---- */
    a4 = r->a[4];
    a5 = r->a[5];
    wr16(m, r->a[0] + 0x10u, 0u);                      /* 0x153F12 move.w #0,$10(a0) */
    wr16(m, a4 + 0x96u, 0u);                           /* 0x153F18 */
    if ((int16_t)rd16(m, a4 + 0xBAu) != 0)             /* 0x153F1E tst.w ; beq */
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) - 0x0500u); /* 0x153F26 */
    else
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + 0x0500u); /* 0x153F30 */

    if ((int16_t)rd16(m, a4 + 0x56u) <= 0) {           /* 0x153F38 tst.w ; bgt */
        wr32(m, a4 + 0x64u, 0u);                       /* 0x153F40 */
        wr32(m, a4 + 0x1Cu, 0x00153A10u);              /* 0x153F48 */
        r->a[0] = a4 + 0x0034u;                        /* 0x153F50 lea $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x153F54 */
        wr16(m, a4 + 0x44u, 0u);                       /* 0x153F58 clr.w $44(a4) */
        push_long(m, r, 0x153F62u);                    /* 0x153F5C jsr $a6954 */
        Ea_0A6954(m, r);
        wr32(m, a4 + 0x04u, 0u);                       /* 0x153F62 move.l #0,$4(a4) */
    }

    r->a[2] = a5 + 0x3794u;                            /* 0x153F6A lea $3794(a5),a2 */
    /* 0x153F6E move.w $ba(a4),d0 ; 0x153F72 eori.w #$ffff,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0xBAu) ^ 0xFFFFu));
    wr16(m, r->a[2] + 1u, (uint16_t)r->d[0]);          /* 0x153F76 move.w d0,$1(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x153F7A */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x153F7E */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 2u)); /* 0x153F82 subq.w */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0xCCu));  /* 0x153F84 */
    push_long(m, r, 0x153F8Eu);                        /* 0x153F88 jsr $a66ec */
    Ea_0A66EC(m, r);

    r->a[0] = rd32(m, a4 + 0x04u);                     /* 0x153F8E movea.l $4(a4),a0 */
    if (r->a[0] != 0u)                                 /* 0x153F92 tst.l ; beq */
        wr16(m, r->a[0] + 0x10u, 0u);                  /* 0x153F98 */
    push_long(m, r, 0x153FA4u);                        /* 0x153F9E jsr $14f316 */
    if (Ea_14F316(m, r) < 0)
        return -1;
    return Ea_003AAC(m, r);                            /* 0x153FA4 jmp $3aac */
}
