/* ROM 0x0034A0: validate the object whose slot index is the stack argument against
 * the A5-relative state table and, when valid, queue sound command 0x058B built
 * from that object's bytes into the A5-relative scratch block.
 *
 *   0034A0  movem.l d0-d1/a0-a2,-(SP)
 *   0034A4  move.w (0x18,SP),D0            ; stack arg at SP+4
 *   0034A8  A0 = long at (A5-0x7EB4)       ; object table pointer
 *   0034AC  A0 = long at (A0,D0.w*4)
 *   0034B0  adda.w #1,A0
 *   0034B4  D0b = (A0) ; subi.w #1 ; asl.w #3 ; add.b (A0+2)
 *   0034C2  D0b = (A5-$9E8F,D0.w)          ; state table (signed d16)
 *   0034C8  beq 0x34F8                     ; no state -> nothing
 *   0034CA  cmp.b (A0+5),D0 ; bne 0x34F8   ; mismatch -> nothing
 *   0034D0  D1w = (0xC00480)>>1 ; scratch= A5-0x7E2C ;
 *           word 0x058B,(A2)+ ; byte (A0) ; byte (A0+2) ; byte (0x1B,SP)
 *   0034EE  bsr 0x002E8C  (sound scratch writer / cmd post)
 *   0034F2  add.w D1,D1 ; move.w D1,(0xC00480)
 *   0034F8  movem.l (SP)+,d0-d1/a0-a2 ; rts
 *
 * Every register the routine touches is restored by the movem; only the scratch
 * block, the DPRAM word at 0xC00480 and the saved-register stack area change. */
#include "ea_auto.h"

int Ea_0034A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint8_t en;

    /* 0x0034A0 movem.l d0-d1/a0-a2,-(SP) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    /* 0x0034A4 move.w (0x18,SP),D0 : (SP+4), low word only */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, sp + 4u);

    /* 0x0034A8 A0 = *(A5-0x7EB4) then 0x0034AC A0 = *(A0 + D0.w*4) */
    r->a[0] = rd32(m, a5 - 0x7EB4u);
    r->a[0] = rd32(m, r->a[0]
                      + 4u * (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));

    /* 0x0034B0 adda.w #1,A0 */
    r->a[0] = r->a[0] + 1u;

    /* 0x0034B4..0x0034BE : (byte(A0)-1)<<3 + byte(A0+2), word arithmetic */
    r->d[0] = 0u;                                           /* moveq #0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((r->d[0] & 0xFFFFu) - 1u);        /* subi.w #1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((r->d[0] & 0xFFFFu) << 3);        /* asl.w #3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
            | (uint32_t)(uint8_t)((r->d[0] & 0xFFu) + rd8(m, r->a[0] + 2u)); /* add.b */

    /* 0x0034C2 move.b (A5-$9E8F,D0.w),D0 : d16 signed (= A5-0x6171), index .w
     * sign-extended */
    en = rd8(m, (a5 - 0x6171u) + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)en;

    /* 0x0034C8 beq / 0x0034CA cmp.b (0x5,A0),D0 / 0x0034CE bne : only a matching
     * non-zero state queues the sound command */
    if (en != 0u && en == rd8(m, r->a[0] + 5u)) {
        /* 0x0034D0 lea 0xC00000,A1 ; 0x0034D6 move.w (0x480,A1),D1 ; lsr.w #1 */
        r->a[1] = F3_DPRAM_BASE;
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(rd16(m, F3_DPRAM_BASE + 0x480u) >> 1);

        /* 0x0034DC lea (A5-0x7E2C),A2 ; build the scratch command block */
        r->a[2] = a5 - 0x7E2Cu;
        wr16(m, r->a[2], 0x058Bu);                          /* move.w #0x58B,(A2)+ */
        r->a[2] += 2u;
        wr8(m, r->a[2], rd8(m, r->a[0]));                   /* move.b (A0),(A2)+ */
        r->a[2] += 1u;
        wr8(m, r->a[2], rd8(m, r->a[0] + 2u));              /* move.b (0x2,A0),(A2)+ */
        r->a[2] += 1u;
        wr8(m, r->a[2], rd8(m, sp + 7u));                   /* move.b (0x1B,SP),(A2)+ */
        r->a[2] += 1u;

        /* 0x0034EE bsr.w 0x002E8C (pops the return address itself) */
        push_long(m, r, 0x0034F2u);
        Ea_002E8C(m, r);

        /* 0x0034F2 add.w D1,D1 ; 0x0034F4 move.w D1,(0x480,A1) */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(2u * (r->d[1] & 0xFFFFu));
        wr16(m, F3_DPRAM_BASE + 0x480u, (uint16_t)(r->d[1] & 0xFFFFu));
    }

    /* 0x0034F8 movem.l (SP)+,d0-d1/a0-a2 */
    r->d[0] = rd32(m, sp - 20u + 0u);
    r->d[1] = rd32(m, sp - 20u + 4u);
    r->a[0] = rd32(m, sp - 20u + 8u);
    r->a[1] = rd32(m, sp - 20u + 12u);
    r->a[2] = rd32(m, sp - 20u + 16u);
    r->a[7] = sp + 4u;                                      /* 0x0034FC rts */
    return 0;
}
