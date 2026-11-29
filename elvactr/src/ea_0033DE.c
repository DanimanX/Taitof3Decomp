/* ROM 0x0033DE: sound-state handler — index the sound program table at
 * A5-0x7EB4 (0x40014C) with the stack arg, take the id byte at block+1
 * (& 0x7F) and, when that id is flagged in the byte table at A5-0x7EAC,
 * stage command 0x0487 + id + arg byte at A5-0x7E2C (0x4001D4) and let
 * Ea_002E8C copy it into sound DPRAM at (DPRAM+0x480)>>1, then bump that
 * queue pointer by the copy length.
 *
 *   0033DE  movem.l {D0 D1 A0 A1 A2},-(SP)
 *   0033E2  D0w = (0x18,SP)               ; word arg = table index
 *   0033E6  A0 = (A5-0x7EB4)              ; 0x40014C -> program pointer table
 *   0033EA  A0 = (A0,D0w*4)               ; program block pointer
 *   0033EE  A0 += 1
 *   0033F2  D0 = 0 ; D0b = (A0) ; D0w &= 0x7F   ; id byte & 0x7F
 *   0033FA  A1 = A5-0x7EAC                ; 0x400154 flag byte table
 *   0033FE  tst.b (A1,D0w) ; beq 0x3428    ; id not active -> done
 *   003404  A1 = 0xC00000 ; D1w = (A1+0x480)>>1   ; DPRAM queue offset
 *   003410  A2 = A5-0x7E2C ; (A2)+ = 0x0487 ; (A2)+ = (A0) ; (A2)+ = (0x1B,SP)
 *   00341E  bsr 0x2E8C                    ; copy the 4-byte block to DPRAM
 *   003422  D1w += D1w ; (A1+0x480) = D1w ; movem.l restore ; rts
 *
 * Only the staging bytes and the DPRAM queue move: every register the body
 * touches is saved by the entry movem and restored before the rts. */
#include "ea_auto.h"

int Ea_0033DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t idx;

    /* 0x0033DE movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, sp - 20u, r->d[0]);
    wr32(m, sp - 16u, r->d[1]);
    wr32(m, sp - 12u, r->a[0]);
    wr32(m, sp - 8u, r->a[1]);
    wr32(m, sp - 4u, r->a[2]);

    /* 0x0033E2 move.w $18(a7),d0 — low word only, D0 high half kept */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, sp + 4u);
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];

    /* 0x0033E6..0x0033EE A0 = (*(A5-0x7EB4))[idx] + 1 */
    r->a[0] = rd32(m, a5 - 0x7EB4u);
    r->a[0] = rd32(m, r->a[0] + idx * 4u);
    r->a[0] += 1u;

    /* 0x0033F2..0x0033F6 D0 = zero-extended byte (A0) & 0x7F */
    r->d[0] = 0u;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, r->a[0]);
    r->d[0] &= 0x0000007Fu;

    /* 0x0033FA..0x003402 tst.b (A5-0x7EAC + id) — id not active: skip */
    if (rd8(m, (a5 - 0x7EACu) + (uint16_t)r->d[0]) == 0u) {
        goto restore;
    }

    /* 0x003404..0x00340E A1 = 0xC00000; D1w = sound queue offset */
    r->a[1] = 0xC00000u;
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(rd16(m, r->a[1] + 0x0480u) >> 1);

    /* 0x003410..0x00341A stage 0x0487, id byte, arg byte at A5-0x7E2C */
    r->a[2] = a5 - 0x7E2Cu;
    wr16(m, r->a[2], 0x0487u);
    r->a[2] += 2u;
    wr8(m, r->a[2], rd8(m, r->a[0]));
    r->a[2] += 1u;
    wr8(m, r->a[2], rd8(m, sp + 7u));            /* (0x1B,SP) */
    r->a[2] += 1u;

    /* 0x00341E bsr.w 0x2E8C — copies the staged block into DPRAM at D1 */
    push_long(m, r, 0x003422u);
    Ea_002E8C(m, r);

    /* 0x003422..0x003424 D1w += D1w; (A1+0x480) = D1w */
    r->d[1] = (r->d[1] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
    wr16(m, r->a[1] + 0x0480u, (uint16_t)r->d[1]);

restore:
    /* 0x003428 movem.l (a7)+,d0-d1/a0-a2 ; 0x00342C rts */
    r->d[0] = rd32(m, sp - 20u);
    r->d[1] = rd32(m, sp - 16u);
    r->a[0] = rd32(m, sp - 12u);
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return 0;
}
