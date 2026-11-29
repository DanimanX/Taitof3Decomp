/* ROM 0x16AD80: (re)arm a spawned "carried item" object (A4): clear +0xE4,
 * seed the +0x64 velocity from the +0xAC flag, bump the state at +0x4E, set
 * +0x90 / +0x68, stage type 0x173 at the object's +0x46 / +0x4A position and
 * create it with 0x00393C. The new object (D0) gets +0x40 back-pointer, A4 at
 * +0x3C, and copies of +0x96 / +0xAC / +0x4E (the last one decremented). */
#include "ea_auto.h"

/* 0x16F0EA: type 0x173 initialiser of the record spawned below: the script at
 * +0x1C, then the shared 0x003A4A prologue (the four handler slots, +0x20 =
 * A4+0x34, A6 = the 0x3A7A script loop, and (A4) = A6). Ea_00393C's 0x0039A2
 * dispatch does not carry this entry yet, so the caller runs it itself. */
static void s_16f0ea(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    wr32(m, a4 + 0x001Cu, 0x0016F8F2u);            /* 0x16F0EA move.l #$16f8f2,$1c(a4) */
    /* 0x16F0F2 jmp $3a4a.w */
    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    wr32(m, a4 + 0x0020u, a4 + 0x0034u);           /* 0x003A6A/0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
}

int Ea_16AD80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    wr32(m, a4 + 0x00E4u, 0u);                     /* 0x16AD80 clr.l $e4(a4) */
    if (rd16(m, a4 + 0x00ACu) != 0u) {             /* 0x16AD84 tst.w $ac(a4) ; beq.b $16ad94 */
        wr32(m, a4 + 0x0064u, 0xFFFF1000u);        /* 0x16AD8A move.l #$ffff1000,$64(a4) */
    } else {
        wr32(m, a4 + 0x0064u, 0x0000F000u);        /* 0x16AD94 move.l #$f000,$64(a4) */
    }
    wr16(m, a4 + 0x004Eu, (uint16_t)(rd16(m, a4 + 0x004Eu) + 1u)); /* 0x16AD9C addq.w #$1,$4e(a4) */
    wr32(m, a4 + 0x0090u, 0x00001800u);            /* 0x16ADA0 move.l #$1800,$90(a4) */
    wr32(m, a4 + 0x0068u, 0x00028000u);            /* 0x16ADA8 move.l #$28000,$68(a4) */
    wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x0046u));  /* 0x16ADB0 */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));  /* 0x16ADB6 */
    wr16(m, a5 - 0x60C2u, 0x0173u);                /* 0x16ADBC move.w #$173,-$60c2(a5) */

    push_long(m, r, 0x16ADC8u);                    /* 0x16ADC2 jsr $393c.l */
    (void)Ea_00393C(m, r);
    d0 = r->d[0];                                  /* 0x16ADC8 tst.l d0 ; beq.b $16adec */
    {
        /* The per-type initialiser 0x00393C dispatches from 0xA6352: type 0x173
         * resolves to 0x16F0EA. Run it for the object 0x393C has just made
         * (0x393C loses A0-A2/A4 back to the caller's values, so only A6 and
         * the object fields survive). */
        uint32_t init = rd32(m, 0x000A6352u +
                             (uint32_t)(((uint16_t)(rd16(m, a5 - 0x60C2u) - 1u)) &
                                        0x00FFu) * 4u);
        if (d0 != 0u && init == 0x0016F0EAu)
            s_16f0ea(m, r, d0);
    }
    if (d0 != 0u) {
        r->a[0] = d0;                              /* 0x16ADCC movea.l d0,a0 */
        wr32(m, a4 + 0x0040u, d0);                 /* 0x16ADCE move.l d0,$40(a4) */
        wr32(m, d0 + 0x003Cu, a4);                 /* 0x16ADD2 move.l a4,$3c(a0) */
        wr16(m, d0 + 0x0096u, rd16(m, a4 + 0x0096u)); /* 0x16ADD6 */
        wr16(m, d0 + 0x00ACu, rd16(m, a4 + 0x00ACu)); /* 0x16ADDC */
        wr16(m, d0 + 0x004Eu, rd16(m, a4 + 0x004Eu)); /* 0x16ADE2 */
        wr16(m, d0 + 0x004Eu, (uint16_t)(rd16(m, d0 + 0x004Eu) - 1u)); /* 0x16ADE8 */
    }
    r->a[7] = sp + 4u;                             /* 0x16ADEC rts */
    return 0;
}
