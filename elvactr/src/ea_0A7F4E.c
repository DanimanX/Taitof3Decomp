/* ROM 0x0A7F4E: re-initialise the object at A4 ("enter" variant) - set flag bit
 * 11 and the mode word at +0x5A, clear flag bits 0/1/2/12, clear
 * +0x8C/+0x90/+0x94, force +0x56 = 0xFFFF, store the animation script
 * 0x000A8D8A at +0x1C - then tail-jump to the shared post-init at 0x3F92: bump
 * the two global spawn counters at A5-0x60D6 / A5-0x60D4, install the four
 * handler pointers 0x3FD8..0x3FEA (0x4D70) plus five cleared words, set
 * +0x20 = A4+0x34 and re-arm the object with handler 0x3FBE. */
#include "ea_auto.h"

/* ROM 0x004D70: install the four per-object handler pointers at A4+0x0C..+0x18
 * (the "jmp ([d,A4])" thunks 0x3FD8/0x3FDE/0x3FE4/0x3FEA) and clear the five
 * word slots at A4+0x70..+0x78. */
static void ea_sub_4D70(const f3mem_t *m, uint32_t a4)
{
    wr32(m, a4 + 0x0Cu, 0x003FD8u);       /* 0x004D70 move.l #$3FD8,$c(a4) */
    wr32(m, a4 + 0x10u, 0x003FDEu);       /* 0x004D78 move.l #$3FDE,$10(a4) */
    wr32(m, a4 + 0x14u, 0x003FE4u);       /* 0x004D80 move.l #$3FE4,$14(a4) */
    wr32(m, a4 + 0x18u, 0x003FEAu);       /* 0x004D88 move.l #$3FEA,$18(a4) */
    wr16(m, a4 + 0x70u, 0u);              /* 0x004D90 clr.w $70(a4) */
    wr16(m, a4 + 0x72u, 0u);              /* 0x004D94 clr.w $72(a4) */
    wr16(m, a4 + 0x74u, 0u);              /* 0x004D98 clr.w $74(a4) */
    wr16(m, a4 + 0x76u, 0u);              /* 0x004D9C clr.w $76(a4) */
    wr16(m, a4 + 0x78u, 0u);              /* 0x004DA0 clr.w $78(a4) */
}

/* ROM 0x003F92: shared post-init entered by jmp (no return address is pushed),
 * so its rts at 0x3FBC returns straight to Ea_0A7F4E's caller. Count the spawn
 * in the two global counters, then arm the object. */
static void ea_sub_3F92(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    if ((int16_t)rd16(m, a4 + 0x5Cu) < 0) {                     /* 0x003F92 tst.w / 0x003F96 blt */
        wr16(m, a5 - 0x60D4u,
             (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u));           /* 0x003FA2 addq.w #1,-$60D4(a5) */
    } else {
        uint16_t v = (uint16_t)(rd16(m, a5 - 0x60D6u)
                                - rd16(m, a5 - 0x60D4u));       /* 0x003F98 / 0x003F9C (word only) */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | v;
    }
    wr16(m, a5 - 0x60D6u,
         (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u));               /* 0x003FA6 addq.w #1,-$60D6(a5) */

    ea_sub_4D70(m, a4);                                         /* 0x003FAA jsr $4D70.w */
    r->a[0] = a4 + 0x34u;                                       /* 0x003FAE lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                               /* 0x003FB2 move.l a0,$20(a4) */
    r->a[6] = 0x003FBEu;                                        /* 0x003FB6 lea $3FBE(pc),a6 */
    wr32(m, a4 + 0u, r->a[6]);                                  /* 0x003FBA move.l a6,(a4) */
}

int Ea_0A7F4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x0A7F4E bfset $5e(a4){11:1} - a memory bit field counts its offset from
     * the MSB of the byte at A4+0x5E, so bit 11 is mask 0x10 of byte A4+0x5F.
     * 0x0A7F54 move.w #$2,$5a(a4) */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x10u));
    wr16(m, a4 + 0x5Au, 2u);

    /* 0x0A7F5A bfclr {1:1} ; 0x0A7F60 bfclr {0:1} ; 0x0A7F66 bfclr {2:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & (uint8_t)~0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & (uint8_t)~0x80u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & (uint8_t)~0x20u));
    /* 0x0A7F6C bfclr {12:1} -> mask 0x08 of byte A4+0x5F */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) & (uint8_t)~0x08u));

    /* 0x0A7F72 clr.w $8c(a4) ; 0x0A7F76 clr.w $90(a4) ; 0x0A7F7A clr.w $94(a4) */
    wr16(m, a4 + 0x8Cu, 0u);
    wr16(m, a4 + 0x90u, 0u);
    wr16(m, a4 + 0x94u, 0u);

    /* 0x0A7F7E bftst $5e(a4){11:1} ; 0x0A7F84 bne $0A7FA4. Bit 11 was set three
     * instructions ago, so Z=0 and the branch is always taken: the block at
     * 0x0A7F86..0x0A7F9E (jsr 0x1338 random pick, addq.w on A5-0xAD2, bfset
     * {14:1}) is unreachable from this entry. */
    wr16(m, a4 + 0x56u, 0xFFFFu);               /* 0x0A7FA4 move.w #$FFFF,$56(a4) */

    /* 0x0A7FAA bftst {11:1} ; 0x0A7FB0 beq $0A7FBA. Bit 11 is still set, so the
     * beq is not taken: 0x0A7FB2 loads 0x000A8D8A and 0x0A7FB8 bra $0A7FD4 skips
     * the other arm (0x0A7FBA addi.w #-16,$46(a4) and scripts 0x000A8D66 /
     * 0x000A8D78), which is likewise unreachable here. */
    r->d[0] = 0x000A8D8Au;                      /* 0x0A7FB2 move.l #$A8D8A,d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);               /* 0x0A7FD4 move.l d0,$1c(a4) */

    /* 0x0A7FD8 jmp $3F92.l - tail call into the shared post-init. */
    ea_sub_3F92(m, r, a4, a5);

    r->a[7] = sp + 4u;                          /* the rts at 0x3FBC pops the caller's PC */
    return 0;
}
