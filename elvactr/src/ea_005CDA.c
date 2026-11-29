/* ROM 0x005CDA: verify the 64-word serial-EEPROM settings image against the
 * RAM copy at arg+0x80 (arg = long at 0xC(a7)) and rewrite every word that
 * reads back different. D0/A0 end 0 when all 64 words match (or were
 * repaired), -1 when a repaired word does not read back. The epilogue restores
 * D2 and A6 from the caller's frame, so the routine returns A7 = entry SP + 12.
 *
 *   005CDA  movea.l $c(a7),a0 ; lea $80(a0),a0 ; moveq #$3f,d2
 *   loop    READ frame 0x80000180|D2 (10 bits), continuation 0x5CF8
 *   005CF8  cmp.w -(a0),d0 ; beq 0x5D44 (word already right)
 *   005CFC  WRITE frame 0x400001C0|D2 (10 bits), continuation 0x5D10
 *   005D10  data frame 0x41400000|(D2<<16)|(a0) (26 bits), continuation 0x5D28
 *   005D28  READ frame again at (a0), no predecrement, continuation 0x5D3C
 *   005D3C  cmp.w (a0),d0 ; bne -> D0 = -1 and leave
 *   005D44  dbra D2,loop ; D0 = 0 after the last word
 *   005D4A  A0 = D0 ; closing 10-bit frame 0x100, continuation 0x5D5E
 *   005D5E  D0 = A0 ; movem.l (a7)+,d2/a6 ; rts
 *
 * Every frame goes through the already-translated bit-banger Ea_005DC4
 * (ROM 0x005DC4): D0 = frame, D1 = index of its top bit. It drives the pin
 * shadow at 0x4001EC and the EEPROM port 0x4A0013/0x4A0001, clobbers D0/D1
 * only and returns via `jmp (a6)`, i.e. as a plain C call here; the
 * continuation address the ROM would jump to is kept in A6.
 *
 * Segmentation: this is a leaf. It contains no TRAP and its only callee
 * returns through `jmp (a6)`, so no kernel yield happens inside it: the only
 * segment is entry 0x005CDA -> the rts at 0x005D64, and its exit PC is the
 * return address the rts pops (captured with F3_EXITPC=1, exit = hook PC). */
#include "ea_auto.h"

int Ea_005CDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);          /* 0x005CDA movea.l $c(a7),a0 */
    uint16_t w;

    a0 += 0x80u;                                /* 0x005CDE lea $80(a0),a0 */
    r->a[0] = a0;
    r->d[2] = 0x0000003Fu;                      /* 0x005CE2 moveq #$3f,d2 */

    for (;;) {
        /* 0x005CE4..0x005CF2: 10-bit READ frame for word D2 */
        r->d[0] = r->d[2] | 0x80000180u;        /* move.l d2,d0 ; ori.l */
        r->d[1] = 9u;                           /* 0x005CEC moveq #$9,d1 */
        r->a[6] = 0x00005CF8u;                  /* 0x005CEE lea $5cf8(pc),a6 */
        Ea_005DC4(m, r);                        /* 0x005CF2 jmp $5dc4(pc) */

        /* 0x005CF8 cmp.w -(a0),d0 ; 0x005CFA beq 0x5D44 */
        a0 -= 2u;
        r->a[0] = a0;
        if ((uint16_t)r->d[0] == rd16(m, a0))
            goto advance;

        /* 0x005CFC..0x005D0A: 10-bit WRITE frame for the same word */
        r->d[0] = r->d[2] | 0x400001C0u;        /* move.l d2,d0 ; ori.l */
        r->d[1] = 9u;                           /* 0x005D04 moveq #$9,d1 */
        r->a[6] = 0x00005D10u;                  /* 0x005D06 lea $5d10(pc),a6 */
        Ea_005DC4(m, r);                        /* 0x005D0A jmp $5dc4(pc) */

        /* 0x005D10..0x005D22: 26-bit data frame. move.w d2,d0 keeps D0's high
         * half, swap lifts the address into it, move.w (a0) loads the word and
         * ori.l #$41400000 sets only the high word. */
        r->d[0] = ((r->d[2] & 0xFFFFu) << 16) | (r->d[0] >> 16); /* + swap d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0);  /* 0x005D14 move.w (a0),d0 */
        r->d[0] |= 0x41400000u;                          /* 0x005D16 ori.l */
        r->d[1] = 0x19u;                        /* 0x005D1C moveq #$19,d1 */
        r->a[6] = 0x00005D28u;                  /* 0x005D1E lea $5d28(pc),a6 */
        Ea_005DC4(m, r);                        /* 0x005D22 jmp $5dc4(pc) */

        /* 0x005D28..0x005D36: READ frame again, at (a0) without predecrement */
        r->d[0] = r->d[2] | 0x80000180u;
        r->d[1] = 9u;                           /* 0x005D30 moveq #$9,d1 */
        r->a[6] = 0x00005D3Cu;                  /* 0x005D32 lea $5d3c(pc),a6 */
        Ea_005DC4(m, r);                        /* 0x005D36 jmp $5dc4(pc) */

        /* 0x005D3C cmp.w (a0),d0 ; 0x005D3E beq 0x5D44 */
        if ((uint16_t)r->d[0] != rd16(m, a0)) {
            r->d[0] = 0xFFFFFFFFu;              /* 0x005D40 moveq #$ff,d0 */
            break;                              /* 0x005D42 bra 0x5d4a */
        }

    advance:
        /* 0x005D44 dbra d2,0x5ce4 ; 0x005D48 moveq #$0,d0 */
        w = (uint16_t)r->d[2];
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(w - 1u);
        if (w == 0u) {
            r->d[0] = 0u;
            break;
        }
    }

    /* 0x005D4A movea.l d0,a0 ; 0x005D4C move.l #$100,d0 ; closing frame */
    r->a[0] = r->d[0];
    r->d[0] = 0x00000100u;
    r->d[1] = 9u;                               /* 0x005D52 moveq #$9,d1 */
    r->a[6] = 0x00005D5Eu;                      /* 0x005D54 lea $5d5e(pc),a6 */
    Ea_005DC4(m, r);                            /* 0x005D58 jmp $5dc4(pc) */

    /* 0x005D5E move.l a0,d0 ; 0x005D60 movem.l (a7)+,d2/a6 ; 0x005D64 rts */
    r->d[0] = r->a[0];
    r->d[2] = rd32(m, sp + 0u);
    r->a[6] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    r->pc = rd32(m, r->a[7]);                   /* the rts pops the return PC */
    r->a[7] += 4u;
    return 0;
}
